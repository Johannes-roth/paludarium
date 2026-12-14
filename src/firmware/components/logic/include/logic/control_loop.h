// The control loop: one loop cycle reads the MCP23017 and compares it
// (FW-S27), evaluates the rules, sets the outputs and only then sends the
// heartbeat to the watchdog (FW-S06). Nothing else sends a heartbeat: a cycle
// that hangs, or that leaves out the MCP23017 while it is part of the cycle,
// sends none, and the watchdog removes the enable (WD-02).
//
// What the rules of section S decide comes with their issues. So far the
// cycle opens the CO2 valve within the CO2 time of the day plan (FW-O02)
// while the main switch is on (FW-S14) and CO2 is not locked (FW-S57),
// checks the feedback of the CO2 switch against it (FW-S29), and keeps every
// other load off and the circulation pump on, the state of the set-up
// (FW-S05).
//
// An I²C error or a deviation of the MCP23017 goes through FW-S25
// (logic/mcp23017_supervisor.h). Once it is handled the cycle counts as
// complete (FW-S06). Only when FW-S25 stops the heartbeats on purpose does
// the cycle send none: then the watchdog resets ESP32 and MCP23017.
//
// This file is part of the logic: it uses no ESP-IDF header and builds on the
// computer (E225). The hardware side gives the clock and the pin.
#pragma once

#include <cstdint>
#include <optional>

#include "logic/co2_feedback.h"
#include "logic/locks.h"
#include "logic/main_switch.h"
#include "logic/mcp23017.h"
#include "logic/mcp23017_supervisor.h"

namespace logic::control_loop {

// FW-S06: one heartbeat every approx. 250 ms. It is also the shortest time
// from the start of one heartbeat to the start of the next: far above the
// 100 ms of WD-01, also after a cycle that was held up.
inline constexpr std::uint64_t kHeartbeatPeriodUs = 250'000;
// FW-S06: the length of one pulse, approx. 5 ms (WD-01 counts 2-20 ms).
inline constexpr std::uint32_t kHeartbeatPulseUs = 5'000;

// The time since the start, in microseconds.
class Clock {
 public:
  virtual std::uint64_t now_us() = 0;

 protected:
  ~Clock() = default;
};

// The heartbeat output on GPIO16.
class HeartbeatPin {
 public:
  // Sends one pulse of kHeartbeatPulseUs and returns at once. When it returns
  // true, the pulse has started (run_cycle() takes the time after it as an
  // upper bound for its start, #394). False when it could not be sent.
  virtual bool send_pulse() = 0;

 protected:
  ~HeartbeatPin() = default;
};

// GPIO15, the enable of the ESP32 for the main switch (FW-S09: a simple
// output).
class EnablePin {
 public:
  virtual void set(bool on) = 0;

 protected:
  ~EnablePin() = default;
};

// FW-O02: the day plan (logic/day_plan.h), as the loop asks it. Another task
// keeps it up to date; the loop only reads the end of the CO2 time.
class Co2Plan {
 public:
  // The end of the CO2 time as a time since the start, in microseconds (the
  // clock of Clock). The valve may be open only before it; 0 when it should
  // be closed.
  virtual std::uint64_t co2_open_until_us() = 0;

