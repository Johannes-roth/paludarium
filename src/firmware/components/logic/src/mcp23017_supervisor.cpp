#include "logic/mcp23017_supervisor.h"

namespace logic::mcp23017 {

Cause cause_of(const Reading& reading) {
  if (!reading.bus_ok) return Cause::kConnection;
  if (reading.ok()) return Cause::kNone;
  // An output deviates only by its level. Everything else is the
  // configuration, a missing set-up included.
  const bool configuration = !reading.set_up || reading.iocon_deviates ||
                             reading.direction_deviates != 0 || reading.pull_up_deviates != 0 ||
                             reading.polarity_deviates != 0;
  return configuration ? Cause::kConfiguration : Cause::kOutput;
}

void Supervisor::off(Step& step) const {
  step.main_switch_off = true;
  step.ato_and_fertilizer_off = true;
}

Step Supervisor::run(std::uint64_t now_us) {
  Step step;
  switch (state_) {
    case State::kAwaitingReset:
      // Step 3: no transfer and no heartbeat until the watchdog resets.
      off(step);
      return step;

    case State::kOutOfLoop:
      // Step 4: not part of the cycle, so the cycle is done without it.
      off(step);
      step.done = true;
      if (now_us - last_try_us_ < kRetryOutOfLoopUs) return step;
      last_try_us_ = now_us;
      if (set_up_and_read_back(step)) {
        // Part of the cycle again, as after step 2. The main switch stays off
        // in this cycle and comes back after its usual checks.
        state_ = State::kRunning;
        alarm_active_ = false;
        step.alarm_ended = true;
        step.usable = true;
      }
      return step;

    case State::kRunning:
      break;
  }

  step.reading = mcp_.read_and_compare();
  if (!step.reading.ok()) {
    // Step 1: once at once.
    step.repeated = true;
    step.reading = mcp_.read_and_compare();
  }
  if (step.reading.ok()) {
    // A reading that is fine after the restart of step 3: the fault is gone.
    after_restart_ = false;
    step.usable = true;
    step.done = true;
    return step;
  }
  confirmed(step, now_us);
  return step;
}

Step Supervisor::after_write_error(std::uint64_t now_us, std::uint16_t levels) {
  Step step;
  // Step 1: once at once, then read back (#340). A write that fails again
  // leaves the reading empty: its cause is the connection.
  step.repeated = true;
  if (mcp_.write_outputs(levels)) step.reading = mcp_.read_and_compare();
  if (step.reading.ok()) {
    step.usable = true;
    step.done = true;
    return step;
  }
  confirmed(step, now_us);
  return step;
}

bool Supervisor::too_many_faults(std::uint64_t now_us) {
  int in_the_last_hour = 0;
  for (int i = 0; i < fault_count_; ++i) {
    if (now_us - faults_us_[i] < kFaultWindowUs) ++in_the_last_hour;
  }
  // Keep the newest ones: the oldest is replaced.
  if (fault_count_ < kMaxFaultsPerHour) {
    faults_us_[fault_count_++] = now_us;
  } else {
    int oldest = 0;
    for (int i = 1; i < kMaxFaultsPerHour; ++i) {
      if (faults_us_[i] < faults_us_[oldest]) oldest = i;
    }
    faults_us_[oldest] = now_us;
  }
  return in_the_last_hour >= kMaxFaultsPerHour;
}

bool Supervisor::set_up_and_read_back(Step& step) {
  step.set_up_again = true;
  // FW-S25: free the bus, then FW-S05 from its start (all outputs off first).
  const bool bus = bus_.free_bus();
  bool ok = bus && mcp_.set_up();
  if (ok) {
    step.reading = mcp_.read_and_compare();
    ok = step.reading.ok();
  } else {
    step.reading = Reading{};
  }
  step.set_up_again_ok = ok;
  return ok;
}

void Supervisor::confirmed(Step& step, std::uint64_t now_us) {
  // Step 2: main switch off at once, ATO and fertilizer disabled, alarm.
  shutdown_.main_switch_off();
  shutdown_.ato_and_fertilizer_off();
  off(step);
  step.confirmed = cause_of(step.reading);
  step.confirmed_reading = step.reading;
  alarm_active_ = true;
  // The fault still there at the start after the restart of step 3 is that
  // same fault: it does not count again. Every new one after it counts.
  const bool too_many = !after_restart_ && too_many_faults(now_us);

  // Set up again also on the fourth fault in one hour: it switches every
  // output off before the watchdog takes over.
  const bool ok = set_up_and_read_back(step);
  if (ok && !too_many) {
    after_restart_ = false;
    alarm_active_ = false;
    step.alarm_ended = true;
    step.usable = true;
    step.done = true;
    return;
  }
  if (after_restart_) {
    // Step 4: the fault is still there after the restart of step 3.
    after_restart_ = false;
    state_ = State::kOutOfLoop;
    last_try_us_ = now_us;
    step.left_the_loop = true;
    step.usable = false;
    step.done = true;
    return;
  }
  // Step 3.
  step.note_written = note_.write();
  step.reset_requested = true;
  state_ = State::kAwaitingReset;
  step.usable = false;
  step.done = false;
}

}  // namespace logic::mcp23017
