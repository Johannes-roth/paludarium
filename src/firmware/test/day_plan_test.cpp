// Unit tests of the day plan with a simulated clock (FW-O01, FW-O02, FW-O07,
// FW-O13, FW-S03, FW-S28, E259, E260). Every time is written as local time
// of Europe/Berlin and the values are those of the rows, not taken from
// day_plan.h: fallback time 10:00, light 8 h, CO2 until 1 h before the light
// goes off, quiet hours from 24:00.
#include <gtest/gtest.h>

#include <cstdint>
#include <optional>
#include <vector>

#include "logic/day_plan.h"
#include "logic/local_time.h"

using logic::day_plan::DayPlan;
using logic::day_plan::Now;
using logic::day_plan::Settings;
using logic::day_plan::Start;
using logic::day_plan::State;
using logic::day_plan::Store;
using logic::day_plan::UtcSeconds;
using namespace logic::local_time;

namespace {

constexpr UtcSeconds kMinute = 60;
constexpr UtcSeconds kHour = 3600;
constexpr std::uint64_t kUs = 1'000'000;

TimeZone berlin() {
  TimeZone tz;
  EXPECT_TRUE(parse(kEuropeBerlin, tz));
  return tz;
}

// The UTC instant at which the clock in Berlin shows this date and time.
UtcSeconds local(int year, int month, int day, int hour, int minute) {
  const TimeZone tz = berlin();
  const UtcSeconds fields = from_utc_fields(year, month, day, hour, minute, 0);
  UtcSeconds u = fields - tz.standard_offset;
  if (offset_at(tz, u) != tz.standard_offset) u = fields - tz.summer_offset;
  return u;
}

// The NVS, simulated.
class TestStore final : public Store {
 public:
  bool load(UtcSeconds& day_start) override {
    if (!value) return false;
    day_start = *value;
    return true;
  }
  bool save(UtcSeconds day_start) override {
    saves.push_back(day_start);
    if (!works) return false;
    value = day_start;
    return true;
  }
  std::optional<UtcSeconds> value;
  std::vector<UtcSeconds> saves;
  bool works = true;
};

// A run of the firmware: the time since its start counts from `started`.
struct TestRun {
  UtcSeconds started = 0;
  bool time_valid = true;
  Now at(UtcSeconds utc) const {
    Now n;
    if (time_valid) n.utc = utc;
    n.uptime_us = static_cast<std::uint64_t>(utc - started) * kUs;
    return n;
  }
};

}  // namespace

// --- FW-O01: the day start

TEST(DayPlan, FW_O01_signal_at_7_starts_the_day_at_7) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 6, 59))).co2_open);
  const State s = plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  EXPECT_EQ(s.events.started, Start::kSignal);
  ASSERT_TRUE(s.events.start_utc.has_value());
  EXPECT_EQ(*s.events.start_utc, local(2027, 1, 14, 7, 0));
  EXPECT_TRUE(s.light_on);
  // FW-O02: CO2 opens with the day start, without lead time.
  EXPECT_TRUE(s.co2_open);
  // FW-O01: the time of the day start is stored.
  ASSERT_EQ(store.saves.size(), 1u);
  EXPECT_EQ(store.saves[0], local(2027, 1, 14, 7, 0));
}

TEST(DayPlan, FW_O01_without_a_signal_the_day_starts_at_10) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  const State before = plan.update(run.at(local(2027, 1, 14, 9, 59)));
  EXPECT_EQ(before.events.started, Start::kNone);
  EXPECT_FALSE(before.co2_open);
  EXPECT_FALSE(before.light_on);
  const State at = plan.update(run.at(local(2027, 1, 14, 10, 0)));
  EXPECT_EQ(at.events.started, Start::kFallback);
  EXPECT_EQ(*at.events.start_utc, local(2027, 1, 14, 10, 0));
  EXPECT_TRUE(at.co2_open);
  EXPECT_TRUE(at.light_on);
  ASSERT_EQ(store.saves.size(), 1u);
  EXPECT_EQ(store.saves[0], local(2027, 1, 14, 10, 0));
  // FW-O02 with the fallback time: CO2 until 17:00, light until 18:00.
  EXPECT_TRUE(plan.update(run.at(local(2027, 1, 14, 16, 59))).co2_open);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 17, 0))).co2_open);
  EXPECT_TRUE(plan.update(run.at(local(2027, 1, 14, 17, 59))).light_on);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 18, 0))).light_on);
}

