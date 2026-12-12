// Unit tests of the local time with summer time and the clock times of the
// plan in the nights of the change of the clock (FW-O13), with a simulated
// clock: every instant is given as UTC seconds.
#include <gtest/gtest.h>

#include "logic/local_time.h"

using namespace logic::local_time;

namespace {

constexpr UtcSeconds kMinute = 60;

TimeZone berlin() {
  TimeZone tz;
  EXPECT_TRUE(parse(kEuropeBerlin, tz));
  return tz;
}

UtcSeconds utc(int year, int month, int day, int hour, int minute) {
  return from_utc_fields(year, month, day, hour, minute, 0);
}

void expect_local(const TimeZone& tz, UtcSeconds at, int day, int hour, int minute) {
  const LocalTime t = to_local(tz, at);
  EXPECT_EQ(t.day, day);
  EXPECT_EQ(t.hour, hour);
  EXPECT_EQ(t.minute, minute);
}

}  // namespace

// --- The time zone

TEST(LocalTime, FW_O13_europe_berlin_is_read) {
  const TimeZone tz = berlin();
  EXPECT_EQ(tz.standard_offset, 1 * 3600);
  EXPECT_TRUE(tz.has_summer_time);
  EXPECT_EQ(tz.summer_offset, 2 * 3600);
  EXPECT_EQ(tz.summer_start.month, 3);
  EXPECT_EQ(tz.summer_start.week, 5);
  EXPECT_EQ(tz.summer_start.weekday, 0);
  EXPECT_EQ(tz.summer_start.at_seconds, 2 * 3600);
  EXPECT_EQ(tz.summer_end.month, 10);
  EXPECT_EQ(tz.summer_end.at_seconds, 3 * 3600);
}

TEST(LocalTime, FW_O13_a_time_zone_that_cannot_be_read_is_never_guessed) {
  TimeZone tz;
  tz.standard_offset = 4711;
  for (const char* bad : {"", "CET", "C-1", "CET-1CEST", "CET-1CEST,M3.5.0", "CET-1CEST,M13.5.0,M10.5.0",
                          "CET-1CEST,M3.6.0,M10.5.0", "CET-1CEST,M3.5.7,M10.5.0",
                          "CET-1CEST,M3.5.0,M10.5.0/3x", "Europe/Berlin", "CET-25"}) {
    EXPECT_FALSE(parse(bad, tz)) << bad;
  }
  EXPECT_FALSE(parse(nullptr, tz));
  // A "summer time" that puts the clock back (Europe/Dublin in tzdata) and
  // one without a change are refused: the rules here would compute them
  // wrong.
  EXPECT_FALSE(parse("IST-1GMT0,M10.5.0,M3.5.0/1", tz));
  EXPECT_FALSE(parse("CET-1CEST-1,M3.5.0,M10.5.0/3", tz));
  // Nothing written on a failure.
  EXPECT_EQ(tz.standard_offset, 4711);
}

TEST(LocalTime, FW_O13_other_forms_of_posix) {
  TimeZone tz;
  ASSERT_TRUE(parse("UTC0", tz));
  EXPECT_FALSE(tz.has_summer_time);
  EXPECT_EQ(offset_at(tz, utc(2027, 7, 1, 12, 0)), 0);
  // Quoted names, minutes, an explicit summer offset (New York).
  ASSERT_TRUE(parse("<-03>3", tz));
  EXPECT_EQ(tz.standard_offset, -3 * 3600);
  ASSERT_TRUE(parse("EST5EDT4,M3.2.0/2:00,M11.1.0/2:00", tz));
  EXPECT_EQ(tz.summer_offset, -4 * 3600);
  // 14.03.2027 is the second Sunday of March: 02:00 EST = 07:00 UTC.
  EXPECT_EQ(offset_at(tz, utc(2027, 3, 14, 7, 0) - 1), -5 * 3600);
  EXPECT_EQ(offset_at(tz, utc(2027, 3, 14, 7, 0)), -4 * 3600);
}

TEST(LocalTime, FW_O13_summer_time_across_the_turn_of_the_year) {
  // Sydney: summer time from the first Sunday of October (02:00 AEST) to
  // the first Sunday of April (03:00 AEDT), over the turn of the year.
  TimeZone tz;
  ASSERT_TRUE(parse("AEST-10AEDT,M10.1.0,M4.1.0/3", tz));
  EXPECT_EQ(offset_at(tz, utc(2027, 1, 15, 12, 0)), 11 * 3600);
  EXPECT_EQ(offset_at(tz, utc(2027, 7, 1, 12, 0)), 10 * 3600);
  // 04.04.2027 03:00 AEDT = 03.04.2027 16:00 UTC: back to AEST.
  EXPECT_EQ(offset_at(tz, utc(2027, 4, 3, 16, 0) - 1), 11 * 3600);
  EXPECT_EQ(offset_at(tz, utc(2027, 4, 3, 16, 0)), 10 * 3600);
  // 03.10.2027 02:00 AEST = 02.10.2027 16:00 UTC: forward to AEDT.
  EXPECT_EQ(offset_at(tz, utc(2027, 10, 2, 16, 0) - 1), 10 * 3600);
  EXPECT_EQ(offset_at(tz, utc(2027, 10, 2, 16, 0)), 11 * 3600);
  EXPECT_EQ(offset_at(tz, utc(2027, 12, 31, 20, 0)), 11 * 3600);
  // 02:30 does not exist on 03.10.2027: at the end of the gap, 03:00 AEDT.
  EXPECT_EQ(next_clock_time(tz, 2, 30, WhenMissing::kAtEnd, utc(2027, 10, 2, 15, 0)),
            utc(2027, 10, 2, 16, 0));
}

