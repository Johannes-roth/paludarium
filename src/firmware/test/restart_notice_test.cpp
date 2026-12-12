// Unit tests of the notice "Restart" (FW-S21) and its downtime (FW-S04), with
// the order of E255. The values come from the rows FW-S04, FW-S21 and E255,
// not from restart_notice.h.
#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

#include "logic/restart_notice.h"

using logic::restart_notice::decide;
using logic::restart_notice::Notice;
using logic::restart_notice::Reason;
using logic::restart_notice::ResetKind;
using logic::restart_notice::Start;

namespace {

constexpr std::int64_t kNow = 1'800'000'000;  // 2027-01-15, UTC
constexpr std::uint32_t kDumpA = 0x1234'5678;
constexpr std::uint32_t kDumpB = 0x9ABC'DEF0;

// The device across its starts: the flash with the core dump, and the NVS
// with the checksum of the last reported one. It keeps what the notice says,
// as the hardware side does.
struct Device {
  bool core_dump = false;
  std::uint32_t checksum = 0;
  bool reported = false;
  std::uint32_t reported_checksum = 0;

  Notice start(ResetKind reset) {
    Start s;
    s.reset = reset;
    s.core_dump = core_dump;
    s.core_dump_checksum = checksum;
    s.reported = reported;
    s.reported_checksum = reported_checksum;
    const Notice n = decide(s);
    if (n.give && n.mark_reported) {
      reported = true;
      reported_checksum = n.checksum_to_mark;
    }
    return n;
  }
  // A crash: the core dump goes into the flash (FW-S18), over the old one.
  void crash(std::uint32_t dump) {
    core_dump = true;
    checksum = dump;
  }
};

Start plain() {
  Start s;
  s.reset = ResetKind::kOther;
  return s;
}

}  // namespace

// --- One notice each with the right reason -------------------------------

TEST(RestartNotice, FW_S21_core_dump_gives_crash_with_its_reason) {
  Start s = plain();  // the reset via EN by the watchdog looks like power-on
  s.core_dump = true;
  s.core_dump_checksum = kDumpA;
  const Notice n = decide(s);
  EXPECT_TRUE(n.give);
  EXPECT_EQ(n.reason, Reason::kCrash);
  EXPECT_TRUE(n.from_core_dump);
  EXPECT_TRUE(n.mark_reported);
  EXPECT_EQ(n.checksum_to_mark, kDumpA);
}

TEST(RestartNotice, FW_S21_panic_or_esp32_watchdog_is_a_crash_without_a_core_dump) {
  Start s = plain();
  s.reset = ResetKind::kCrash;
  const Notice n = decide(s);
  EXPECT_TRUE(n.give);
  EXPECT_EQ(n.reason, Reason::kCrash);
  EXPECT_FALSE(n.from_core_dump);
  EXPECT_FALSE(n.mark_reported);
}

TEST(RestartNotice, FW_S21_brownout) {
  Start s = plain();
  s.reset = ResetKind::kBrownout;
  const Notice n = decide(s);
  EXPECT_TRUE(n.give);
  EXPECT_EQ(n.reason, Reason::kBrownout);
  EXPECT_FALSE(n.mark_reported);
}

TEST(RestartNotice, FW_S21_after_the_restart_of_fw_s25_names_the_i2c_error) {
  Start s = plain();
  s.i2c_note = true;
  const Notice n = decide(s);
  EXPECT_TRUE(n.give);
  EXPECT_EQ(n.reason, Reason::kI2cError);
}

TEST(RestartNotice, FW_S21_without_any_of_them_power_outage_or_watchdog) {
  const Notice n = decide(plain());
  EXPECT_TRUE(n.give);
  EXPECT_EQ(n.reason, Reason::kPowerOutageOrWatchdog);
  EXPECT_FALSE(n.from_core_dump);
  EXPECT_FALSE(n.mark_reported);
}

// --- The core dump is reported once ---------------------------------------