TEST(DayPlan, FW_O01_second_signal_at_9_changes_nothing) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  const State s = plan.signal(run.at(local(2027, 1, 14, 9, 0)));
  EXPECT_TRUE(s.events.signal_ignored);
  EXPECT_EQ(s.events.started, Start::kNone);
  EXPECT_EQ(store.saves.size(), 1u);
  // CO2 still ends at 14:00, not at 16:00.
  EXPECT_EQ(s.co2_until_uptime_us,
            static_cast<std::uint64_t>(local(2027, 1, 14, 14, 0) - run.started) * kUs);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 14, 0))).co2_open);
}

TEST(DayPlan, FW_O01_restart_at_12_goes_on_with_the_plan_from_7) {
  TestStore store;
  {
    DayPlan plan(berlin(), store);
    const TestRun run{local(2027, 1, 14, 5, 0)};
    plan.start();
    plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  }
  // The restart: a new plan, the same store, the time valid from the DS3231.
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 12, 0)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 12, 0)));
  EXPECT_EQ(s.events.started, Start::kStored);
  EXPECT_EQ(*s.events.start_utc, local(2027, 1, 14, 7, 0));
  EXPECT_TRUE(s.light_on);
  EXPECT_TRUE(s.co2_open);
  // The fallback time at 10:00 lies behind and does not start a second day.
  EXPECT_EQ(store.saves.size(), 1u);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 14, 0))).co2_open);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 15, 0))).light_on);
}

TEST(DayPlan, FW_O01_signal_after_the_end_of_the_day_and_before_the_quiet_hours_changes_nothing) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  const State s = plan.signal(run.at(local(2027, 1, 14, 20, 0)));
  EXPECT_TRUE(s.events.signal_ignored);
  EXPECT_FALSE(s.co2_open);
  EXPECT_FALSE(s.light_on);
  // FW-O06: after 24:00 the next signal counts.
  const State next = plan.signal(run.at(local(2027, 1, 15, 7, 30)));
  EXPECT_EQ(next.events.started, Start::kSignal);
  EXPECT_TRUE(next.co2_open);
}

TEST(DayPlan, FW_O01_the_next_day_starts_at_10_again_without_a_signal) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 15, 9, 59))).co2_open);
  const State s = plan.update(run.at(local(2027, 1, 15, 10, 0)));
  EXPECT_EQ(s.events.started, Start::kFallback);
  EXPECT_TRUE(s.co2_open);
}

TEST(DayPlan, FW_O01_day_runs_on_when_the_store_fails) {
  TestStore store;
  store.works = false;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  const State s = plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  EXPECT_TRUE(s.events.saved);
  EXPECT_FALSE(s.events.save_ok);
  EXPECT_TRUE(s.co2_open);
  EXPECT_TRUE(plan.update(run.at(local(2027, 1, 14, 13, 59))).co2_open);
}

// --- FW-O02: light and CO2

TEST(DayPlan, FW_O02_day_start_at_7_gives_light_7_to_15_and_co2_7_to_14) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  for (UtcSeconds t = local(2027, 1, 14, 7, 0); t < local(2027, 1, 14, 16, 0); t += kMinute) {
    const State s = plan.update(run.at(t));
    EXPECT_EQ(s.light_on, t < local(2027, 1, 14, 15, 0)) << t;
    EXPECT_EQ(s.co2_open, t < local(2027, 1, 14, 14, 0)) << t;
  }
}

