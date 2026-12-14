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

std::array<std::uint8_t, kDayEndBytes> encode_end(const DayEnd& end) {
  std::array<std::uint8_t, kDayEndBytes> out{};
  const auto at = static_cast<std::uint64_t>(end.at);
  for (std::size_t i = 0; i < 8; ++i) out[i] = static_cast<std::uint8_t>(at >> (8 * i));
  out[8] = static_cast<std::uint8_t>(end.kind);
  return out;
}

bool decode_end(const std::uint8_t* data, std::size_t length, DayEnd& end) {
  // E9: only the right length and a known kind count as stored.
  if (data == nullptr || length != kDayEndBytes) return false;
  if (data[8] != static_cast<std::uint8_t>(End::kReset) &&
      data[8] != static_cast<std::uint8_t>(End::kDayEnds)) {
    return false;
  }
  std::uint64_t at = 0;
  for (std::size_t i = 0; i < 8; ++i) at |= static_cast<std::uint64_t>(data[i]) << (8 * i);
  end.at = static_cast<UtcSeconds>(at);
  end.kind = static_cast<End>(data[8]);
  return true;
}

DayPlan::DayPlan(const local_time::TimeZone& tz, Store& store, const Settings& settings)
    : tz_(tz), store_(store) {
  // FW-O13: next_clock_time() needs hour 0-23 and minute 0-59, FW-S59 sets
  // the bounds of the durations. A setting outside them is not taken (E9).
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
  // E261: the stored reset or "Day ends". Whether it still holds is decided
  // with a valid time only, like the day start.
  DayEnd end;
  if (store_.load_end(end)) {
    end_ = end;
    end_from_store_ = true;
  }
}

