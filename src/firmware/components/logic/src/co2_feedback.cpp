#include "logic/co2_feedback.h"

namespace logic::co2_feedback {

using logic::locks::kCo2Feedback;
using logic::locks::kMainSwitchAfterCo2;

Output Co2Feedback::update(const Inputs& in) {
  Output out;
  Events& ev = out.events;

  // FW-S29, connection table G48: GPA6 High = unpowered, Low = energized.
  Mismatch now = Mismatch::kNone;
  if (in.check_runs) {
    if (in.should_be_open && in.gpa6_high) now = Mismatch::kUnpowered;
    if (!in.should_be_open && !in.gpa6_high) now = Mismatch::kEnergized;
  }
  // FW-S29: without a break. A pause of the check (FW-S14), a match or the
  // other mismatch starts it again.
  if (now != mismatch_) {
    mismatch_ = now;
    since_us_ = in.now_us;
    raised_ = false;
  }
  if (mismatch_ == Mismatch::kNone || in.now_us - since_us_ < kMismatchUs) return out;

  if (mismatch_ == Mismatch::kUnpowered) {
    // FW-S29, E197: the warning and CO2 locked (FW-S57); the main switch
    // stays on: no CO2 flows.
    if (!raised_) {
      raised_ = true;
      ev.unpowered = true;
      locks_.lock(kCo2Feedback);
    }
    return out;
  }

  // FW-S29: "energized" although the valve should be closed: the alarm and
  // CO2 locked (FW-S57), at once also within the CO2 time.
  if (!raised_) {
    raised_ = true;
    ev.energized = true;
    ev.waits_for_co2_end = in.within_co2_time;
    locks_.lock(kCo2Feedback);
  }
  // FW-S29, E110: the main switch off at once, within the CO2 time only at
  // its end: the mismatch is still running then, so GPA6 still shows
  // "energized". Locked until "Re-enable" (FW-S57, E202 (2)): with the main
  // switch off GPA6 cannot show whether the fault is gone.
  if (!in.within_co2_time) {
    out.main_switch_off = true;
    if (!locks_.held(kMainSwitchAfterCo2)) {
      locks_.lock(kMainSwitchAfterCo2);
      ev.main_switch_locked = true;
    }
  }
  return out;
}

}  // namespace logic::co2_feedback