TEST(DayPlan, FW_O02_valve_may_stay_open_only_until_the_end_of_the_co2_time) {
  // The control loop gets the end as a time since the start: a plan that is
  // no longer asked cannot keep the valve open longer.
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  const State s = plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  EXPECT_EQ(s.co2_until_uptime_us, static_cast<std::uint64_t>(9 * kHour) * kUs);
  const State later = plan.update(run.at(local(2027, 1, 14, 13, 0)));
  EXPECT_EQ(later.co2_until_uptime_us, static_cast<std::uint64_t>(9 * kHour) * kUs);
}

TEST(DayPlan, FW_O02_changes_are_reported_once) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  const State on = plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  EXPECT_TRUE(on.events.co2_changed);
  EXPECT_TRUE(on.events.light_changed);
  const State same = plan.update(run.at(local(2027, 1, 14, 7, 1)));
  EXPECT_FALSE(same.events.co2_changed);
  EXPECT_FALSE(same.events.light_changed);
  const State off = plan.update(run.at(local(2027, 1, 14, 14, 0)));
  EXPECT_TRUE(off.events.co2_changed);
  EXPECT_FALSE(off.events.light_changed);
}

// --- FW-S03: nothing made up after a restart

TEST(DayPlan, FW_S03_restart_within_the_co2_time_opens_the_valve_again_until_its_end) {
  TestStore store;
  store.value = local(2027, 1, 14, 7, 0);
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 13, 30)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 13, 30)));
  EXPECT_TRUE(s.co2_open);
  // Until 14:00, not 7 h from the restart.
  EXPECT_EQ(s.co2_until_uptime_us, static_cast<std::uint64_t>(30 * kMinute) * kUs);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 14, 0))).co2_open);
}

TEST(DayPlan, FW_S03_restart_after_the_co2_time_keeps_the_valve_closed) {
  TestStore store;
  store.value = local(2027, 1, 14, 7, 0);
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 14, 30)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 14, 30)));
  EXPECT_FALSE(s.co2_open);
  EXPECT_TRUE(s.light_on);
  EXPECT_TRUE(store.saves.empty());
}

TEST(DayPlan, E259_outage_over_the_fallback_time_follows_the_plan_from_10) {
  // Power outage from 09:00 to 11:00, the last day start the day before.
  TestStore store;
  store.value = local(2027, 1, 13, 7, 0);
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 11, 0)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 11, 0)));
  EXPECT_EQ(s.events.started, Start::kFallback);
  EXPECT_EQ(*s.events.start_utc, local(2027, 1, 14, 10, 0));
  EXPECT_TRUE(s.co2_open);
  // The CO2 time ends at 17:00 as planned, nothing is added.
  EXPECT_EQ(s.co2_until_uptime_us, static_cast<std::uint64_t>(6 * kHour) * kUs);
  ASSERT_EQ(store.saves.size(), 1u);
  EXPECT_EQ(store.saves[0], local(2027, 1, 14, 10, 0));
}

TEST(DayPlan, E259_restart_after_the_end_of_the_day_from_the_fallback_time_opens_nothing) {
  TestStore store;
  store.value = local(2027, 1, 13, 7, 0);
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 19, 0)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 19, 0)));
  EXPECT_FALSE(s.co2_open);
  EXPECT_FALSE(s.light_on);
}

TEST(DayPlan, E9_stored_day_start_later_than_now_is_not_taken) {
  // The clock was put back: a stored day start in the future is no day start.
  TestStore store;
  store.value = local(2027, 1, 14, 8, 0);
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 7, 0)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 7, 0)));
  EXPECT_EQ(s.events.started, Start::kNone);
  EXPECT_FALSE(s.co2_open);
  // A signal now counts.
  EXPECT_EQ(plan.signal(run.at(local(2027, 1, 14, 7, 30))).events.started, Start::kSignal);
}

