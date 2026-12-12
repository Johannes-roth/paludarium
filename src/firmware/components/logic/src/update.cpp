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

bool Validation::after_cycle(const logic::control_loop::Cycle& cycle) {
  if (!pending()) return false;
  // The last reading of the cycle: after a failed write, the one FW-S25 took
  // after it.
  const logic::mcp23017::Reading& reading =
      cycle.write_failed ? cycle.after_write.reading : cycle.mcp.reading;
  // FW-S23: only readings after the first own heartbeat count. The reading
  // of the cycle that sends it was taken before it went out.
  if (own_heartbeat_) {
    if (enabled(reading)) {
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
