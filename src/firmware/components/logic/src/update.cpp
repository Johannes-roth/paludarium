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
  const std::uint64_t now_us = cycle.read_us;
  if (!pending()) return false;
  // FW-S23: only readings after the first own heartbeat count. The reading
  // of the cycle that sends it was taken before it went out.
  if (own_heartbeat_) {
    if (enabled(cycle.reading)) {
      if (!enabled_) {
        enabled_ = true;
        enabled_since_us_ = now_us;
      }
    } else {
      enabled_ = false;
    }
  }
  if (cycle.heartbeat) own_heartbeat_ = true;
  if (enabled_ && now_us - enabled_since_us_ >= kValidAfterEnableUs) {
    marked_ = true;
    return true;
  }
  return false;
}

}  // namespace logic::update