TEST(DayPlan, E9_stored_day_start_later_than_now_counts_only_from_its_time) {
  // Without a signal the stored day start in the future is taken once the
  // clock reaches it: CO2 for its 7 h from then, not earlier.
  TestStore store;
  store.value = local(2027, 1, 14, 8, 0);
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 7, 0)};
  plan.start();
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 7, 59))).co2_open);
  const State s = plan.update(run.at(local(2027, 1, 14, 8, 0)));
  EXPECT_EQ(s.events.started, Start::kStored);
  EXPECT_TRUE(s.co2_open);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 15, 0))).co2_open);
}

// --- FW-S28, FW-O07: without a valid time

TEST(DayPlan, FW_S28_without_a_valid_time_no_start_at_the_fallback_time) {
  TestStore store;
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 5, 0)};
  run.time_valid = false;
  plan.start();
  for (UtcSeconds t = local(2027, 1, 14, 9, 0); t <= local(2027, 1, 14, 18, 0); t += kMinute) {
    const State s = plan.update(run.at(t));
    EXPECT_FALSE(s.co2_open) << t;
    EXPECT_EQ(s.events.started, Start::kNone) << t;
  }
  EXPECT_TRUE(store.saves.empty());
}

TEST(DayPlan, FW_S28_without_a_valid_time_a_real_signal_starts_the_day) {
  TestStore store;
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 5, 0)};
  run.time_valid = false;
  plan.start();
  const State s = plan.signal(run.at(local(2027, 1, 14, 11, 0)));
  EXPECT_EQ(s.events.started, Start::kSignal);
  EXPECT_FALSE(s.events.start_utc.has_value());
  EXPECT_TRUE(s.co2_open);
  EXPECT_TRUE(s.light_on);
}

TEST(DayPlan, FW_S28_stored_day_start_without_a_valid_time_keeps_the_valve_closed) {
  // The coin cell is out: start without a valid time within the CO2 time of
  // the stored day start. The valve stays closed until the day is started.
  TestStore store;
  store.value = local(2027, 1, 14, 7, 0);
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 9, 0)};
  run.time_valid = false;
  plan.start();
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 9, 0))).co2_open);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 11, 0))).co2_open);
  const State s = plan.signal(run.at(local(2027, 1, 14, 11, 30)));
  EXPECT_EQ(s.events.started, Start::kSignal);
  EXPECT_TRUE(s.co2_open);
}

TEST(DayPlan, FW_O07_without_a_valid_time_light_and_co2_by_the_own_clock) {
  TestStore store;
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 5, 0)};
  run.time_valid = false;
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 8, 0)));
  for (UtcSeconds t = local(2027, 1, 14, 8, 0); t <= local(2027, 1, 14, 17, 0); t += kMinute) {
    const State s = plan.update(run.at(t));
    EXPECT_EQ(s.light_on, t < local(2027, 1, 14, 16, 0)) << t;
    EXPECT_EQ(s.co2_open, t < local(2027, 1, 14, 15, 0)) << t;
  }
  // No quiet hours by the own clock: the next morning a signal changes
  // nothing (FW-O07: quiet hours only after "Day ends" or a reset).
  const State next = plan.signal(run.at(local(2027, 1, 15, 8, 0)));
  EXPECT_TRUE(next.events.signal_ignored);
  EXPECT_FALSE(next.co2_open);
}

