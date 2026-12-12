#include "logic/day_plan.h"

#include <algorithm>
#include <cstdint>

namespace logic::day_plan {

namespace {

using logic::local_time::next_clock_time;
using logic::local_time::WhenMissing;

constexpr std::int64_t kDaySeconds = 24 * 3600;
constexpr std::uint64_t kUsPerSecond = 1'000'000;

}  // namespace

DayPlan::DayPlan(const local_time::TimeZone& tz, Store& store, const Settings& settings)
    : tz_(tz), store_(store) {
  // FW-O13: next_clock_time() needs hour 0-23 and minute 0-59. A setting
  // outside them is not taken (E9).
  if (valid(settings)) {
    settings_ = settings;
  } else {
    settings_rejected_ = true;
  }
}

void DayPlan::start() {
  // FW-O01, FW-S03: the stored day start. Whether it still counts is decided
  // with a valid time only (FW-S28): without one it is kept, but it opens
  // nothing.
  UtcSeconds stored = 0;
  if (store_.load(stored)) {
    start_utc_ = stored;
    start_from_store_ = true;
  }
}

UtcSeconds DayPlan::quiet_start_at_or_before(UtcSeconds utc) const {
  // FW-O06, FW-O13: the quiet hours begin once per day at a local clock
  // time; in the hour that does not exist at its end (kAtEnd). The first one
  // after `utc` minus two days lies at least a day before `utc`.
  UtcSeconds q = next_clock_time(tz_, settings_.quiet_hour, settings_.quiet_minute,
                                 WhenMissing::kAtEnd, utc - 2 * kDaySeconds);
  for (int i = 0; i < 4; ++i) {
    const UtcSeconds next = next_clock_time(tz_, settings_.quiet_hour, settings_.quiet_minute,
                                            WhenMissing::kAtEnd, q);
    if (next > utc) break;
    q = next;
  }
  return q;
}

UtcSeconds DayPlan::quiet_start_after(UtcSeconds utc) const {
  return next_clock_time(tz_, settings_.quiet_hour, settings_.quiet_minute, WhenMissing::kAtEnd,
                         utc);
}

std::optional<UtcSeconds> DayPlan::counting_start(UtcSeconds now) const {
  if (!start_utc_) return std::nullopt;
  const UtcSeconds start = *start_utc_;
  // E9: a day start later than now (the clock was put back) is not taken.
  if (start > now) return std::nullopt;
  // FW-O01, E203 (2): a day start counts only since the quiet hours began.
  // One from before belongs to the day before, which ended at the latest
  // with the start of the quiet hours (E260).
  if (start < quiet_start_at_or_before(now)) return std::nullopt;
  return start;
}

void DayPlan::store(UtcSeconds start, Events& ev) {
  // FW-O01: the time of the day start in the NVS. If it cannot be stored the
  // day runs on all the same, only a restart loses it.
  ev.saved = true;
  ev.save_ok = store_.save(start);
}

void DayPlan::resolve(const Now& now, Events& ev) {
  if (!now.utc) return;
  const UtcSeconds t = *now.utc;
  // FW-O07, E260 (3): as soon as the time is valid the plan of the clock
  // applies from that moment, as after a restart: a day start by a signal
  // without a valid time no longer counts. The stored day start and the
  // fallback time below decide (a second CO2 time the same day is accepted).
  if (start_uptime_us_) {
    start_uptime_us_.reset();
    ev.own_clock_ended = true;
  }
  const std::optional<UtcSeconds> counting = counting_start(t);
  if (counting) {
    if (start_from_store_ && !stored_reported_) {
      stored_reported_ = true;
      ev.started = Start::kStored;
      ev.start_utc = counting;
    }
    return;
  }
  // FW-O01, FW-S28: without a day start since the quiet hours began, the
  // fallback time starts the day, only with a valid time. A fallback time
  // that has passed (e.g. after a restart or an outage over it) started the
  // day at that time: the plan goes on from there and nothing is made up
  // (FW-S03, E259).
  const UtcSeconds fallback =
      next_clock_time(tz_, settings_.fallback_hour, settings_.fallback_minute,
                      WhenMissing::kAtEnd, quiet_start_at_or_before(t));
  if (fallback <= t) {
    start_utc_ = fallback;
    start_from_store_ = false;
    ev.started = Start::kFallback;
    ev.start_utc = fallback;
    store(fallback, ev);
  }
}

State DayPlan::outputs(const Now& now, Events& ev) {
  State st;
  const std::int64_t co2_seconds = settings_.light_seconds - settings_.co2_before_light_off_seconds;
  if (now.utc) {
    const UtcSeconds t = *now.utc;
    const std::optional<UtcSeconds> start = counting_start(t);
    if (start) {
      // FW-O02: light for light_seconds, CO2 until co2_before_light_off_seconds
      // before the light goes off. E260 (1): both end at the latest when the
      // next quiet hours begin. Durations in real time (FW-O13).
      const UtcSeconds quiet = quiet_start_after(*start);
      const UtcSeconds light_end = std::min(*start + settings_.light_seconds, quiet);
      const UtcSeconds co2_end = std::min(*start + co2_seconds, quiet);
      st.light_on = t < light_end;
      st.co2_open = t < co2_end;
      if (st.co2_open) {
        st.co2_until_uptime_us =
            now.uptime_us + static_cast<std::uint64_t>(co2_end - t) * kUsPerSecond;
      }
    }
  } else if (start_uptime_us_ && now.uptime_us >= *start_uptime_us_) {
    // FW-O07: without a valid time, light and CO2 from a day start by a
    // signal, by the own clock. No quiet hours by this clock.
    const std::uint64_t light_end =
        *start_uptime_us_ + static_cast<std::uint64_t>(settings_.light_seconds) * kUsPerSecond;
    const std::uint64_t co2_end =
        *start_uptime_us_ + static_cast<std::uint64_t>(co2_seconds) * kUsPerSecond;
    st.light_on = now.uptime_us < light_end;
    st.co2_open = now.uptime_us < co2_end;
    if (st.co2_open) st.co2_until_uptime_us = co2_end;
  }
  // E260 (2): CO2 only while the light should be on. The CO2 time lies within
  // the light period by the settings (valid()); this holds it in every case.
  if (!st.light_on) {
    st.co2_open = false;
    st.co2_until_uptime_us = 0;
  }
  ev.light_changed = st.light_on != light_before_;
  ev.co2_changed = st.co2_open != co2_before_;
  light_before_ = st.light_on;
  co2_before_ = st.co2_open;
  st.events = ev;
  return st;
}

State DayPlan::update(const Now& now) {
  Events ev;
  resolve(now, ev);
  return outputs(now, ev);
}

State DayPlan::signal(const Now& now) {
  Events ev;
  resolve(now, ev);
  if (now.utc) {
    // FW-O01: a further signal while the day runs, or after it ended before
    // the quiet hours began, changes nothing.
    if (counting_start(*now.utc)) {
      ev.signal_ignored = true;
    } else {
      start_utc_ = *now.utc;
      start_from_store_ = false;
      ev.started = Start::kSignal;
      ev.start_utc = start_utc_;
      store(*start_utc_, ev);
    }
  } else if (start_uptime_us_ || (start_utc_ && !start_from_store_)) {
    // FW-O07: without a valid time the quiet hours come only with "Day ends"
    // or a reset of the day start (FW-O03, FW-O04): after a day start in
    // this run a further signal changes nothing.
    ev.signal_ignored = true;
  } else {
    // FW-O07, FW-S28: without a valid time only a signal starts the day, by
    // the own clock. A stored day start cannot be placed: it stays for the
    // time the clock is valid again (E260 (3)).
    start_uptime_us_ = now.uptime_us;
    ev.started = Start::kSignal;
  }
  return outputs(now, ev);
}

}  // namespace logic::day_plan