Bound DayPlan::set_durations(const Durations& d) {
  // FW-S59: the light period 4 to 12 h.
  const std::int64_t light = d.light_seconds.value_or(settings_.light_seconds);
  if (d.light_seconds) {
    if (light < kLightMinSeconds) return Bound::kLightMin;
    if (light > kLightMaxSeconds) return Bound::kLightMax;
  }
  // FW-S59, E260 (4): the CO2 duration 0 h up to the light period, with a
  // light period that comes with it checked as a pair. A light period alone
  // is not checked against the CO2 duration: the CO2 then ends with the
  // light (E260 (2), outputs()).
  if (d.co2_seconds) {
    if (*d.co2_seconds < 0) return Bound::kCo2Min;
    if (*d.co2_seconds > light) return Bound::kCo2MaxLight;
  }
  // FW-S02: only now, all values together; a rejected one leaves both.
  settings_.light_seconds = light;
  if (d.co2_seconds) settings_.co2_seconds = *d.co2_seconds;
  return Bound::kNone;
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

bool DayPlan::end_holds(UtcSeconds now) const {
  if (!end_) return false;
  const UtcSeconds at = end_->at;
  // E9: a reset or "Day ends" later than now (the clock was put back) is
  // not taken.
  if (at > now) return false;
  // E261: it holds only until the next start of the quiet hours by the
  // clock ...
  if (at < quiet_start_at_or_before(now)) return false;
  // ... and until the next day start. In this run a day start drops it
  // (start_day()); this covers one stored after it whose removal failed.
  if (start_utc_ && *start_utc_ > at && *start_utc_ <= now) return false;
  return true;
}

void DayPlan::note_write(bool ok, Events& ev) {
  ev.save_ok = ev.saved ? (ev.save_ok && ok) : ok;
  ev.saved = true;
}

void DayPlan::store(UtcSeconds start, Events& ev) {
  // FW-O01: the time of the day start in the NVS. If it cannot be stored the
  // day runs on all the same, only a restart loses it.
  note_write(store_.save(start), ev);
}

void DayPlan::start_day(UtcSeconds at, Start by, Events& ev) {
  start_utc_ = at;
  start_from_store_ = false;
  ev.started = by;
  ev.start_utc = at;
  store(at, ev);
  // FW-O03, FW-O04, E261: a day start ends the quiet hours of a reset or
  // "Day ends"; the stored one is removed with it.
  own_end_ = End::kNone;
  if (end_) {
    end_.reset();
    note_write(store_.clear_end(), ev);
  }
}

void DayPlan::resolve(const Now& now, Events& ev) {
  if (!now.utc) return;
  const UtcSeconds t = *now.utc;
  // FW-O07, E260 (3): as soon as the time is valid the plan of the clock
  // applies from that moment, as after a restart: a day start by a signal
  // without a valid time no longer counts, nor does a reset or "Day ends"
  // without one (E261, not stored). The stored day start, the stored reset
  // or "Day ends" and the fallback time below decide (a second CO2 time the
  // same day is accepted).
  if (start_uptime_us_ || own_end_ != End::kNone) {
    start_uptime_us_.reset();
    own_end_ = End::kNone;
    ev.own_clock_ended = true;
  }
  const bool ended = end_holds(t);
  if (ended) {
    // E261: after a restart the day stays undone or ended (reported once).
    if (end_from_store_ && !end_reported_) {
      end_reported_ = true;
      ev.ended = end_->kind;
      ev.end_stored = true;
      ev.end_utc = end_->at;
    }
  } else {
    const std::optional<UtcSeconds> counting = counting_start(t);
    if (counting) {
      if (start_from_store_ && !stored_reported_) {
        stored_reported_ = true;
        ev.started = Start::kStored;
        ev.start_utc = counting;
      }
      return;
    }
  }
  // FW-O01, FW-S28: without a day start since the quiet hours began, the
  // fallback time starts the day, only with a valid time. A fallback time
  // that has passed (e.g. after a restart or an outage over it) started the
  // day at that time: the plan goes on from there and nothing is made up
  // (FW-S03, E259). FW-O03, E261: after a reset or "Day ends" only a
  // fallback time after it starts the day, also after a restart; one before
  // it does not start the day again.
  const UtcSeconds fallback =
      next_clock_time(tz_, settings_.fallback_hour, settings_.fallback_minute,
                      WhenMissing::kAtEnd, quiet_start_at_or_before(t));
  if (fallback <= t && !(ended && fallback <= end_->at)) {
    start_day(fallback, Start::kFallback, ev);
  }
}

State DayPlan::outputs(const Now& now, Events& ev) {
  State st;
  const std::int64_t co2_seconds = settings_.co2_seconds;
  if (now.utc) {
    const UtcSeconds t = *now.utc;
    const std::optional<UtcSeconds> start = counting_start(t);
    // FW-O03, FW-O04, FW-O06: a reset or "Day ends" switches light and CO2
    // off and the quiet hours run until the next day start (E261).
    const bool ended = end_holds(t);
    st.quiet = !start || ended;
    if (start && !ended) {
      // FW-O02: light for light_seconds, CO2 for co2_seconds (E260 (4)).
      // E260 (1): both end at the latest when the next quiet hours begin.
      // Durations in real time (FW-O13).
      const UtcSeconds quiet = quiet_start_after(*start);
      const UtcSeconds light_end = std::min(*start + settings_.light_seconds, quiet);
      // E260 (2), FW-S59: the CO2 time ends with the light at the latest,
      // also with a light period set shorter than the CO2 duration.
      const UtcSeconds co2_end = std::min(*start + co2_seconds, light_end);
      st.light_on = t < light_end;
      st.co2_open = t < co2_end;
      if (st.co2_open) {
        st.co2_until_uptime_us =
            now.uptime_us + static_cast<std::uint64_t>(co2_end - t) * kUsPerSecond;
      }
    }
  } else if (own_end_ != End::kNone) {
    // FW-O07: without a valid time quiet hours only after a reset or "Day
    // ends", by the own clock: light and CO2 off.
    st.quiet = true;
  } else if (start_uptime_us_ && now.uptime_us >= *start_uptime_us_) {
    // FW-O07: without a valid time, light and CO2 from a day start by a
    // signal, by the own clock. No quiet hours by this clock.
    const std::uint64_t light_end =
        *start_uptime_us_ + static_cast<std::uint64_t>(settings_.light_seconds) * kUsPerSecond;
    const std::uint64_t co2_end = std::min(
        light_end, *start_uptime_us_ + static_cast<std::uint64_t>(co2_seconds) * kUsPerSecond);
    st.light_on = now.uptime_us < light_end;
    st.co2_open = now.uptime_us < co2_end;
    if (st.co2_open) st.co2_until_uptime_us = co2_end;
  }
  // E260 (2): CO2 only while the light should be on. The CO2 time ends with
  // the light by the lines above; this holds it in every case.
  if (!st.light_on) {
    st.co2_open = false;
    st.co2_until_uptime_us = 0;
  }
  ev.light_changed = st.light_on != light_before_;
  ev.co2_changed = st.co2_open != co2_before_;
  ev.quiet_changed = st.quiet != quiet_before_;
  light_before_ = st.light_on;
  co2_before_ = st.co2_open;
  quiet_before_ = st.quiet;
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
    // the quiet hours began, changes nothing. After a reset or "Day ends"
    // the quiet hours run again, so the signal starts the day (FW-O03,
    // FW-O04, FW-O06).
    if (counting_start(*now.utc) && !end_holds(*now.utc)) {
      ev.signal_ignored = true;
    } else {
      start_day(*now.utc, Start::kSignal, ev);
    }
  } else if (own_end_ != End::kNone) {
    // FW-O07: after a reset or "Day ends" by the own clock the quiet hours
    // run, the signal starts the day by the own clock.
    own_end_ = End::kNone;
    start_uptime_us_ = now.uptime_us;
    ev.started = Start::kSignal;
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

State DayPlan::reset(const Now& now) {
  Events ev;
  resolve(now, ev);
  if (now.utc) {
    // FW-O03: undoes the day start, light and CO2 go off and the quiet hours
    // run again. E261: stored with its time, so that it survives a restart.
    // A reset during a reset changes nothing; after "Day ends" it takes its
    // place, so that switching "Day ends" off cannot bring the day back.
    if (end_holds(*now.utc) && end_->kind == End::kReset) {
      ev.reset_ignored = true;
    } else {
      end_ = DayEnd{End::kReset, *now.utc};
      end_from_store_ = false;
      ev.ended = End::kReset;
      ev.end_utc = *now.utc;
      note_write(store_.save_end(*end_), ev);
    }
  } else if (own_end_ == End::kReset) {
    ev.reset_ignored = true;
  } else {
    // FW-O07, E261: without a valid time by the own clock only, not stored.
    own_end_ = End::kReset;
    ev.ended = End::kReset;
  }
  return outputs(now, ev);
}

State DayPlan::day_ends(const Now& now) {
  Events ev;
  resolve(now, ev);
  if (now.utc) {
    // FW-O04: light and CO2 off at once, the quiet hours until the next day
    // start. E261: stored with its time. During a reset or "Day ends" the
    // quiet hours already run: it changes nothing.
    if (end_holds(*now.utc)) {
      ev.day_ends_ignored = true;
    } else {
      end_ = DayEnd{End::kDayEnds, *now.utc};
      end_from_store_ = false;
      ev.ended = End::kDayEnds;
      ev.end_utc = *now.utc;
      note_write(store_.save_end(*end_), ev);
    }
  } else if (own_end_ != End::kNone) {
    ev.day_ends_ignored = true;
  } else {
    // FW-O07, E261: without a valid time by the own clock only, not stored.
    own_end_ = End::kDayEnds;
    ev.ended = End::kDayEnds;
  }
  return outputs(now, ev);
}

State DayPlan::resume(const Now& now) {
  Events ev;
  resolve(now, ev);
  // FW-O04: switching "Day ends" off returns to the plan of the day as it
  // stands; outputs() takes it from the day start, nothing is made up. A
  // reset cannot be switched off (FW-O03).
  if (now.utc) {
    if (end_holds(*now.utc) && end_->kind == End::kDayEnds) {
      end_.reset();
      ev.resumed = true;
      note_write(store_.clear_end(), ev);
    } else {
      ev.resume_ignored = true;
    }
  } else if (own_end_ == End::kDayEnds) {
    own_end_ = End::kNone;
    ev.resumed = true;
  } else {
    ev.resume_ignored = true;
  }
  return outputs(now, ev);
}

}  // namespace logic::day_plan
