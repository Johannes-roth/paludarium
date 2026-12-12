#include "logic/control_loop.h"

namespace logic::control_loop {

namespace {

// FW-S05, FW-S17 (off wins): no rule of section S switches anything on yet,
// so every load is off and the circulation pump on (GPA2 Low).
constexpr std::uint16_t kOutputsUntilTheRulesCome = 0;

}  // namespace

std::uint64_t ControlLoop::next_cycle_us() const {
  if (!started_) return 0;
  const std::uint64_t anchor =
      has_heartbeat_ && last_heartbeat_us_ > last_start_us_ ? last_heartbeat_us_ : last_start_us_;
  return anchor + kHeartbeatPeriodUs;
}

Cycle ControlLoop::run_cycle() {
  Cycle cycle;
  started_ = true;
  last_start_us_ = clock_.now_us();
  cycle.read_us = last_start_us_;

  // FW-S06, FW-S27: read the inputs and read back the outputs.
  cycle.reading = mcp_.read_and_compare();
  const bool reading_done = cycle.reading.ok();

  // FW-S06: evaluate the rules with the current values (none yet) and set the
  // outputs. Written also after a failed reading: switching off never waits.
  const bool written = mcp_.write_outputs(kOutputsUntilTheRulesCome);

  if (!reading_done) {
    cycle.incomplete = Incomplete::kMcp23017Reading;
  } else if (!written) {
    cycle.incomplete = Incomplete::kMcp23017Write;
  }
  if (cycle.incomplete != Incomplete::kNo) return cycle;

  // FW-S06: the heartbeat, last, and never closer to the previous one than
  // kHeartbeatPeriodUs (WD-01 counts none closer than 100 ms).
  const std::uint64_t now = clock_.now_us();
  if (has_heartbeat_ && now - last_heartbeat_us_ < kHeartbeatPeriodUs) return cycle;
  if (!heartbeat_.send_pulse()) {
    cycle.pulse_failed = true;
    return cycle;
  }
  has_heartbeat_ = true;
  last_heartbeat_us_ = now;
  cycle.heartbeat = true;
  return cycle;
}

}  // namespace logic::control_loop