TEST(RestartNotice, FW_S21_next_start_after_a_crash_no_longer_names_it) {
  Device d;
  d.crash(kDumpA);
  const Notice first = d.start(ResetKind::kOther);
  EXPECT_EQ(first.reason, Reason::kCrash);
  EXPECT_TRUE(first.from_core_dump);
  // A power outage later: the core dump is still in the flash, readable, but
  // reported.
  const Notice second = d.start(ResetKind::kOther);
  EXPECT_TRUE(second.give);
  EXPECT_EQ(second.reason, Reason::kPowerOutageOrWatchdog);
  EXPECT_FALSE(second.from_core_dump);
  EXPECT_FALSE(second.mark_reported);
  EXPECT_TRUE(d.core_dump);
  EXPECT_EQ(d.checksum, kDumpA);
}

TEST(RestartNotice, FW_S21_two_identical_crashes_with_reset_panic_give_two_notices) {
  Device d;
  d.crash(kDumpA);
  EXPECT_EQ(d.start(ResetKind::kCrash).reason, Reason::kCrash);
  d.crash(kDumpA);  // the same crash again, the same checksum
  const Notice n = d.start(ResetKind::kCrash);
  EXPECT_TRUE(n.give);
  EXPECT_EQ(n.reason, Reason::kCrash);
  // Counts as a start without a core dump: its reason is not named again.
  EXPECT_FALSE(n.from_core_dump);
}

TEST(RestartNotice, FW_S21_a_new_core_dump_after_a_reported_one_is_reported) {
  Device d;
  d.crash(kDumpA);
  d.start(ResetKind::kOther);
  d.crash(kDumpB);
  const Notice n = d.start(ResetKind::kOther);
  EXPECT_EQ(n.reason, Reason::kCrash);
  EXPECT_TRUE(n.from_core_dump);
  EXPECT_EQ(n.checksum_to_mark, kDumpB);
  EXPECT_EQ(d.reported_checksum, kDumpB);
}

TEST(RestartNotice, FW_S21_core_dump_with_checksum_0_and_nothing_reported_is_reported) {
  // No checksum in the NVS yet: its value 0 must not count as a reported
  // core dump with the checksum 0.
  Start s = plain();
  s.core_dump = true;
  s.core_dump_checksum = 0;
  s.reported = false;
  s.reported_checksum = 0;
  const Notice n = decide(s);
  EXPECT_TRUE(n.give);
  EXPECT_EQ(n.reason, Reason::kCrash);
  EXPECT_TRUE(n.from_core_dump);
  EXPECT_TRUE(n.mark_reported);
  EXPECT_EQ(n.checksum_to_mark, 0u);
}

// --- Planned restarts give none (E255 (3)) --------------------------------

TEST(RestartNotice, FW_S21_update_and_full_self_test_give_none) {
  // The first start of a new firmware not yet valid (FW-S23), and the start
  // with the note of the full self-test (FW-S15), also with a brownout.
  for (ResetKind reset : {ResetKind::kOther, ResetKind::kBrownout}) {
    Start s = plain();
    s.reset = reset;
    s.planned = true;
    s.time_valid = true;
    s.now_utc_s = kNow;
    s.stored = true;
    s.stored_utc_s = kNow - 5;
    const Notice n = decide(s);
    EXPECT_FALSE(n.give);
    EXPECT_FALSE(n.mark_reported);
  }
}

// --- Several reasons: the order of E255 (2) -------------------------------

TEST(RestartNotice, E255_crash_comes_before_a_planned_restart_and_the_i2c_error) {
  for (int which = 0; which < 2; ++which) {
    SCOPED_TRACE(which);
    Start s = plain();
    s.planned = which == 0;
    s.i2c_note = which == 1;
    s.core_dump = true;
    s.core_dump_checksum = kDumpA;
    const Notice n = decide(s);
    EXPECT_TRUE(n.give);
    EXPECT_EQ(n.reason, Reason::kCrash);
    Start p = s;
    p.core_dump = false;
    p.reset = ResetKind::kCrash;
    EXPECT_EQ(decide(p).reason, Reason::kCrash);
    EXPECT_TRUE(decide(p).give);
  }
}

TEST(RestartNotice, E255_i2c_error_comes_before_brownout) {
  Start s = plain();
  s.reset = ResetKind::kBrownout;
  s.i2c_note = true;
  const Notice n = decide(s);
  EXPECT_TRUE(n.give);
  EXPECT_EQ(n.reason, Reason::kI2cError);
}

