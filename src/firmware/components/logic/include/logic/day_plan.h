// The day plan: day start by a signal or the fallback time (FW-O01), the
// light period and the CO2 time (FW-O02), the reset of the day start
// (FW-O03), "Day ends" (FW-O04), the plan after a restart (FW-S03) and
// without a valid time (FW-O07, FW-S28), and the bounds of its durations
// (FW-S59).
//
// The hardware side calls update() about once per second with the time now
// and gives the signals "Day starts", the reset, "Day ends" and switching
// "Day ends" off to signal(), reset(), day_ends() and resume(). Each says
// whether the light should be on and whether the CO2 valve should be open,
// and until which instant of the time since the start the valve may stay
// open: the control loop opens it only until then, so that a plan that is no
// longer asked never keeps it open past the end of the CO2 time.
//
// A day belongs to the quiet hours before it: a day start counts only if
// none has come since the quiet hours began (FW-O01, E203 (2)), and the
// light and the CO2 of a day end at the latest with the start of the next
// quiet hours (E260 (1)). The CO2 valve is open only while the light should
// be on (E260 (2)). A reset or "Day ends" starts the quiet hours again until
// the next day start (FW-O03, FW-O04, FW-O06). The time of the day start and
// the last reset or "Day ends" are kept in a Store (the NVS on the hardware
// side), the latter only with a valid time (E261).
//
// Not here yet: the rest of the quiet hours (FW-O06: refilling, reminders),
// the daily dose (FW-S52), maintenance (FW-S53) and the settings from the web
// app (FW-L04): set_durations() is the check they will go through (FW-S59).
//
// Part of the logic: no ESP-IDF header, builds on the computer (E225).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

#include "logic/local_time.h"

namespace logic::day_plan {

using logic::local_time::UtcSeconds;

// FW-S59: the bounds of the light period (starting values).
constexpr std::int64_t kLightMinSeconds = 4 * 3600;
constexpr std::int64_t kLightMaxSeconds = 12 * 3600;

// The values of the plan. The starting values are the defaults; they become
// adjustable with the settings from the web app (FW-L04, FW-S59).
struct Settings {
  // FW-O01, E164: the fallback time 10:00 (local time, FW-O13).
  int fallback_hour = 10;
  int fallback_minute = 0;
  // FW-O06, E164: the quiet hours begin at 24:00 (local time, FW-O13).
  int quiet_hour = 0;
  int quiet_minute = 0;
  // FW-O02, E164: the light is on for 8 h from the day start.
  std::int64_t light_seconds = 8 * 3600;
  // FW-O02, E260 (4): the CO2 valve is open for 7 h from the day start, set
  // apart from the light period (with the starting values until 1 h before
  // the light goes off, E39).
  std::int64_t co2_seconds = 7 * 3600;
};

// FW-O13: next_clock_time() does not check its hour and minute, the plan
// does: hour 0-23, minute 0-59. FW-S59: a light period of 4 to 12 h and a
// CO2 duration from 0 up to the light period, checked as a pair.
constexpr bool valid(const Settings& s) {
  return s.fallback_hour >= 0 && s.fallback_hour <= 23 && s.fallback_minute >= 0 &&
         s.fallback_minute <= 59 && s.quiet_hour >= 0 && s.quiet_hour <= 23 &&
         s.quiet_minute >= 0 && s.quiet_minute <= 59 && s.light_seconds >= kLightMinSeconds &&
         s.light_seconds <= kLightMaxSeconds && s.co2_seconds >= 0 &&
         s.co2_seconds <= s.light_seconds;
}
static_assert(valid(Settings{}), "the starting values must be valid");

// FW-S59: new durations from outside; a value that is not there stays.
struct Durations {
  std::optional<std::int64_t> light_seconds;
  std::optional<std::int64_t> co2_seconds;
};

// FW-S59, FW-S02: why set_durations() rejected a value: its bound.
enum class Bound : std::uint8_t {
  kNone,         // taken over
  kLightMin,     // light period below 4 h
  kLightMax,     // light period above 12 h
  kCo2Min,       // CO2 duration below 0 h
  kCo2MaxLight,  // CO2 duration above the light period
};

// FW-O03, FW-O04: what undid or ended the day.
enum class End : std::uint8_t {
  kNone,
  kReset,    // FW-O03: the reset of the day start
  kDayEnds,  // FW-O04: "Day ends"
};

// E261: a reset or "Day ends" with its time (UTC), as stored.
struct DayEnd {
  End kind = End::kNone;
  UtcSeconds at = 0;
};

// E261: how a DayEnd is kept in the store, as 9 bytes: the time (UTC,
// little endian) and the kind. decode_end() takes only a known kind and the
// right length: anything else counts as not stored (E9).
constexpr std::size_t kDayEndBytes = 9;
std::array<std::uint8_t, kDayEndBytes> encode_end(const DayEnd& end);
bool decode_end(const std::uint8_t* data, std::size_t length, DayEnd& end);

// FW-O01, E261: where the time of the day start and the last reset or "Day
// ends" are kept across a restart.
class Store {
 public:
  // False if none is stored or it cannot be read.
  virtual bool load(UtcSeconds& day_start) = 0;
  // False if it could not be stored: the day runs on all the same.
  virtual bool save(UtcSeconds day_start) = 0;
  // E261: the same for the last reset or "Day ends".
  virtual bool load_end(DayEnd& end) = 0;
  virtual bool save_end(const DayEnd& end) = 0;
  // E261: removes it (after a day start or switching "Day ends" off); true
  // also if none was stored.
  virtual bool clear_end() = 0;