TEST(LocalTime, FW_O13_utc_fields_and_back) {
  const UtcSeconds t = from_utc_fields(2027, 3, 28, 1, 2, 3);
  const LocalTime f = utc_fields(t);
  EXPECT_EQ(f.year, 2027);
  EXPECT_EQ(f.month, 3);
  EXPECT_EQ(f.day, 28);
  EXPECT_EQ(f.hour, 1);
  EXPECT_EQ(f.minute, 2);
  EXPECT_EQ(f.second, 3);
  EXPECT_EQ(from_utc_fields(1970, 1, 1, 0, 0, 0), 0);
  EXPECT_EQ(from_utc_fields(2000, 3, 1, 0, 0, 0), 951868800);
  const LocalTime leap = utc_fields(from_utc_fields(2028, 2, 29, 23, 59, 59));
  EXPECT_EQ(leap.month, 2);
  EXPECT_EQ(leap.day, 29);
}

// --- The change of the clock (DS3231 and log in UTC, the plan local)

TEST(LocalTime, FW_O13_clock_put_forward_on_28_03_2027_at_02_00) {
  const TimeZone tz = berlin();
  // 01:00 UTC is 02:00 CET, the clock jumps to 03:00 CEST.
  EXPECT_EQ(offset_at(tz, utc(2027, 3, 28, 1, 0) - 1), 3600);
  EXPECT_EQ(offset_at(tz, utc(2027, 3, 28, 1, 0)), 7200);
  expect_local(tz, utc(2027, 3, 28, 1, 0) - kMinute, 28, 1, 59);
  expect_local(tz, utc(2027, 3, 28, 1, 0), 28, 3, 0);
}

TEST(LocalTime, FW_O13_clock_put_back_on_31_10_2027_at_03_00) {
  const TimeZone tz = berlin();
  // 01:00 UTC is 03:00 CEST, the clock goes back to 02:00 CET.
  EXPECT_EQ(offset_at(tz, utc(2027, 10, 31, 1, 0) - 1), 7200);
  EXPECT_EQ(offset_at(tz, utc(2027, 10, 31, 1, 0)), 3600);
  expect_local(tz, utc(2027, 10, 31, 0, 0), 31, 2, 0);
  expect_local(tz, utc(2027, 10, 31, 1, 0), 31, 2, 0);
}

// --- The criterion of FW-O13

TEST(LocalTime, FW_O13_no_fog_at_02_00_on_28_03_2027_next_one_at_04_00) {
  const TimeZone tz = berlin();
  // A plan with fog at 02:00 and 04:00, asked at 01:30 CET.
  const UtcSeconds now = utc(2027, 3, 28, 0, 30);
  const UtcSeconds at_2 = next_clock_time(tz, 2, 0, WhenMissing::kSkip, now);
  const UtcSeconds at_4 = next_clock_time(tz, 4, 0, WhenMissing::kSkip, now);
  // 02:00 does not exist that night: the session is skipped, the next one
  // at 02:00 is on the following day (02:00 CEST = 00:00 UTC).
  EXPECT_EQ(at_2, utc(2027, 3, 29, 0, 0));
  // 04:00 CEST = 02:00 UTC comes first.
  EXPECT_EQ(at_4, utc(2027, 3, 28, 2, 0));
  EXPECT_LT(at_4, at_2);
  expect_local(tz, at_4, 28, 4, 0);
}

TEST(LocalTime, FW_O13_fog_in_the_hour_that_does_not_exist_is_skipped_all_of_it) {
  const TimeZone tz = berlin();
  const UtcSeconds now = utc(2027, 3, 28, 0, 30);
  for (int minute : {0, 1, 30, 59}) {
    EXPECT_EQ(next_clock_time(tz, 2, minute, WhenMissing::kSkip, now),
              utc(2027, 3, 29, 0, minute))
        << minute;
  }
  // 03:00 exists (it is the first minute of summer time).
  EXPECT_EQ(next_clock_time(tz, 3, 0, WhenMissing::kSkip, now), utc(2027, 3, 28, 1, 0));
}