TEST(DayPlan, FW_O07_E260_time_from_the_network_after_1_h_the_plan_of_the_clock_applies) {
  // Signal at 08:00 without a valid time, the time from the network at
  // 09:00: the day start by the own clock no longer counts, before the
  // fallback time light and CO2 go off. 10:00 starts the day of the clock, a
  // second CO2 time on the same day (E260 (3)).
  TestStore store;
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 5, 0)};
  run.time_valid = false;
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 8, 0)));
  EXPECT_TRUE(plan.update(run.at(local(2027, 1, 14, 8, 59))).co2_open);
  run.time_valid = true;
  const State s = plan.update(run.at(local(2027, 1, 14, 9, 0)));
  EXPECT_TRUE(s.events.own_clock_ended);
  EXPECT_FALSE(s.co2_open);
  EXPECT_FALSE(s.light_on);
  EXPECT_TRUE(s.events.co2_changed);
  EXPECT_TRUE(store.saves.empty());
  // FW-L09: reported once, not again at the next call.
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 9, 1))).events.own_clock_ended);
  const State ten = plan.update(run.at(local(2027, 1, 14, 10, 0)));
  EXPECT_EQ(ten.events.started, Start::kFallback);
  EXPECT_TRUE(ten.co2_open);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 17, 0))).co2_open);
}

TEST(DayPlan, FW_O07_E259_time_from_the_network_after_the_fallback_time_follows_the_plan_from_10) {
  // Signal at 08:00 without a valid time, the time at 11:00: as after a
  // restart the day of the clock began at 10:00, CO2 until 17:00.
  TestStore store;
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 5, 0)};
  run.time_valid = false;
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 8, 0)));
  run.time_valid = true;
  const State s = plan.update(run.at(local(2027, 1, 14, 11, 0)));
  EXPECT_TRUE(s.events.own_clock_ended);
  EXPECT_EQ(s.events.started, Start::kFallback);
  EXPECT_EQ(*s.events.start_utc, local(2027, 1, 14, 10, 0));
  EXPECT_TRUE(s.co2_open);
  EXPECT_EQ(s.co2_until_uptime_us,
            static_cast<std::uint64_t>(local(2027, 1, 14, 17, 0) - run.started) * kUs);
}

TEST(DayPlan, FW_O07_stored_day_start_counts_again_once_the_time_is_valid) {
  // Day started at 07:00, restart without a valid time, a signal at 08:00 by
  // the own clock, the time at 09:00: as after a restart the stored day
  // start applies, CO2 until 14:00.
  TestStore store;
  store.value = local(2027, 1, 14, 7, 0);
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 7, 30)};
  run.time_valid = false;
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 8, 0)));
  run.time_valid = true;
  const State s = plan.update(run.at(local(2027, 1, 14, 9, 0)));
  EXPECT_EQ(s.events.started, Start::kStored);
  EXPECT_TRUE(s.co2_open);
  EXPECT_EQ(s.co2_until_uptime_us,
            static_cast<std::uint64_t>(local(2027, 1, 14, 14, 0) - run.started) * kUs);
}

TEST(DayPlan, FW_O07_time_from_the_network_without_a_day_start_follows_the_plan_of_the_clock) {
  // Start without a valid time, no signal, the time comes at 08:00: the day
  // starts at 10:00 by the fallback time.
  TestStore store;
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 5, 0)};
  run.time_valid = false;
  plan.start();
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 7, 0))).co2_open);
  run.time_valid = true;
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 8, 0))).co2_open);
  EXPECT_EQ(plan.update(run.at(local(2027, 1, 14, 10, 0))).events.started, Start::kFallback);
}

// --- E260: the day ends at the latest with the quiet hours

TEST(DayPlan, E259_signal_at_20_after_the_day_of_the_fallback_time_changes_nothing) {
  // Restart at 19:00, the last day start the day before: the day of today
  // started at 10:00 (E259) and ended at 18:00. A signal at 20:00 changes
  // nothing: a day has started since 24:00 (FW-O01).
  TestStore store;
  store.value = local(2027, 1, 13, 7, 0);
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 19, 0)};
  plan.start();
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 19, 0))).co2_open);
  EXPECT_TRUE(plan.signal(run.at(local(2027, 1, 14, 20, 0))).events.signal_ignored);
}