TEST(RestartNotice, E255_planned_comes_before_the_i2c_error) {
  Start s = plain();
  s.i2c_note = true;
  s.planned = true;
  EXPECT_FALSE(decide(s).give);
}

// --- The downtime (FW-S04, E255 (1)) --------------------------------------

TEST(RestartNotice, FW_S04_downtime_from_the_last_stored_time) {
  Start s = plain();
  s.time_valid = true;
  s.now_utc_s = kNow;
  s.stored = true;
  s.stored_utc_s = kNow - 5 * 60;  // 5 min without power
  const Notice n = decide(s);
  EXPECT_TRUE(n.has_downtime);
  EXPECT_EQ(n.downtime_s, 300);
  s.stored_utc_s = kNow;
  EXPECT_TRUE(decide(s).has_downtime);
  EXPECT_EQ(decide(s).downtime_s, 0);
}

TEST(RestartNotice, FW_S04_downtime_with_every_reason) {
  const std::vector<Start> starts = [] {
    std::vector<Start> v(4, plain());
    v[0].reset = ResetKind::kCrash;
    v[1].reset = ResetKind::kBrownout;
    v[2].i2c_note = true;
    return v;
  }();
  for (Start s : starts) {
    s.time_valid = true;
    s.now_utc_s = kNow;
    s.stored = true;
    s.stored_utc_s = kNow - 42;
    const Notice n = decide(s);
    EXPECT_TRUE(n.has_downtime);
    EXPECT_EQ(n.downtime_s, 42);
  }
}

TEST(RestartNotice, FW_S04_no_downtime_without_a_valid_time) {
  // The oscillator-stop flag set, or the DS3231 does not answer (FW-S28).
  Start s = plain();
  s.time_valid = false;
  s.now_utc_s = kNow;
  s.stored = true;
  s.stored_utc_s = kNow - 300;
  const Notice n = decide(s);
  EXPECT_TRUE(n.give);
  EXPECT_FALSE(n.has_downtime);
}

TEST(RestartNotice, FW_S04_no_downtime_without_a_stored_time) {
  Start s = plain();
  s.time_valid = true;
  s.now_utc_s = kNow;
  s.stored = false;
  s.stored_utc_s = kNow - 300;
  EXPECT_FALSE(decide(s).has_downtime);
}

TEST(RestartNotice, FW_S04_no_downtime_from_a_stored_time_after_now) {
  // E9: a clock set back gives no negative downtime.
  Start s = plain();
  s.time_valid = true;
  s.now_utc_s = kNow;
  s.stored = true;
  s.stored_utc_s = kNow + 1;
  EXPECT_FALSE(decide(s).has_downtime);
}

TEST(RestartNotice, E255_start_without_a_valid_time_deletes_the_stored_one) {
  // With and without a notice: also after a planned restart.
  for (bool planned : {false, true}) {
    SCOPED_TRACE(planned);
    Start s = plain();
    s.planned = planned;
    s.time_valid = false;
    s.stored = true;
    s.stored_utc_s = kNow - 300;
    EXPECT_TRUE(decide(s).delete_stored);
    s.time_valid = true;
    s.now_utc_s = kNow;
    EXPECT_FALSE(decide(s).delete_stored);
  }
}

TEST(RestartNotice, FW_S04_no_downtime_after_a_run_without_a_valid_time) {
  // Run A stores its time, run B starts without a valid time (the DS3231
  // does not answer) and runs for 3 days, then 5 min without power: run C
  // must not count the 3 days.
  bool stored = true;
  std::int64_t stored_utc = kNow - 3 * 24 * 3600 - 300;
  Start b = plain();
  b.time_valid = false;
  b.stored = stored;
  b.stored_utc_s = stored_utc;
  if (decide(b).delete_stored) stored = false;
  Start c = plain();
  c.time_valid = true;
  c.now_utc_s = kNow;
  c.stored = stored;
  c.stored_utc_s = stored_utc;
  const Notice n = decide(c);
  EXPECT_TRUE(n.give);
  EXPECT_FALSE(n.has_downtime);
}