TEST(LocalTime, FW_O13_quiet_hours_at_02_30_start_at_03_00_on_28_03_2027) {
  const TimeZone tz = berlin();
  const UtcSeconds start = next_clock_time(tz, 2, 30, WhenMissing::kAtEnd, utc(2027, 3, 28, 0, 30));
  // The end of the hour that does not exist: 03:00 CEST = 01:00 UTC.
  EXPECT_EQ(start, utc(2027, 3, 28, 1, 0));
  expect_local(tz, start, 28, 3, 0);
  // And once only: the next one is 02:30 CEST on the following day.
  EXPECT_EQ(next_clock_time(tz, 2, 30, WhenMissing::kAtEnd, start), utc(2027, 3, 29, 0, 30));
}

TEST(LocalTime, FW_O13_one_session_at_02_00_on_31_10_2027) {
  const TimeZone tz = berlin();
  // Asked at 01:00 CEST: 02:00 comes at 00:00 UTC (CEST) ...
  const UtcSeconds first = next_clock_time(tz, 2, 0, WhenMissing::kSkip, utc(2027, 10, 30, 23, 0));
  EXPECT_EQ(first, utc(2027, 10, 31, 0, 0));
  // ... and not again at 01:00 UTC (CET): the next one is on 01.11.
  const UtcSeconds second = next_clock_time(tz, 2, 0, WhenMissing::kSkip, first);
  EXPECT_EQ(second, utc(2027, 11, 1, 1, 0));
  // Also when asked in the hour that repeats itself.
  EXPECT_EQ(next_clock_time(tz, 2, 0, WhenMissing::kSkip, utc(2027, 10, 31, 0, 30)), second);
  EXPECT_EQ(next_clock_time(tz, 2, 30, WhenMissing::kSkip, utc(2027, 10, 31, 0, 45)),
            utc(2027, 11, 1, 1, 30));
}

TEST(LocalTime, FW_O13_fallback_time_10_00_local_on_both_days) {
  const TimeZone tz = berlin();
  const UtcSeconds spring = next_clock_time(tz, 10, 0, WhenMissing::kAtEnd, utc(2027, 3, 27, 23, 30));
  EXPECT_EQ(spring, utc(2027, 3, 28, 8, 0));
  expect_local(tz, spring, 28, 10, 0);
  const UtcSeconds autumn = next_clock_time(tz, 10, 0, WhenMissing::kAtEnd, utc(2027, 10, 30, 22, 30));
  EXPECT_EQ(autumn, utc(2027, 10, 31, 9, 0));
  expect_local(tz, autumn, 31, 10, 0);
}

TEST(LocalTime, FW_O13_maintenance_from_01_50_on_28_03_2027_ends_at_03_20) {
  const TimeZone tz = berlin();
  // Started at 01:50 CET, 30 min (FW-S53) in real time.
  const UtcSeconds start = utc(2027, 3, 28, 0, 50);
  expect_local(tz, start, 28, 1, 50);
  expect_local(tz, start + 30 * kMinute, 28, 3, 20);
}

TEST(LocalTime, FW_O13_ordinary_days_and_the_turn_of_the_year) {
  const TimeZone tz = berlin();
  // Winter: 10:00 CET = 09:00 UTC; the same minute counts as already past.
  EXPECT_EQ(next_clock_time(tz, 10, 0, WhenMissing::kAtEnd, utc(2027, 1, 15, 9, 0)),
            utc(2027, 1, 16, 9, 0));
  EXPECT_EQ(next_clock_time(tz, 10, 0, WhenMissing::kAtEnd, utc(2027, 1, 15, 9, 0) - 1),
            utc(2027, 1, 15, 9, 0));
  // Summer: 10:00 CEST = 08:00 UTC.
  EXPECT_EQ(next_clock_time(tz, 10, 0, WhenMissing::kAtEnd, utc(2027, 7, 1, 12, 0)),
            utc(2027, 7, 2, 8, 0));
  // 00:30 on 01.01.2028 local is 23:30 UTC on 31.12.2027.
  const UtcSeconds new_year = next_clock_time(tz, 0, 30, WhenMissing::kSkip, utc(2027, 12, 31, 20, 0));
  EXPECT_EQ(new_year, utc(2027, 12, 31, 23, 30));
  const LocalTime t = to_local(tz, new_year);
  EXPECT_EQ(t.year, 2028);
  EXPECT_EQ(t.month, 1);
  EXPECT_EQ(t.day, 1);
  // Midnight across the change of the clock: 00:00 local on 28.03.2027 is
  // 23:00 UTC the day before, on 29.03.2027 22:00 UTC.
  EXPECT_EQ(next_clock_time(tz, 0, 0, WhenMissing::kSkip, utc(2027, 3, 27, 23, 0)),
            utc(2027, 3, 28, 22, 0));
  EXPECT_EQ(next_clock_time(tz, 0, 0, WhenMissing::kSkip, utc(2027, 3, 27, 23, 0) - 1),
            utc(2027, 3, 27, 23, 0));
}
