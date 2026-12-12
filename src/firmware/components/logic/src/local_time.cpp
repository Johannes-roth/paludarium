// Local time and clock times of the plan (FW-O13), see local_time.h.
#include "logic/local_time.h"

#include <cctype>

namespace logic::local_time {

namespace {

constexpr std::int64_t kDay = 86400;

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

int days_in_month(int y, int m) {
  constexpr int kDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  const bool leap = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
  return m == 2 && leap ? 29 : kDays[m - 1];
}

// The day (days since 1970) on which a rule falls in year y.
std::int64_t rule_day(const ChangeRule& r, int y) {
  const std::int64_t first = days_from_civil(y, r.month, 1);
  const int shift = (r.weekday - weekday_of(first) + 7) % 7;
  std::int64_t day = first + shift + 7 * (r.week - 1);
  const std::int64_t last = days_from_civil(y, r.month, days_in_month(y, r.month));
  while (day > last) day -= 7;  // week 5 = the last one in the month
  return day;
}

// The UTC instants of the change of the clock in year y.
UtcSeconds summer_start_utc(const TimeZone& tz, int y) {
  return rule_day(tz.summer_start, y) * kDay + tz.summer_start.at_seconds - tz.standard_offset;
}
UtcSeconds summer_end_utc(const TimeZone& tz, int y) {
  return rule_day(tz.summer_end, y) * kDay + tz.summer_end.at_seconds - tz.summer_offset;
}

// --- Parser of the POSIX form

bool parse_name(const char*& p) {
  if (*p == '<') {
    const char* q = p + 1;
    while (*q != '\0' && *q != '>') ++q;
    if (*q != '>' || q - p - 1 < 3) return false;
    p = q + 1;
    return true;
  }
  const char* start = p;
  while (std::isalpha(static_cast<unsigned char>(*p))) ++p;
  return p - start >= 3;
}

bool parse_number(const char*& p, int max, int& out) {
  if (!std::isdigit(static_cast<unsigned char>(*p))) return false;
  int value = 0;
  while (std::isdigit(static_cast<unsigned char>(*p))) {
    value = value * 10 + (*p - '0');
    if (value > max) return false;
    ++p;
  }
  out = value;
  return true;
}

// [+-]hh[:mm[:ss]] in seconds.
bool parse_time(const char*& p, int max_hours, int& seconds) {
  int sign = 1;
  if (*p == '+' || *p == '-') sign = *p++ == '-' ? -1 : 1;
  int h = 0;
  int m = 0;
  int s = 0;
  if (!parse_number(p, max_hours, h)) return false;
  if (*p == ':') {
    ++p;
    if (!parse_number(p, 59, m)) return false;
    if (*p == ':') {
      ++p;
      if (!parse_number(p, 59, s)) return false;
    }
  }
  seconds = sign * (h * 3600 + m * 60 + s);
  return true;
}

bool parse_rule(const char*& p, ChangeRule& r) {
  if (*p++ != 'M') return false;
  if (!parse_number(p, 12, r.month) || r.month < 1 || *p++ != '.') return false;
  if (!parse_number(p, 5, r.week) || r.week < 1 || *p++ != '.') return false;
  if (!parse_number(p, 6, r.weekday)) return false;
  r.at_seconds = 2 * 3600;
  if (*p == '/') {
    ++p;
    if (!parse_time(p, 167, r.at_seconds)) return false;
  }
  return true;
}

}  // namespace

bool parse(const char* posix, TimeZone& out) {
  if (posix == nullptr) return false;
  const char* p = posix;
  TimeZone tz;
  int offset = 0;
  if (!parse_name(p) || !parse_time(p, 24, offset)) return false;
  tz.standard_offset = -offset;
  if (*p != '\0') {
    if (!parse_name(p)) return false;
    tz.has_summer_time = true;
    tz.summer_offset = tz.standard_offset + 3600;
    if (*p != ',') {
      if (!parse_time(p, 24, offset)) return false;
      tz.summer_offset = -offset;
    }
    if (*p++ != ',' || !parse_rule(p, tz.summer_start)) return false;
    if (*p++ != ',' || !parse_rule(p, tz.summer_end)) return false;
    if (*p != '\0') return false;
    // FW-O13: the rules here put the clock forward at summer_start. A zone
    // whose "summer time" puts it back (Europe/Dublin as tzdata writes it:
    // "IST-1GMT0,M10.5.0,M3.5.0/1") would be read and then computed wrong:
    // it is not read at all (E9).
    if (tz.summer_offset <= tz.standard_offset) return false;
  }
  out = tz;
  return true;
}

int offset_at(const TimeZone& tz, UtcSeconds utc) {
  if (!tz.has_summer_time) return tz.standard_offset;
  int y = 0;
  int m = 0;
  int d = 0;
  civil_from_days(floor_div(utc + tz.standard_offset, kDay), y, m, d);
  const UtcSeconds start = summer_start_utc(tz, y);
  const UtcSeconds end = summer_end_utc(tz, y);
  const bool summer = start < end ? (utc >= start && utc < end) : (utc >= start || utc < end);
  return summer ? tz.summer_offset : tz.standard_offset;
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

LocalTime to_local(const TimeZone& tz, UtcSeconds utc) {
  return utc_fields(utc + offset_at(tz, utc));
}

UtcSeconds from_utc_fields(int year, int month, int day, int hour, int minute, int second) {
  return days_from_civil(year, month, day) * kDay + hour * 3600 + minute * 60 + second;
}

UtcSeconds next_clock_time(const TimeZone& tz, int hour, int minute, WhenMissing when_missing,
                           UtcSeconds after) {
  const std::int64_t first_day = floor_div(after + offset_at(tz, after), kDay) - 1;
  for (std::int64_t day = first_day; day < first_day + 4; ++day) {
    const std::int64_t local = day * kDay + hour * 3600 + minute * 60;
    // The instants at which the clock shows this time: one, two (put back)
    // or none (put forward).
    UtcSeconds first = 0;
    bool found = false;
    const int offsets[2] = {tz.standard_offset, tz.summer_offset};
    const int count = tz.has_summer_time ? 2 : 1;
    for (int i = 0; i < count; ++i) {
      const int offset = offsets[i];
      const UtcSeconds u = local - offset;
      if (offset_at(tz, u) == offset && (!found || u < first)) {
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
    int y = 0;
    int m = 0;
    int d = 0;
    civil_from_days(day, y, m, d);
    const UtcSeconds end_of_gap = summer_start_utc(tz, y);
    if (end_of_gap > after) return end_of_gap;
  }
  // Not reached for a valid time zone: every day has the clock time or a gap.
  return after + kDay;
}

}  // namespace logic::local_time