TEST(DayPlan, E260_co2_and_light_close_at_24_and_the_next_day_start_counts) {
  // A late day start: with the fallback time set to 23:00 a signal at 20:00
  // counts. CO2 would run until 03:00 and the light until 04:00: both end at
  // 24:00, when the quiet hours begin.
  TestStore store;
  Settings settings;
  settings.fallback_hour = 23;
  DayPlan plan(berlin(), store, settings);
  const TestRun run{local(2027, 1, 14, 18, 0)};
  plan.start();
  const State s = plan.signal(run.at(local(2027, 1, 14, 20, 0)));
  EXPECT_EQ(s.events.started, Start::kSignal);
  EXPECT_TRUE(s.co2_open);
  EXPECT_TRUE(s.light_on);
  EXPECT_EQ(s.co2_until_uptime_us,
            static_cast<std::uint64_t>(local(2027, 1, 15, 0, 0) - run.started) * kUs);
  EXPECT_TRUE(plan.update(run.at(local(2027, 1, 14, 23, 59))).co2_open);
  const State midnight = plan.update(run.at(local(2027, 1, 15, 0, 0)));
  EXPECT_FALSE(midnight.co2_open);
  EXPECT_FALSE(midnight.light_on);
  // The quiet hours have begun: a signal at 00:30 starts a new day.
  const State next = plan.signal(run.at(local(2027, 1, 15, 0, 30)));
  EXPECT_EQ(next.events.started, Start::kSignal);
  EXPECT_TRUE(next.co2_open);
}

TEST(DayPlan, E260_co2_is_never_open_while_the_light_is_off) {
  // Every minute of two days, with a signal, the fallback time, a late start
  // cut at 24:00, a run without a valid time and a restart.
  struct Case {
    Settings settings;
    bool time_valid;
    std::optional<UtcSeconds> stored;
    std::optional<UtcSeconds> signal_at;
  };
  Settings late;
  late.fallback_hour = 23;
  Settings no_gap;
  no_gap.co2_before_light_off_seconds = 0;
  const std::vector<Case> cases = {
      {Settings{}, true, std::nullopt, local(2027, 1, 14, 7, 0)},
      {Settings{}, true, std::nullopt, std::nullopt},
      {late, true, std::nullopt, local(2027, 1, 14, 20, 0)},
      {no_gap, true, std::nullopt, local(2027, 1, 14, 21, 0)},
      {Settings{}, false, std::nullopt, local(2027, 1, 14, 8, 0)},
      {Settings{}, true, local(2027, 1, 14, 7, 0), std::nullopt},
  };
  for (std::size_t i = 0; i < cases.size(); ++i) {
    const Case& c = cases[i];
    TestStore store;
    store.value = c.stored;
    DayPlan plan(berlin(), store, c.settings);
    TestRun run{local(2027, 1, 14, 5, 0)};
    run.time_valid = c.time_valid;
    plan.start();
    int open_minutes = 0;
    for (UtcSeconds t = run.started; t < local(2027, 1, 16, 5, 0); t += kMinute) {
      const State s = c.signal_at && t == *c.signal_at ? plan.signal(run.at(t)) : plan.update(run.at(t));
      if (s.co2_open) ++open_minutes;
      EXPECT_TRUE(s.light_on || !s.co2_open) << i << " " << t;
    }
    EXPECT_GT(open_minutes, 0) << i;
  }
}

TEST(DayPlan, E260_day_start_of_the_day_before_is_over_after_a_restart_after_24) {
  TestStore store;
  store.value = local(2027, 1, 14, 20, 0);
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 15, 1, 0)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 15, 1, 0)));
  EXPECT_FALSE(s.co2_open);
  EXPECT_FALSE(s.light_on);
  EXPECT_EQ(s.events.started, Start::kNone);
}

// --- FW-O13: local time in the nights of the change of the clock

