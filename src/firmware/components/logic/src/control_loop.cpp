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
  cycle.read_start_us = last_start_us_;

  // FW-S06, FW-S27: read the inputs and read back the outputs, and FW-S25 for
  // an error or a deviation.
  cycle.mcp = supervisor_.run(last_start_us_);

  // FW-S06: evaluate the rules with the current values (none yet) and set the
  // outputs. Only after a usable reading: after a confirmed error FW-S25 has
  // already set every output off with the set-up, and a write behind a
  // reading with IOCON.BANK = 1 would reach other registers.
  if (cycle.mcp.usable) {
    cycle.outputs_set = mcp_.write_outputs(kOutputsUntilTheRulesCome);
    if (!cycle.outputs_set) {
      // An I²C error: FW-S25 from its repeat on, with the same levels.
      cycle.write_failed = true;
      cycle.after_write =
          supervisor_.after_write_error(clock_.now_us(), kOutputsUntilTheRulesCome);
    }
  }

  // FW-S23: the last reading of the cycle is in `last`, taken before now.
  cycle.read_end_us = clock_.now_us();

  const logic::mcp23017::Step& last = cycle.write_failed ? cycle.after_write : cycle.mcp;
  if (!last.done) {
    cycle.incomplete = Incomplete::kMcp23017Reset;
    return cycle;
  }

  // FW-S06: the heartbeat, last, and never closer to the previous one than
  // kHeartbeatPeriodUs (WD-01 counts none closer than 100 ms).
  const std::uint64_t now = clock_.now_us();
  if (has_heartbeat_ && now - last_heartbeat_us_ < kHeartbeatPeriodUs) return cycle;
  if (!heartbeat_.send_pulse()) {
    cycle.pulse_failed = true;
    return cycle;
  }
  has_heartbeat_ = true;
  // #394: the time after send_pulse(), an upper bound for the start of the
  // pulse. A task held up between reading the clock and starting the pulse
  // (e.g. while the other core writes the flash) sent it later than `now`;
  // counted from `now`, the next one could come closer than 100 ms (WD-01).
  // The price: a task held up after the pulse started and before this line
  // delays the next one by that time too, so the gap of FW-S08 (below 1 s)
  // holds for a hold-up of up to approx. 750 ms instead of 1 s. Either way
  // only the watchdog steps in, the safe side.
  last_heartbeat_us_ = clock_.now_us();
  cycle.heartbeat = true;
  return cycle;
}

}  // namespace logic::control_loop
