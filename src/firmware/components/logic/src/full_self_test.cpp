#include "logic/full_self_test.h"

namespace logic::full_self_test {

Step FullSelfTest::cycle(std::uint64_t now_us, std::optional<std::uint64_t> last_heartbeat_us,
                         std::optional<bool> gpb3) {
  Step s;
  if (!running_) {
    if (!requested_) return s;
    requested_ = false;
    // FW-S15: the note first. E265 (a): without it the reset by the
    // watchdog would be an unplanned restart without the full test after
    // it: then no pause, the heartbeats go on.
    if (!note_.write(Result::kNone)) {
      s.start_failed = true;
      return s;
    }
    running_ = true;
    read_ = false;
    result_ = Result::kNone;
    // E250: GPB3 "enabled" right before the heartbeats are held back, from
    // the reading of this cycle, the first without a heartbeat. Without it
    // the removal of the enable (WD-02) cannot be checked.
    enabled_before_ = gpb3.value_or(false);
    since_us_ = last_heartbeat_us.value_or(now_us);
    s.started = true;
    s.hold = true;
    return s;
  }
  // E265 (b): a trigger while a test runs is ignored.
  requested_ = false;

  const std::uint64_t elapsed = now_us - since_us_;
  if (!read_ && elapsed >= kReadAfterUs) {
    // FW-S15, E250: GPB3 read once, approx. 5 s after the last heartbeat,
    // not earlier. It must show "not enabled" (WD-02).
    read_ = true;
    if (!enabled_before_ || !gpb3.has_value()) {
      result_ = Result::kNotRead;
    } else {
      result_ = *gpb3 ? Result::kEnabled : Result::kNotEnabled;
    }
    s.read = true;
    s.result = result_;
    // A result that cannot be written leaves the note without one: after
    // the restart the log entry "Self-test incomplete" (E250).
    s.result_written = note_.write(result_);
  }
  if (elapsed >= kGiveUpAfterUs) {
    // FW-S15: the reset via Q4 did not come. Heartbeats again from this
    // cycle on, the note deleted, so that a later restart is not taken as
    // planned (E255 (3)). E265 (c): a note that cannot be deleted is only
    // reported, no second try (FW-S08).
    running_ = false;
    s.gave_up = true;
    s.result = result_;
    s.note_deleted = note_.erase();
    s.enables_without_heartbeats = result_ == Result::kEnabled;
    s.incomplete = result_ == Result::kNotRead || result_ == Result::kNone;
    return s;
  }
  s.hold = true;
  return s;
}

}  // namespace logic::full_self_test
