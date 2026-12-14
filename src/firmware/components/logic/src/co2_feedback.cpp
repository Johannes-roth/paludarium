#include "logic/co2_feedback.h"

namespace logic::co2_feedback {

Events Co2Feedback::update(const Inputs& in) {
  Events ev;

  // FW-S29, connection table G48: GPA6 High = unpowered, Low = energized.
  Mismatch now = Mismatch::kNone;
  if (in.check_runs) {
    if (in.should_be_open && in.gpa6_high) now = Mismatch::kUnpowered;
    if (!in.should_be_open && !in.gpa6_high) now = Mismatch::kEnergized;
  }
  // FW-S29, E267 (3): without a break. A pause of the check (FW-S14), a
  // match or the other mismatch starts the approx. 2 s again.
  if (now != mismatch_) {
    if (mismatch_ == Mismatch::kUnpowered && raised_) ev.unpowered_ended = true;
    mismatch_ = now;
    since_us_ = in.now_us;
    raised_ = false;
  }
  if (mismatch_ == Mismatch::kNone || raised_ || in.now_us - since_us_ < kMismatchUs) return ev;

  raised_ = true;
  if (mismatch_ == Mismatch::kUnpowered) {
    // FW-S29, E267 (2): the warning, no lock: no CO2 flows.
    ev.unpowered_raised = true;
  } else {
    // FW-S29, E267 (1): the alarm.
    ev.energized = true;
  }
  return ev;
}

}  // namespace logic::co2_feedback