 protected:
  ~Store() = default;
};

// The time now.
struct Now {
  // The time in UTC, only while it is valid (FW-S28). Empty otherwise.
  std::optional<UtcSeconds> utc;
  // The time since the start, in microseconds (always there).
  std::uint64_t uptime_us = 0;
};

// How the day of the plan began.
enum class Start : std::uint8_t {
  kNone,
  kSignal,    // FW-O01: the signal "Day starts"
  kFallback,  // FW-O01: the fallback time
  kStored,    // FW-O01, FW-S03: the day start kept in the store
};

// What happened in one call, for the console.
struct Events {
  // A day start counted in this call (FW-O01): by a signal, by the fallback
  // time, or the stored one was taken (once per run, while it counts).
  Start started = Start::kNone;
  // The day start of this call, in UTC, when the time is valid.
  std::optional<UtcSeconds> start_utc;
  // The time became valid in this call: a day start by a signal without a
  // valid time no longer counts, the plan of the clock applies (FW-O07,
  // E260 (3)).
  bool own_clock_ended = false;
  // A reset or "Day ends" counted in this call (FW-O03, FW-O04), or the
  // stored one was taken after a restart (end_stored, once per run, E261).
  End ended = End::kNone;
  bool end_stored = false;
  // Its time in UTC, when the time is valid.
  std::optional<UtcSeconds> end_utc;
  // "Day ends" was switched off in this call (FW-O04).
  bool resumed = false;
  // Something was written to the store in this call (the day start, a reset
  // or "Day ends", or its removal); save_ok whether all of it worked.
  bool saved = false;
  bool save_ok = false;
  // A signal came in this call and changed nothing (FW-O01).
  bool signal_ignored = false;
  // A reset, "Day ends" or switching it off came and changed nothing.
  bool reset_ignored = false;
  bool day_ends_ignored = false;
  bool resume_ignored = false;
  // The state of the light, the CO2 or the quiet hours changed in this call.
  bool light_changed = false;
  bool co2_changed = false;
  bool quiet_changed = false;
};

struct State {
  // FW-O02: "Light should be on" (AH-E02).
  bool light_on = false;
  // FW-O02: the CO2 valve should be open.
  bool co2_open = false;
  // Only with co2_open: the end of the CO2 time as a time since the start, in
  // microseconds. The control loop keeps the valve open only before it.
  std::uint64_t co2_until_uptime_us = 0;
  // FW-O06: the quiet hours of the plan: from their start by the clock, a
  // reset or "Day ends" until the next day start. Without a valid time only
  // after a reset or "Day ends" (FW-O07).
  bool quiet = false;
  Events events;
};

class DayPlan {
 public:
  // An invalid `settings` is not taken: the plan keeps the starting values
  // (E9, nothing is guessed) and settings_rejected() says so.
  DayPlan(const local_time::TimeZone& tz, Store& store, const Settings& settings = Settings{});

