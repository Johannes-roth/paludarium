// Local time with summer time, and the clock times of the plan (FW-O13).
//
// The DS3231 and the log keep UTC. Every clock time of the plan (fallback
// time, start of the quiet hours, times of the fog) is local time in Germany
// (Europe/Berlin, fixed here, E284) with summer time. This file turns UTC
// into local time and finds the next instant of a clock time, with the rules
// for the night of the change of the clock. The daily rhythm (FW-O*) asks
// here when it comes.
//
// Part of the logic: no ESP-IDF header, builds on the computer (E225).
#pragma once

#include <cstdint>

namespace logic::local_time {

// Seconds since 01.01.1970 00:00 UTC.
using UtcSeconds = std::int64_t;

// The offset to UTC at this instant, in seconds: 1 h, in summer time 2 h.
int offset_at(UtcSeconds utc);

// A local date and time.
struct LocalTime {
  int year = 1970;
  int month = 1;
  int day = 1;
  int hour = 0;
  int minute = 0;
  int second = 0;
};

LocalTime to_local(UtcSeconds utc);
// The UTC instant of a date and time read as UTC (for the DS3231).
UtcSeconds from_utc_fields(int year, int month, int day, int hour, int minute, int second);
// The date and time in UTC of an instant (for the DS3231).
LocalTime utc_fields(UtcSeconds utc);

// FW-O13: what a clock time does in the hour that does not exist when the
// clock is put forward.
enum class WhenMissing : std::uint8_t {
  // A fog session in that hour is skipped.
  kSkip,
  // Every other clock time (fallback time, start of the quiet hours) takes
  // effect at the end of that hour.
  kAtEnd,
};

// FW-O13: the first instant after `after` (strictly later: asked at the
// instant itself, it gives the next day) at which the local clock shows
// hour:minute. A clock time that occurs twice (the clock is put back) counts
// once, at its first occurrence. hour 0-23 and minute 0-59 are not checked
// here: the caller keeps them in range.
UtcSeconds next_clock_time(int hour, int minute, WhenMissing when_missing, UtcSeconds after);

}  // namespace logic::local_time