 protected:
  ~Co2Plan() = default;
};

// Why a cycle was not complete (FW-S06).
enum class Incomplete : std::uint8_t {
  kNo,
  // FW-S25 stops the heartbeats on purpose until the watchdog resets.
  kMcp23017Reset,
};

// What one cycle did.
struct Cycle {
  // The MCP23017 part, with what FW-S25 did in this cycle.
  logic::mcp23017::Step mcp;
  // The outputs were set in this cycle (only after a usable reading).
  bool outputs_set = false;
  // Writing the outputs failed: what FW-S25 did after it, from its repeat
  // on. Its events come after those of `mcp`, which keeps its own (e.g. an
  // alarm raised and set up again before the write).
  bool write_failed = false;
  logic::mcp23017::Step after_write;
  // FW-S23: the reading in `mcp` (or `after_write`) was taken between these
  // two times: read_start_us before it (the start of the cycle), read_end_us
  // after it. What the reading shows holds for this window, not for the end
  // of the cycle.
  std::uint64_t read_start_us = 0;
  std::uint64_t read_end_us = 0;
  Incomplete incomplete = Incomplete::kNo;
  // FW-S13, FW-S14, FW-S17: what the main switch did in this cycle (only
  // with attach_main_switch()).
  logic::main_switch::Events main_switch;
  bool enable = false;
  // FW-O02, FW-S14: the output of the CO2 valve (GPA0) was written High in
  // this cycle: the valve should be open (the target of FW-S29 in the next
  // reading).
  bool co2_open = false;
  // FW-S29: what the check of the feedback did in this cycle (only with
  // attach_co2()).
  logic::co2_feedback::Events co2_feedback;
  // FW-S57: locks were set in this cycle and stored after GPIO15 was set:
  // whether storing worked. Empty when none was set.
  std::optional<bool> locks_saved;
  // A heartbeat was sent at the end of this cycle.
  bool heartbeat = false;
  // Complete, but the heartbeat pin did not take the pulse.
  bool pulse_failed = false;
};

class ControlLoop {
 public:
  ControlLoop(logic::mcp23017::Mcp23017& mcp, logic::mcp23017::Supervisor& supervisor,
              Clock& clock, HeartbeatPin& heartbeat)
      : mcp_(mcp), supervisor_(supervisor), clock_(clock), heartbeat_(heartbeat) {}

  // FW-S13, FW-S14: the main switch is evaluated in every cycle, after the
  // MCP23017 and before the heartbeat, and GPIO15 is set before it. Without
  // this call GPIO15 is never touched by the loop.
  void attach_main_switch(logic::main_switch::MainSwitch& main_switch, EnablePin& pin) {
    main_switch_ = &main_switch;
    enable_pin_ = &pin;
  }

  // FW-O02: the CO2 valve follows the plan. Without this call, and without
  // attach_main_switch(), it stays closed. FW-S29: with it the feedback is
  // checked in every cycle, so the valve never opens without the check, and
  // its locks (FW-S57) are kept in `locks`, which start() has loaded: CO2
  // stays closed while kCo2Feedback holds, the main switch off while
  // kMainSwitchAfterCo2 holds.
  void attach_co2(Co2Plan& plan, logic::locks::Locks& locks) {
    co2_plan_ = &plan;
    locks_ = &locks;
    co2_feedback_.emplace(locks);
  }

  // When the next cycle may start: kHeartbeatPeriodUs after the start of the
  // last cycle or after the last heartbeat, whichever came later. 0 before
  // the first cycle.
  std::uint64_t next_cycle_us() const;

  // One loop cycle (FW-S06). The heartbeat is its last step, and only when
  // every step before it was done and at least kHeartbeatPeriodUs have passed
  // since the last one.
  Cycle run_cycle();

 private:
  logic::mcp23017::Mcp23017& mcp_;
  logic::mcp23017::Supervisor& supervisor_;
  Clock& clock_;
  HeartbeatPin& heartbeat_;
  logic::main_switch::MainSwitch* main_switch_ = nullptr;
  EnablePin* enable_pin_ = nullptr;
  Co2Plan* co2_plan_ = nullptr;
  logic::locks::Locks* locks_ = nullptr;
  std::optional<logic::co2_feedback::Co2Feedback> co2_feedback_;
  // FW-S29, FW-S17: the check kept the main switch off in this cycle.
  bool fw_s29_off_ = false;
  void evaluate_main_switch(Cycle& cycle, const logic::mcp23017::Step& last);
  bool main_switch_on_at(const logic::mcp23017::Step& step) const;
  void check_co2_feedback(Cycle& cycle, std::uint64_t now_us, std::uint16_t target);
  bool co2_allowed(const logic::mcp23017::Step& step, std::uint64_t now_us);
  std::uint32_t heartbeats_sent_ = 0;
  std::uint64_t first_heartbeat_us_ = 0;
  bool started_ = false;
  std::uint64_t last_start_us_ = 0;
  bool has_heartbeat_ = false;
  std::uint64_t last_heartbeat_us_ = 0;
};

}  // namespace logic::control_loop
