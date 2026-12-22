// Local time and clock times of the plan (FW-O13), see local_time.h.
#include "logic/local_time.h"

#include <initializer_list>

namespace logic::local_time {

namespace {

constexpr std::int64_t kDay = 86400;
// FW-O13: Germany, CET (UTC+1) and in summer CEST (UTC+2).
constexpr int kStandardOffset = 3600;
constexpr int kSummerOffset = 2 * 3600;

// Days since 01.01.1970 of a date (proleptic Gregorian).
std::int64_t days_from_civil(int y, int m, int d) {
  y -= m <= 2 ? 1 : 0;
  const std::int64_t era = (y >= 0 ? y : y - 399) / 400;
  const int yoe = static_cast<int>(y - era * 400);
  const int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  const int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + doe - 719468;
}

void civil_from_days(std::int64_t z, int& y, int& m, int& d) {
  z += 719468;
  const std::int64_t era = (z >= 0 ? z : z - 146096) / 146097;
  const int doe = static_cast<int>(z - era * 146097);
  const int yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  const int doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  const int mp = (5 * doy + 2) / 153;
  d = doy - (153 * mp + 2) / 5 + 1;
  m = mp + (mp < 10 ? 3 : -9);
  y = static_cast<int>(yoe + era * 400) + (m <= 2 ? 1 : 0);
}

// Floor division for negative seconds too.
std::int64_t floor_div(std::int64_t a, std::int64_t b) {
  return a / b - ((a % b != 0) && ((a < 0) != (b < 0)) ? 1 : 0);
}

int weekday_of(std::int64_t days) {
  // 01.01.1970 was a Thursday (4).
  return static_cast<int>(((days % 7) + 7 + 4) % 7);
}

// The change of the clock in the EU: on the last Sunday of March (start of
// summer time) and of October (its end), both at 01:00 UTC. Both months have
// 31 days.
UtcSeconds change_utc(int year, int month) {
  const std::int64_t last_day = days_from_civil(year, month, 31);
  return (last_day - weekday_of(last_day)) * kDay + 3600;
}

}  // namespace

int offset_at(UtcSeconds utc) {
  const int year = utc_fields(utc).year;
  const bool summer = utc >= change_utc(year, 3) && utc < change_utc(year, 10);
  return summer ? kSummerOffset : kStandardOffset;
}

LocalTime utc_fields(UtcSeconds utc) {
  LocalTime t;
  const std::int64_t days = floor_div(utc, kDay);
  civil_from_days(days, t.year, t.month, t.day);
  const int s = static_cast<int>(utc - days * kDay);
  t.hour = s / 3600;
  t.minute = s / 60 % 60;
  t.second = s % 60;
  return t;
}

LocalTime to_local(UtcSeconds utc) {
  return utc_fields(utc + offset_at(utc));
}

UtcSeconds from_utc_fields(int year, int month, int day, int hour, int minute, int second) {
  return days_from_civil(year, month, day) * kDay + hour * 3600 + minute * 60 + second;
}

UtcSeconds next_clock_time(int hour, int minute, WhenMissing when_missing, UtcSeconds after) {
  const std::int64_t first_day = floor_div(after + offset_at(after), kDay) - 1;
  for (std::int64_t day = first_day; day < first_day + 4; ++day) {
    const std::int64_t local = day * kDay + hour * 3600 + minute * 60;
    // The instants at which the clock shows this time: one, two (put back)
    // or none (put forward).
    UtcSeconds first = 0;
    bool found = false;
    for (const int offset : {kStandardOffset, kSummerOffset}) {
      const UtcSeconds u = local - offset;
      if (offset_at(u) == offset && (!found || u < first)) {
        first = u;
        found = true;
      }
    }
    if (found) {
      // FW-O13: a clock time that occurs twice counts once, at the first.
      if (first > after) return first;
      continue;
    }
    // The hour that does not exist.
    if (when_missing == WhenMissing::kSkip) continue;
    const UtcSeconds end_of_gap = change_utc(utc_fields(day * kDay).year, 3);
    if (end_of_gap > after) return end_of_gap;
  }
  // Not reached: every day has the clock time or a gap.
  return after + kDay;
}

}  // namespace logic::local_time