TEST(DayPlan, FW_O13_quiet_hours_at_2_30_start_at_3_and_the_day_start_after_them_counts) {
  // 28.03.2027: the clock goes from 02:00 to 03:00. Quiet hours set to 02:30
  // begin at 03:00.
  TestStore store;
  Settings settings;
  settings.quiet_hour = 2;
  settings.quiet_minute = 30;
  DayPlan plan(berlin(), store, settings);
  ASSERT_FALSE(plan.settings_rejected());
  const TestRun run{local(2027, 3, 27, 5, 0)};
  plan.start();
  plan.signal(run.at(local(2027, 3, 27, 9, 0)));
  // 01:59 is still before the quiet hours: the day of 27.03 runs.
  EXPECT_TRUE(plan.signal(run.at(local(2027, 3, 28, 1, 59))).events.signal_ignored);
  // 03:00: the quiet hours have begun, the day start after them counts.
  const UtcSeconds three = local(2027, 3, 28, 3, 0);
  EXPECT_EQ(three - local(2027, 3, 28, 1, 59), 1 * kMinute);
  const State s = plan.signal(run.at(three));
  EXPECT_EQ(s.events.started, Start::kSignal);
  EXPECT_TRUE(s.co2_open);
}

TEST(DayPlan, FW_O13_fallback_time_at_10_local_time_on_both_days_of_the_change) {
  for (const int month_day : {328, 1031}) {
    const int month = month_day / 100;
    const int day = month_day % 100;
    TestStore store;
    DayPlan plan(berlin(), store);
    const TestRun run{local(2027, month, day, 0, 30)};
    plan.start();
    EXPECT_FALSE(plan.update(run.at(local(2027, month, day, 9, 59))).co2_open) << month_day;
    const State s = plan.update(run.at(local(2027, month, day, 10, 0)));
    EXPECT_EQ(s.events.started, Start::kFallback) << month_day;
    EXPECT_EQ(to_local(berlin(), *s.events.start_utc).hour, 10) << month_day;
    // FW-O13: the light period counts in real time, 7 h of CO2 also here.
    EXPECT_EQ(s.co2_until_uptime_us,
              static_cast<std::uint64_t>(local(2027, month, day, 17, 0) - run.started) * kUs)
        << month_day;
  }
}

// --- FW-O13: the range of the clock times

TEST(DayPlan, FW_O13_settings_outside_the_clock_are_not_taken) {
  TestStore store;
  Settings hour;
  hour.fallback_hour = 24;
  Settings minute;
  minute.quiet_minute = 60;
  Settings negative;
  negative.fallback_minute = -1;
  Settings no_light;
  no_light.light_seconds = 0;
  Settings co2_longer;
  co2_longer.co2_before_light_off_seconds = co2_longer.light_seconds + 1;
  Settings co2_negative;
  co2_negative.co2_before_light_off_seconds = -1;
  for (const Settings& s : {hour, minute, negative, no_light, co2_longer, co2_negative}) {
    DayPlan plan(berlin(), store, s);
    EXPECT_TRUE(plan.settings_rejected());
    // The starting values apply: the day starts at 10:00.
    const TestRun run{local(2027, 1, 14, 5, 0)};
    plan.start();
    EXPECT_EQ(plan.update(run.at(local(2027, 1, 14, 10, 0))).events.started, Start::kFallback);
    store.value.reset();
  }
}

TEST(DayPlan, FW_O01_FW_O02_starting_values_match_the_rows) {
  const Settings s;
  EXPECT_EQ(s.fallback_hour, 10);
  EXPECT_EQ(s.fallback_minute, 0);
  EXPECT_EQ(s.quiet_hour, 0);
  EXPECT_EQ(s.quiet_minute, 0);
  EXPECT_EQ(s.light_seconds, 8 * kHour);
  EXPECT_EQ(s.co2_before_light_off_seconds, 1 * kHour);
}
