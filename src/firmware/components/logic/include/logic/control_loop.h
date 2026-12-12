// The control loop: one loop cycle reads the MCP23017 and compares it
// (FW-S27), evaluates the rules, sets the outputs and only then sends the
// heartbeat to the watchdog (FW-S06). Nothing else sends a heartbeat: a cycle
// that hangs, or that leaves out the MCP23017, sends none, and the watchdog
// removes the enable (WD-02).
//
// What the rules of section S decide comes with their issues. Until then the
// cycle keeps every load off and the circulation pump on, the state of the
// set-up (FW-S05).
//
// The reaction to an I²C error or a deviation of the MCP23017 is FW-S25
// (issue #340). Until it is there, such an error is not handled, so the cycle
// is not complete and sends no heartbeat (FW-S06): the watchdog takes over.
//
// This file is part of the logic: it uses no ESP-IDF header and builds on the
// computer (E225). The hardware side gives the clock and the pin.
#pragma once

#include <cstdint>

#include "logic/mcp23017.h"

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

// Why a cycle was not complete (FW-S06).
enum class Incomplete : std::uint8_t {
  kNo,
  // The reading of the MCP23017 failed or deviates (FW-S27). Not handled
  // until FW-S25 is there.
  kMcp23017Reading,
  // The outputs could not be written.
  kMcp23017Write,
};

// What one cycle did.
struct Cycle {
  logic::mcp23017::Reading reading;
  // When the cycle read the MCP23017 (its start). What the reading shows
  // holds for this time, not for the end of the cycle (FW-S23).
  std::uint64_t read_us = 0;
  Incomplete incomplete = Incomplete::kNo;
  // A heartbeat was sent at the end of this cycle.
  bool heartbeat = false;
  // Complete, but the heartbeat pin did not take the pulse.
  bool pulse_failed = false;
};

class ControlLoop {
 public:
  ControlLoop(logic::mcp23017::Mcp23017& mcp, Clock& clock, HeartbeatPin& heartbeat)
      : mcp_(mcp), clock_(clock), heartbeat_(heartbeat) {}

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
  Clock& clock_;
  HeartbeatPin& heartbeat_;
  bool started_ = false;
  std::uint64_t last_start_us_ = 0;
  bool has_heartbeat_ = false;
  std::uint64_t last_heartbeat_us_ = 0;
};

}  // namespace logic::control_loop
