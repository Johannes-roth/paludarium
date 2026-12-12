#include "logic/restart_notice.h"

namespace logic::restart_notice {

Notice decide(const Start& start) {
  Notice notice;
  // E255 (1): with or without a notice.
  notice.delete_stored = !start.time_valid && start.stored;
  // FW-S21: a core dump already reported counts as none, even if this crash
  // wrote one with the same checksum: then its reason is not named (E9), the
  // reset reason still makes it a crash.
  const bool new_core_dump =
      start.core_dump && !(start.reported && start.reported_checksum == start.core_dump_checksum);

  // E255 (2): the first reason that applies.
  if (new_core_dump || start.reset == ResetKind::kCrash) {
    notice.reason = Reason::kCrash;
    notice.from_core_dump = new_core_dump;
  } else if (start.planned) {
    // FW-S21: an update or the full self-test gives no notice.
    return notice;
  } else if (start.i2c_note) {
    notice.reason = Reason::kI2cError;
  } else if (start.reset == ResetKind::kBrownout) {
    notice.reason = Reason::kBrownout;
  } else {
    notice.reason = Reason::kPowerOutageOrWatchdog;
  }
  notice.give = true;

  // FW-S04, E255 (1): only from a valid time, and never a negative one (E9).
  if (start.time_valid && start.stored && start.stored_utc_s <= start.now_utc_s) {
    notice.has_downtime = true;
    notice.downtime_s = start.now_utc_s - start.stored_utc_s;
  }

  if (new_core_dump) {
    notice.mark_reported = true;
    notice.checksum_to_mark = start.core_dump_checksum;
  }
  return notice;
}

}  // namespace logic::restart_notice
