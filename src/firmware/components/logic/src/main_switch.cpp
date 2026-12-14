#include "logic/main_switch.h"

namespace logic::main_switch {

namespace {

constexpr std::uint8_t kSteps1And2 = step_bit(1) | step_bit(2);
constexpr std::uint8_t kSteps3To5 = step_bit(3) | step_bit(4) | step_bit(5);

}  // namespace

void MainSwitch::skip_steps_1_and_2(Events& ev) {
  // FW-S13, E142: steps 1 and 2 skipped, the log entry, no notice.
  ev.skipped |= kSteps1And2;
  ev.incomplete = true;
  state_ = State::kAwaitEnable;
}

void MainSwitch::end(Events& ev, std::uint8_t skipped) {
  if (skipped != 0) {
    // FW-S13, E9: what did not run is not reported as passed.
    ev.skipped |= skipped;
    ev.incomplete = true;
  }
  ev.done = true;
  state_ = State::kOperation;
}

Output MainSwitch::update(const Inputs& in) {
  Output out;
  Events& ev = out.events;
  const bool usable = in.watchdog_enables.has_value() && in.voltage_behind.has_value();
  const bool enabled = usable && *in.watchdog_enables;
  const bool voltage = usable && *in.voltage_behind;
  bool enable = false;

  // FW-S17 (off wins): while a case of its list or a lock keeps the main
  // switch off, GPIO15 is off, and a step that needs GPIO15 cannot be
  // judged. The self-test ends with the log entry, without a result of the
  // steps left and without an alarm of the test (E257, E9). A lock before
  // step 2 or before step 3 skips those steps below (FW-S57, E200).
  const bool kept_off = in.off_cases != 0;

  const bool full = full_test_.has_value();
  if (first_update_) {
    first_update_ = false;
    // FW-S15, E250: the result of the note. "enabled": the watchdog kept the
    // enable in the pause of the heartbeats (warning). "not read" or no
    // result: WD-02 was not checked (the log entry, E9).
    if (full && *full_test_ == full_self_test::Result::kEnabled) {
      ev.enables_without_heartbeats = true;
      e249_warned_ = true;
    } else if (full && (*full_test_ == full_self_test::Result::kNotRead ||
                        *full_test_ == full_self_test::Result::kNone)) {
      ev.incomplete = true;
    }
  }

  // FW-S13, E249: "enabled" before the first own heartbeat after power-on is
  // a fault, the watchdog needs three (WD-04). In the full test (FW-S15)
  // with every reset reason. Checked before the abort of E257: the warning
  // is not a step and comes also when FW-S25 ends the test in the first
  // cycle. Once per start, also together with the result of the note.
  const bool enabled_early = enabled && in.heartbeats_sent == 0;
  if (!e249_warned_ && enabled_early && (after_power_on_ || full)) {
    ev.enables_without_heartbeats = true;
    e249_warned_ = true;
  }
  if (full && state_ == State::kStep1 && enabled_early) {
    // FW-S15, E249: "enabled" before the first heartbeat: step 2 would switch
    // on the main switch like step 4, also when it is locked (E200, E141): it
    // is left out, the warning stands in for the log entry. "Enabled" only
    // after the first heartbeat leaves out nothing: steps 1 and 2 run as at
    // every start (FW-S13, E263).
    full_no_step2_ = true;
  }
  const bool locked_in_a_step = in.locked && (state_ == State::kStep2 || state_ == State::kStep3 ||
                                              state_ == State::kStep4 || state_ == State::kStep5);
  if (kept_off || locked_in_a_step) {
    switch (state_) {
      case State::kStep1: end(ev, kSteps1And2 | kSteps3To5); break;
      case State::kStep2: end(ev, step_bit(2) | kSteps3To5); break;
      case State::kAwaitEnable: end(ev, kSteps3To5); break;
      case State::kStep3: end(ev, kSteps3To5); break;
      case State::kStep4: end(ev, step_bit(4) | step_bit(5)); break;
      case State::kStep5: end(ev, step_bit(5)); break;
      case State::kNoEnable:
      case State::kOperation: break;
    }
  }

  if (state_ == State::kStep1) {
    if (!usable) {
      // E263, WD-04: once the second heartbeat has gone out, step 2 no
      // longer fits: it must be on while the second goes out.
      if (in.heartbeats_sent > kStep1MaxHeartbeatsSent) skip_steps_1_and_2(ev);
    } else if (enabled_early && !full) {
      // FW-S13, E142: "enabled" before the first own heartbeat: steps 1 and
      // 2 skipped with the log entry (the warning of E249 is set above). In
      // the full test step 1 always runs (FW-S15). "Enabled" only after the
      // first heartbeat skips nothing (E263): step 2 then finds a watchdog
      // that enables too early.
      skip_steps_1_and_2(ev);
    } else if (!voltage) {
      // FW-S13 step 1: GPIO15 off, the watchdog off, +12V_SW off. In the
      // full test with "enabled": GPIO15 off, +12V_SW off.
      ev.passed |= step_bit(1);
      if (in.locked) {
        // FW-S57, FW-S17: a locked main switch keeps GPIO15 off, step 2
        // would switch it on.
        ev.skipped |= step_bit(2);
        ev.incomplete = true;
        state_ = State::kAwaitEnable;
      } else if (full_no_step2_) {
        // FW-S15, E249: step 2 left out, the warning stands in for the log
        // entry (above).
        ev.skipped |= step_bit(2);
        state_ = State::kAwaitEnable;
      } else if (in.heartbeats_sent <= kStep1MaxHeartbeatsSent) {
        // FW-S13 step 2, E263: GPIO15 on, so that the second heartbeat goes
        // out while it is on (WD-04).
        state_ = State::kStep2;
        enable = true;
      } else {
        ev.skipped |= step_bit(2);
        ev.incomplete = true;
        state_ = State::kAwaitEnable;
      }
    } else if (in.heartbeats_sent >= kStep1MaxHeartbeatsSent) {
      // FW-S13 step 1, E256, E263: +12V_SW is still up in the last cycle
      // before the second heartbeat, step 2 can no longer start: Q1
      // shorted, or Q2 and Q3 both (warning). Step 2 is left out, step 3
      // waits the approx. 10 s.
      ev.failed |= step_bit(1);
      ev.skipped |= step_bit(2);
      // FW-S15, E249: in the full test with "enabled" before the first
      // heartbeat the warning stands in for the log entry.
      if (!full_no_step2_) ev.incomplete = true;
      state_ = State::kAwaitEnable;
    }
  } else if (state_ == State::kStep2) {
    // FW-S13 step 2, E263: GPIO15 stays on until the second heartbeat has
    // gone out, also when GPB3 shows "enabled" by then; GPB6 is read in the
    // cycle after it and GPIO15 goes off again in that cycle, before its
    // heartbeat, the third. Without a usable reading GPIO15 goes off at once
    // and step 2 is left out (E258).
    if (!usable) {
      ev.skipped |= step_bit(2);
      ev.incomplete = true;
      state_ = State::kAwaitEnable;
    } else if (in.heartbeats_sent < kStep2ReadWithHeartbeatsSent) {
      enable = true;
    } else {
      if (voltage) {
        // Q3 shorted, or the watchdog enables with the first or the second
        // heartbeat (warning).
        ev.failed |= step_bit(2);
      } else {
        ev.passed |= step_bit(2);
      }
      state_ = State::kAwaitEnable;
    }
  }

  if (state_ == State::kAwaitEnable) {
    if (in.locked) {
      // FW-S13, E200: with a locked main switch steps 3 to 5 are skipped,
      // only the alarm of the cause comes (FW-S19).
      end(ev, kSteps3To5);
    } else if (enabled) {
      state_ = State::kStep3;
      since_us_ = in.now_us;
    } else if (in.heartbeats_sent > 0 && in.now_us - in.first_heartbeat_us >= kEnableWithinUs) {
      // FW-S13, E200: no enable within approx. 3 s: steps 3 to 5 skipped,
      // GPIO15 stays off. The alarm "Watchdog does not enable" and its way
      // back follow in way_back() (FW-S11).
      ev.skipped |= kSteps3To5;
      ev.incomplete = true;
      state_ = State::kNoEnable;
    }
  }

  // E257: steps 3 to 5 need the enable at GPB3. Without it a step would
  // judge a main switch the watchdog holds off: the test ends with the log
  // entry, FW-S10 and FW-S11 take over.
  if (usable && !enabled) {
    if (state_ == State::kStep3) end(ev, kSteps3To5);
    if (state_ == State::kStep4) end(ev, step_bit(4) | step_bit(5));
    if (state_ == State::kStep5) end(ev, step_bit(5));
  }

  if (state_ == State::kStep3 && usable) {
    // FW-S13 step 3: GPIO15 off, the watchdog on: +12V_SW off within
    // approx. 10 s (it can still be falling after a software restart).
    const bool timed_out = in.now_us - since_us_ >= kOffWithinUs;
    if (!voltage || timed_out) {
      if (voltage) {
        ev.failed |= step_bit(3);  // Q2 shorted (warning)
      } else {
        ev.passed |= step_bit(3);
      }
      // FW-S13 step 4: GPIO15 on, judged in the next cycle.
      state_ = State::kStep4;
      enable = true;
    }
  } else if (state_ == State::kStep4) {
    enable = true;
    if (usable) {
      if (voltage) {
        ev.passed |= step_bit(4);
      } else {
        // Q1 open, R2 open, chain broken: the main switch does not turn on,
        // the loads cannot run (alarm, E197).
        ev.failed |= step_bit(4);
      }
      if (voltage) {
        // FW-S13 step 5: GPIO15 off, +12V_SW off within approx. 10 s.
        state_ = State::kStep5;
        since_us_ = in.now_us;
        enable = false;
      } else {
        // E258, E9: +12V_SW was never up, step 5 cannot test its removal.
        end(ev, step_bit(5));
      }
    }
  } else if (state_ == State::kStep5 && usable) {
    const bool timed_out = in.now_us - since_us_ >= kOffWithinUs;
    if (!voltage) {
      ev.passed |= step_bit(5);
      end(ev, 0);
    } else if (timed_out) {
      ev.failed |= step_bit(5);  // R1 open, Q1 stuck (warning)
      end(ev, 0);
    }
  }

  // FW-S10, FW-S11 (E266): GPB3 "not enabled" after the self-test.
  way_back(in, usable, enabled, ev);

  // Operation: GPIO15 on, unless FW-S11 or the rule below keeps it off.
  if (state_ == State::kOperation && wait_ != Wait::kStableEnable) enable = true;
  // FW-S17 (off wins), FW-S57: never on while a case or a lock keeps it
  // off, whatever the state.
  if (kept_off || in.locked) enable = false;

  // E142, E258: the log entry at most once per start.
  if (ev.incomplete) {
    if (incomplete_written_) ev.incomplete = false;
    incomplete_written_ = true;
  }

  out.enable = enable;
  track_on(in, enable, ev);
  return out;
}

void MainSwitch::way_back(const Inputs& in, bool usable, bool enabled, Events& ev) {
  if (state_ != State::kOperation && state_ != State::kNoEnable) return;
  if (state_ == State::kNoEnable && wait_ == Wait::kNone) {
    // FW-S11 at the start: no enable within approx. 3 s of heartbeats
    // (above). GPIO15 stays off, the alarm.
    wait_ = Wait::kStableEnable;
    stable_since_valid_ = false;
    ev.no_enable_raised = true;
  }
  if (!usable) {
    // E258, E9: whether the enable is there is not known: a break of the
    // approx. 60 s. No new reaction: FW-S25 handles the reading.
    stable_since_valid_ = false;
    return;
  }
  if (!enabled) {
    stable_since_valid_ = false;
    // FW-S11: "not enabled" although the heartbeats ran without a gap for
    // approx. 3 s. Also an intervention whose enable does not come back
    // within that time, and every dropout of a GPB3 that flickers.
    const bool heartbeats_ran = in.gapless_since_us.has_value() &&
                                in.now_us - *in.gapless_since_us >= kEnableWithinUs;
    if (heartbeats_ran) {
      if (wait_ != Wait::kStableEnable) {
        wait_ = Wait::kStableEnable;
        ev.no_enable_raised = true;
      }
    } else if (wait_ == Wait::kNone) {
      // FW-S10: after a gap in the own heartbeats: an intervention without a
      // restart, the notice. GPIO15 stays on, the loads are off (FW-S14).
      wait_ = Wait::kNewEnable;
      ev.intervention = true;
    }
    return;
  }
  // GPB3 shows the enable.
  if (wait_ == Wait::kNewEnable) {
    // FW-S10: the new enable. The loads follow FW-S14 (track_on()).
    wait_ = Wait::kNone;
  } else if (wait_ == Wait::kStableEnable) {
    if (!stable_since_valid_) {
      stable_since_valid_ = true;
      stable_since_us_ = in.now_us;
    }
    if (in.now_us - stable_since_us_ >= kStableEnableUs) {
      // FW-S11, E266: approx. 60 s of stable enable: GPIO15 on again, the
      // alarm ends, every time. The loads follow FW-S14 as after FW-S10.
      wait_ = Wait::kNone;
      stable_since_valid_ = false;
      ev.no_enable_ended = true;
      state_ = State::kOperation;
    }
  }
}

void MainSwitch::track_on(const Inputs& in, bool enable, Events& ev) {
  // FW-S14: GPIO15 on and GPB3 "enabled", both without a break. A reading
  // that cannot be used counts as a break (E258): whether the enable is there is
  // not known then. Only after the self-test (FW-S13: before loads).
  const bool both = state_ == State::kOperation && enable && in.watchdog_enables.has_value() &&
                    *in.watchdog_enables;
  if (!both) {
    both_since_valid_ = false;
    if (on_) ev.turned_off = true;
    on_ = false;
    return;
  }
  if (!both_since_valid_) {
    both_since_valid_ = true;
    both_since_us_ = in.now_us;
  }
  if (!on_ && in.now_us - both_since_us_ > kOnAfterUs) {
    on_ = true;
    ev.turned_on = true;
  }
}

}  // namespace logic::main_switch
