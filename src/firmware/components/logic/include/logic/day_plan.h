// The day plan: day start by a signal or the fallback time (FW-O01), the
// light period and the CO2 time (FW-O02), the plan after a restart (FW-S03)
// and without a valid time (FW-O07, FW-S28).
//
// The hardware side calls update() about once per second with the time now
// and gives a signal "Day starts" to signal(). update() says whether the
// light should be on and whether the CO2 valve should be open, and until
// which instant of the time since the start the valve may stay open: the
// control loop opens it only until then, so that a plan that is no longer
// asked never keeps it open past the end of the CO2 time.
//
// A day belongs to the quiet hours before it: a day start counts only if
// none has come since the quiet hours began (FW-O01, E203 (2)), and the
// light and the CO2 of a day end at the latest with the start of the next
// quiet hours (E260 (1)). The CO2 valve is open only while the light should
// be on (E260 (2)). The time of the day start is kept in a Store (the NVS
// on the hardware side).
//
// Not here yet: the reset of the day start (FW-O03), "Day ends" (FW-O04),
// the rest of the quiet hours (FW-O06), maintenance (FW-S53) and the settings
// from the web app (FW-L04, FW-S59). The plan keeps their place: Settings
// holds the values, and the day of the quiet hours is the unit they work on.
//
// Part of the logic: no ESP-IDF header, builds on the computer (E225).
#pragma once

#include <cstdint>
#include <optional>

#include "logic/local_time.h"

namespace logic::day_plan {

using logic::local_time::UtcSeconds;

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
  // FW-O02, E39: the CO2 valve closes 1 h before the light goes off.
  std::int64_t co2_before_light_off_seconds = 3600;
};

// FW-O13: next_clock_time() does not check its hour and minute, the plan
// does: hour 0-23, minute 0-59, a light period above 0 and a CO2 time that is
// not negative.
constexpr bool valid(const Settings& s) {
  return s.fallback_hour >= 0 && s.fallback_hour <= 23 && s.fallback_minute >= 0 &&
         s.fallback_minute <= 59 && s.quiet_hour >= 0 && s.quiet_hour <= 23 &&
         s.quiet_minute >= 0 && s.quiet_minute <= 59 && s.light_seconds > 0 &&
         s.co2_before_light_off_seconds >= 0 &&
         s.co2_before_light_off_seconds <= s.light_seconds;
}
static_assert(valid(Settings{}), "the starting values must be valid");

// FW-O01: where the time of the day start is kept across a restart.
class Store {
 public:
  // False if none is stored or it cannot be read.
  virtual bool load(UtcSeconds& day_start) = 0;
  // False if it could not be stored: the day runs on all the same.
  virtual bool save(UtcSeconds day_start) = 0;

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
  // The day start was stored in this call; save_ok whether it worked.
  bool saved = false;
  bool save_ok = false;
  // A signal came in this call and changed nothing (FW-O01).
  bool signal_ignored = false;
  // The state of the light or the CO2 changed in this call.
  bool light_changed = false;
  bool co2_changed = false;
};

struct State {
  // FW-O02: "Light should be on" (AH-E02).
  bool light_on = false;
  // FW-O02: the CO2 valve should be open.
  bool co2_open = false;
  // Only with co2_open: the end of the CO2 time as a time since the start, in
  // microseconds. The control loop keeps the valve open only before it.
  std::uint64_t co2_until_uptime_us = 0;
  Events events;
};

class DayPlan {
 public:
  // An invalid `settings` is not taken: the plan keeps the starting values
  // (E9, nothing is guessed) and settings_rejected() says so.
  DayPlan(const local_time::TimeZone& tz, Store& store, const Settings& settings = Settings{});

  // Once at the start: reads the stored day start (FW-O01, FW-S03).
  void start();

  // FW-O01: the signal "Day starts" (until M7 and M8 a console command).
  State signal(const Now& now);

  // About once per second.
  State update(const Now& now);

  bool settings_rejected() const { return settings_rejected_; }

 private:
  // With a valid time: ends a day start made without one, and starts the
  // day at the fallback time once it has passed.
  void resolve(const Now& now, Events& ev);
  // Light and CO2 from the day start that counts now.
  State outputs(const Now& now, Events& ev);
  // With a valid time: the start of the quiet hours at or before `utc`, and
  // the next one after it (FW-O06, FW-O13).
  UtcSeconds quiet_start_at_or_before(UtcSeconds utc) const;
  UtcSeconds quiet_start_after(UtcSeconds utc) const;
  // With a valid time: the day start that counts now, if any.
  std::optional<UtcSeconds> counting_start(UtcSeconds now) const;
  void store(UtcSeconds start, Events& ev);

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
  bool light_before_ = false;
  bool co2_before_ = false;
};

}  // namespace logic::day_plan
