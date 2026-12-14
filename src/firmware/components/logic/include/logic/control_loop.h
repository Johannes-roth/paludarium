// The control loop: one loop cycle reads the MCP23017 and compares it
// (FW-S27), evaluates the rules, sets the outputs and only then sends the
// heartbeat to the watchdog (FW-S06). Nothing else sends a heartbeat: a cycle
// that hangs, or that leaves out the MCP23017 while it is part of the cycle,
// sends none, and the watchdog removes the enable (WD-02).
//
// What the rules of section S decide comes with their issues. So far the
// cycle opens the CO2 valve within the CO2 time of the day plan (FW-O02)
// while the main switch is on (FW-S14), and keeps every other load off and
// the circulation pump on, the state of the set-up (FW-S05). GPB7 carries
// the pattern of "Re-enable" (FW-S12, logic/re_enable.h).
//
// An I²C error or a deviation of the MCP23017 goes through FW-S25
// (logic/mcp23017_supervisor.h). Once it is handled the cycle counts as
// complete (FW-S06). Only when FW-S25 stops the heartbeats on purpose, or the
// full self-test holds them back (FW-S15), does the cycle send none: then the
// watchdog resets ESP32 and MCP23017.
//
// This file is part of the logic: it uses no ESP-IDF header and builds on the
// computer (E225). The hardware side gives the clock and the pin.
#pragma once

#include <array>
#include <cstdint>

#include "logic/co2_feedback.h"
#include "logic/full_self_test.h"
#include "logic/main_switch.h"
#include "logic/mcp23017.h"
#include "logic/mcp23017_supervisor.h"
#include "logic/locks.h"
#include "logic/re_enable.h"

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
  // FW-S15: the full self-test holds back the heartbeats on purpose, so
  // that the watchdog resets the ESP32 via Q4.
  kFullSelfTest,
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
  // FW-S15, E250: what the full self-test did in this cycle (only with
  // attach_full_self_test()).
  logic::full_self_test::Step full_self_test;
  // FW-O02, FW-S14: the output of the CO2 valve (GPA0) was written High in
  // this cycle: the valve should be open (the target of FW-S29).
  bool co2_open = false;
  // FW-S12: the output GPB7 (the pattern of "Re-enable") was written High
  // in this cycle.
  bool gpb7 = false;
  // FW-S19: what the notes "enable in progress" did in this cycle (only
  // with attach_locks()).
  logic::locks::Cycle locks;
  // FW-S29: what the check of the feedback of the CO2 switch did in this
  // cycle (only with attach_co2() and attach_locks()). With `energized` CO2
  // and the main switch were locked after GPIO15 went off, and
  // `co2_energized_stored` says whether the NVS took both locks.
  logic::co2_feedback::Events co2_feedback;
  bool co2_energized_stored = true;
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
  // attach_main_switch(), it stays closed. FW-S29: with attach_locks() too,
  // the feedback of the CO2 switch is checked in every cycle; the firmware
  // attaches both.
  void attach_co2(Co2Plan& plan) { co2_plan_ = &plan; }

  // FW-S15: the full self-test runs in every cycle, after the main switch
  // and before the heartbeat, and holds it back while it pauses.
  void attach_full_self_test(logic::full_self_test::FullSelfTest& test) {
    full_self_test_ = &test;
  }

  // FW-S12, E269: "Re-enable". Without this call GPB7 stays Low.
  void attach_re_enable(logic::re_enable::ReEnable& re_enable) { re_enable_ = &re_enable; }

  // FW-S19, FW-S57: the locks of the main switch and the CO2 valve, and the
  // note "enable in progress" before their first switch-on. Locks::start()
  // runs before the first cycle. Without this call nothing is locked and
  // no note is written.
  void attach_locks(logic::locks::Locks& locks) { locks_ = &locks; }

  // E269: the page with "Re-enable" is shown: the alarm of FW-S11 or a lock
  // of FW-S57 stands. False without attach_main_switch().
  bool re_enable_page_shown() const;
  // E269: which cause the page names (kNone: not shown).
  logic::re_enable::Page re_enable_page() const;

  // What a press on the page did.
  struct ReEnablePress {
    logic::re_enable::Pressed pressed;
    // FW-S57: the elements whose lock was lifted (bits of
    // logic::locks::bit()), and whether the NVS took it.
    std::uint8_t lifted = 0;
    bool lifted_stored = true;
    // The causes each element was locked for (logic::locks::Cause), before
    // the lift, by Element, for the end of their alarms.
    std::array<std::uint8_t, logic::locks::kElementCount> lifted_causes{};
  };

  // FW-S12, E269: a press on the page, from `source`, taken in the task of
  // the loop before run_cycle(). The pattern starts in the next cycle, every
  // lock is lifted at once (FW-S57). Does nothing without the page.
  ReEnablePress press_re_enable(logic::re_enable::Source source);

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
  logic::full_self_test::FullSelfTest* full_self_test_ = nullptr;
  logic::re_enable::ReEnable* re_enable_ = nullptr;
  logic::locks::Locks* locks_ = nullptr;
  // FW-S10, FW-S11: the first heartbeat of the run without a gap.
  std::uint64_t gapless_since_us_ = 0;
  // FW-S29: the check of the feedback, and that it found "energized" in this
  // cycle: the main switch and the valve are off in this cycle already.
  logic::co2_feedback::Co2Feedback co2_feedback_;
  bool co2_energized_now_ = false;
  void evaluate_main_switch(Cycle& cycle, const logic::mcp23017::Step& last);
  bool main_switch_on_at(const logic::mcp23017::Step& step) const;
  void check_co2_feedback(Cycle& cycle);
  bool co2_allowed(const logic::mcp23017::Step& step, std::uint64_t now_us, Cycle& cycle);
  std::uint32_t heartbeats_sent_ = 0;
  std::uint64_t first_heartbeat_us_ = 0;
  bool started_ = false;
  std::uint64_t last_start_us_ = 0;
  bool has_heartbeat_ = false;
  std::uint64_t last_heartbeat_us_ = 0;
};

}  // namespace logic::control_loop