  // Once at the start: reads the stored day start (FW-O01, FW-S03) and the
  // stored reset or "Day ends" (E261).
  void start();

  // FW-O01: the signal "Day starts" (until M7 and M8 a console command).
  State signal(const Now& now);
  // FW-O03: the reset of the day start ("Sleep in").
  State reset(const Now& now);
  // FW-O04: "Day ends" ("End day").
  State day_ends(const Now& now);
  // FW-O04: switching "Day ends" off: back to the plan of the day as it
  // stands, nothing missed is made up.
  State resume(const Now& now);

  // About once per second.
  State update(const Now& now);

  // FW-S59, FW-S02: new durations from outside. Taken over only if every
  // value given is within its bounds, otherwise none and the bound is the
  // reason. Light and CO2 that come together are checked as a pair; a light
  // period alone may be shorter than the CO2 duration, the CO2 then ends
  // with the light (FW-O02, E260 (2)). Takes effect at the next call.
  Bound set_durations(const Durations& d);

  bool settings_rejected() const { return settings_rejected_; }
  const Settings& settings() const { return settings_; }

 private:
  // With a valid time: ends a day start, reset or "Day ends" made without
  // one, takes the stored reset or "Day ends", and starts the day at the
  // fallback time once it has passed.
  void resolve(const Now& now, Events& ev);
  // Light, CO2 and quiet hours from the day start that counts now.
  State outputs(const Now& now, Events& ev);
  // With a valid time: the start of the quiet hours at or before `utc`, and
  // the next one after it (FW-O06, FW-O13).
  UtcSeconds quiet_start_at_or_before(UtcSeconds utc) const;
  UtcSeconds quiet_start_after(UtcSeconds utc) const;
  // With a valid time: the day start that counts now, if any.
  std::optional<UtcSeconds> counting_start(UtcSeconds now) const;
  // With a valid time: whether a reset or "Day ends" holds now (E261).
  bool end_holds(UtcSeconds now) const;
  // A day start in this run: keeps it, stores it and drops a reset or "Day
  // ends" before it (FW-O01, E261).
  void start_day(UtcSeconds at, Start by, Events& ev);
  void store(UtcSeconds start, Events& ev);
  void note_write(bool ok, Events& ev);

  local_time::TimeZone tz_;
  Store& store_;
  Settings settings_;
  bool settings_rejected_ = false;
  // The day start in UTC: stored, or by a signal or the fallback time with a
  // valid time. A signal without a valid time leaves it as it is.
  std::optional<UtcSeconds> start_utc_;
  // A day start by a signal without a valid time, as a time since the start
  // (FW-O07). Dropped once the time is valid (E260 (3)).
  std::optional<std::uint64_t> start_uptime_us_;
  // The stored day start was reported once (Events::started = kStored).
  bool stored_reported_ = false;
  // Whether start_utc_ came from the store and was not taken in this run.
  bool start_from_store_ = false;
  // E261: the last reset or "Day ends" with a valid time: stored, or made in
  // this run. Dropped by a day start or by switching "Day ends" off.
  std::optional<DayEnd> end_;
  bool end_from_store_ = false;
  bool end_reported_ = false;
  // FW-O07: a reset or "Day ends" without a valid time, by the own clock:
  // not stored, dropped once the time is valid (E261, E260 (3)) or by a day
  // start.
  End own_end_ = End::kNone;
  bool light_before_ = false;
  bool co2_before_ = false;
  bool quiet_before_ = false;
};

}  // namespace logic::day_plan
