// When a new firmware marks itself as valid (FW-S23), see update.h.
#include "logic/update.h"

#include "pins.h"

namespace logic::update {

bool enabled(const logic::mcp23017::Reading& reading) {
  // Connection table B09: GPB3, High = enabled. inputs is empty when the
  // reading cannot be trusted (e.g. a pull-up on GPB3 reads "enabled", E210).
  if (!reading.inputs.has_value()) return false;
  return ((*reading.inputs >> pins::mcp::kWatchdogFeedback) & 1u) != 0;
}

bool i2c_error_in(const logic::control_loop::Cycle& cycle) {
  // FW-S25: a repeat (of a reading or of a failed write), a confirmed error
  // or a new set-up, in the reading or after the write.
  const auto error = [](const logic::mcp23017::Step& step) {
    return step.repeated || step.confirmed != logic::mcp23017::Cause::kNone ||
           step.set_up_again;
  };
  return error(cycle.mcp) || cycle.write_failed || error(cycle.after_write);
}

bool Validation::after_cycle(const logic::control_loop::Cycle& cycle) {
  if (!pending()) return false;
  // The last reading of the cycle: after a failed write, the one FW-S25 took
  // after it. Since E252 a cycle with a failed write is a break anyway, so
  // the choice only keeps the reading consistent with the loop.
  const logic::mcp23017::Reading& reading =
      cycle.write_failed ? cycle.after_write.reading : cycle.mcp.reading;
  // FW-S23: only readings after the first own heartbeat count. The reading
  // of the cycle that sends it was taken before it went out.
  if (own_heartbeat_) {
    // E252: a cycle with an I²C error is a break, also when FW-S25 repaired
    // it in the same cycle and its last reading shows "enabled".
    if (enabled(reading) && !i2c_error_in(cycle)) {
      if (!enabled_) {
        // The enable is known from the end of the window on (a later time
        // only shortens the 10 s).
        enabled_ = true;
        enabled_since_us_ = cycle.read_end_us;
      }
    } else {
      enabled_ = false;
    }
  }
  if (cycle.heartbeat) own_heartbeat_ = true;
  // It held at least until the start of the window of this reading (an
  // earlier time only shortens the 10 s). In the cycle that started the
  // enable the start lies before enabled_since_us_: not yet.
  if (enabled_ && cycle.read_start_us >= enabled_since_us_ &&
      cycle.read_start_us - enabled_since_us_ >= kValidAfterEnableUs) {
    marked_ = true;
    return true;
  }
  return false;
}

}  // namespace logic::update
