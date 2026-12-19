// Unit tests of the day plan with a simulated clock (FW-O01 to FW-O04,
// FW-O07, FW-O13, FW-S03, FW-S28, FW-S59, E259 to E261, E264). Every time is
// written as local time of Europe/Berlin and the values are those of the
// rows, not taken from day_plan.h: fallback time 10:00, light 8 h, CO2 7 h,
// quiet hours from 24:00.
#include <gtest/gtest.h>

#include <cstdint>
#include <optional>
#include <vector>

#include "logic/day_plan.h"
#include "logic/local_time.h"

using logic::day_plan::Bound;
using logic::day_plan::DayEnd;
using logic::day_plan::DayPlan;
using logic::day_plan::Durations;
using logic::day_plan::End;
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
  bool load_end(DayEnd& end) override {
    if (!end_value) return false;
    end = *end_value;
    return true;
  }
  bool save_end(const DayEnd& end) override {
    end_saves.push_back(end);
    if (!works) return false;
    end_value = end;
    return true;
  }
  bool clear_end() override {
    ++end_clears;
    if (!works) return false;
    end_value.reset();
    return true;
  }
  std::optional<UtcSeconds> value;
  std::vector<UtcSeconds> saves;
  std::optional<DayEnd> end_value;
  std::vector<DayEnd> end_saves;
  int end_clears = 0;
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
  no_gap.co2_seconds = no_gap.light_seconds;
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
  co2_longer.co2_seconds = co2_longer.light_seconds + 1;
  Settings co2_negative;
  co2_negative.co2_seconds = -1;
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
  EXPECT_EQ(s.co2_seconds, 7 * kHour);
}

// --- FW-O02, E260 (4): the CO2 duration apart from the light period

TEST(DayPlan, FW_O02_light_10_h_and_co2_7_h_give_co2_from_7_to_14) {
  TestStore store;
  Settings settings;
  settings.light_seconds = 10 * kHour;
  settings.co2_seconds = 7 * kHour;
  DayPlan plan(berlin(), store, settings);
  ASSERT_FALSE(plan.settings_rejected());
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  for (UtcSeconds t = local(2027, 1, 14, 7, 0); t < local(2027, 1, 14, 18, 0); t += kMinute) {
    const State s = plan.update(run.at(t));
    EXPECT_EQ(s.light_on, t < local(2027, 1, 14, 17, 0)) << t;
    EXPECT_EQ(s.co2_open, t < local(2027, 1, 14, 14, 0)) << t;
  }
}

// --- FW-O03, E261: the reset of the day start

TEST(DayPlan, FW_O03_reset_at_5_30_switches_off_starts_the_quiet_hours_and_the_day_starts_at_10) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 4, 0)};
  plan.start();
  // Before the day start the quiet hours of the night run.
  EXPECT_TRUE(plan.update(run.at(local(2027, 1, 14, 4, 30))).quiet);
  const State day = plan.signal(run.at(local(2027, 1, 14, 5, 0)));
  EXPECT_TRUE(day.light_on);
  EXPECT_TRUE(day.co2_open);
  EXPECT_FALSE(day.quiet);
  const State r = plan.reset(run.at(local(2027, 1, 14, 5, 30)));
  EXPECT_EQ(r.events.ended, End::kReset);
  EXPECT_FALSE(r.events.end_stored);
  EXPECT_EQ(*r.events.end_utc, local(2027, 1, 14, 5, 30));
  EXPECT_FALSE(r.light_on);
  EXPECT_FALSE(r.co2_open);
  EXPECT_TRUE(r.quiet);
  EXPECT_TRUE(r.events.quiet_changed);
  EXPECT_TRUE(r.events.light_changed);
  EXPECT_TRUE(r.events.co2_changed);
  // E261: stored with its time.
  ASSERT_EQ(store.end_saves.size(), 1u);
  EXPECT_EQ(store.end_saves[0].kind, End::kReset);
  EXPECT_EQ(store.end_saves[0].at, local(2027, 1, 14, 5, 30));
  for (UtcSeconds t = local(2027, 1, 14, 5, 31); t < local(2027, 1, 14, 10, 0); t += kMinute) {
    const State s = plan.update(run.at(t));
    EXPECT_FALSE(s.light_on) << t;
    EXPECT_FALSE(s.co2_open) << t;
    EXPECT_TRUE(s.quiet) << t;
  }
  const State ten = plan.update(run.at(local(2027, 1, 14, 10, 0)));
  EXPECT_EQ(ten.events.started, Start::kFallback);
  EXPECT_TRUE(ten.light_on);
  EXPECT_TRUE(ten.co2_open);
  EXPECT_FALSE(ten.quiet);
  // The day start ends the reset, also in the store.
  EXPECT_FALSE(store.end_value.has_value());
  EXPECT_EQ(store.value, local(2027, 1, 14, 10, 0));
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 17, 0))).co2_open);
}

TEST(DayPlan, FW_O03_reset_at_5_30_and_power_outage_from_9_to_11_start_the_day_at_10) {
  TestStore store;
  {
    DayPlan plan(berlin(), store);
    const TestRun run{local(2027, 1, 14, 4, 0)};
    plan.start();
    plan.signal(run.at(local(2027, 1, 14, 5, 0)));
    plan.reset(run.at(local(2027, 1, 14, 5, 30)));
    EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 8, 59))).light_on);
  }
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 11, 0)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 11, 0)));
  EXPECT_EQ(s.events.started, Start::kFallback);
  EXPECT_EQ(*s.events.start_utc, local(2027, 1, 14, 10, 0));
  EXPECT_TRUE(s.light_on);
  EXPECT_TRUE(s.co2_open);
  // E259: CO2 until 17:00 as planned from 10:00.
  EXPECT_EQ(s.co2_until_uptime_us, static_cast<std::uint64_t>(6 * kHour) * kUs);
}

TEST(DayPlan, FW_O03_E261_reset_at_5_30_and_restart_at_6_the_day_starts_at_10) {
  TestStore store;
  store.value = local(2027, 1, 14, 5, 0);
  store.end_value = DayEnd{End::kReset, local(2027, 1, 14, 5, 30)};
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 6, 0)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 6, 0)));
  EXPECT_EQ(s.events.started, Start::kNone);
  EXPECT_EQ(s.events.ended, End::kReset);
  EXPECT_TRUE(s.events.end_stored);
  EXPECT_FALSE(s.light_on);
  EXPECT_FALSE(s.co2_open);
  EXPECT_TRUE(s.quiet);
  // Reported once.
  EXPECT_EQ(plan.update(run.at(local(2027, 1, 14, 6, 1))).events.ended, End::kNone);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 9, 59))).light_on);
  const State ten = plan.update(run.at(local(2027, 1, 14, 10, 0)));
  EXPECT_EQ(ten.events.started, Start::kFallback);
  EXPECT_TRUE(ten.co2_open);
}

TEST(DayPlan, FW_O03_after_a_reset_at_11_only_a_signal_starts_the_day) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  EXPECT_EQ(plan.update(run.at(local(2027, 1, 14, 10, 0))).events.started, Start::kFallback);
  const State r = plan.reset(run.at(local(2027, 1, 14, 11, 0)));
  EXPECT_FALSE(r.light_on);
  EXPECT_TRUE(r.quiet);
  // The fallback time at 10:00 has passed and does not start the day again.
  for (UtcSeconds t = local(2027, 1, 14, 11, 1); t < local(2027, 1, 14, 13, 0); t += kMinute) {
    const State s = plan.update(run.at(t));
    EXPECT_EQ(s.events.started, Start::kNone) << t;
    EXPECT_FALSE(s.light_on) << t;
  }
  // A signal starts it.
  const State s = plan.signal(run.at(local(2027, 1, 14, 13, 0)));
  EXPECT_EQ(s.events.started, Start::kSignal);
  EXPECT_TRUE(s.light_on);
  EXPECT_TRUE(s.co2_open);
  EXPECT_FALSE(s.quiet);
}

TEST(DayPlan, FW_O03_without_a_signal_the_day_stays_undone_until_the_quiet_hours) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  plan.update(run.at(local(2027, 1, 14, 10, 0)));
  plan.reset(run.at(local(2027, 1, 14, 11, 0)));
  for (UtcSeconds t = local(2027, 1, 14, 11, 1); t < local(2027, 1, 15, 10, 0); t += kMinute) {
    const State s = plan.update(run.at(t));
    EXPECT_EQ(s.events.started, Start::kNone) << t;
    EXPECT_FALSE(s.light_on) << t;
    EXPECT_TRUE(s.quiet) << t;
  }
  EXPECT_EQ(plan.update(run.at(local(2027, 1, 15, 10, 0))).events.started, Start::kFallback);
}

TEST(DayPlan, FW_O03_E261_reset_at_11_and_restart_at_12_only_a_signal_starts_the_day) {
  TestStore store;
  {
    DayPlan plan(berlin(), store);
    const TestRun run{local(2027, 1, 14, 5, 0)};
    plan.start();
    plan.update(run.at(local(2027, 1, 14, 10, 0)));
    plan.reset(run.at(local(2027, 1, 14, 11, 0)));
  }
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 12, 0)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 12, 0)));
  // No day start at 10:00 (E259 does not apply to it) and none stored.
  EXPECT_EQ(s.events.started, Start::kNone);
  EXPECT_EQ(s.events.ended, End::kReset);
  EXPECT_FALSE(s.light_on);
  EXPECT_FALSE(s.co2_open);
  EXPECT_TRUE(s.quiet);
  EXPECT_EQ(store.saves.size(), 1u);
  for (UtcSeconds t = local(2027, 1, 14, 12, 1); t < local(2027, 1, 14, 13, 0); t += kMinute) {
    EXPECT_FALSE(plan.update(run.at(t)).light_on) << t;
  }
  const State day = plan.signal(run.at(local(2027, 1, 14, 13, 0)));
  EXPECT_EQ(day.events.started, Start::kSignal);
  EXPECT_TRUE(day.light_on);
  EXPECT_TRUE(day.co2_open);
  // CO2 7 h from 13:00.
  EXPECT_EQ(day.co2_until_uptime_us,
            static_cast<std::uint64_t>(local(2027, 1, 14, 20, 0) - run.started) * kUs);
}

TEST(DayPlan, FW_O03_E261_on_the_next_day_a_power_outage_over_10_starts_the_day_at_10) {
  TestStore store;
  {
    DayPlan plan(berlin(), store);
    const TestRun run{local(2027, 1, 14, 5, 0)};
    plan.start();
    plan.update(run.at(local(2027, 1, 14, 10, 0)));
    plan.reset(run.at(local(2027, 1, 14, 11, 0)));
    plan.update(run.at(local(2027, 1, 15, 9, 0)));
  }
  // Outage from 09:00 to 11:00 on the next day: the reset of the day before
  // ended with the quiet hours at 24:00.
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 15, 11, 0)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 15, 11, 0)));
  EXPECT_EQ(s.events.ended, End::kNone);
  EXPECT_EQ(s.events.started, Start::kFallback);
  EXPECT_EQ(*s.events.start_utc, local(2027, 1, 15, 10, 0));
  EXPECT_TRUE(s.co2_open);
}

TEST(DayPlan, FW_O03_E261_reset_holds_only_until_the_quiet_hours_by_the_clock) {
  // A reset at 20:00 after the day ended: the next quiet hours begin at
  // 24:00, the fallback time of the next day starts the day.
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  EXPECT_EQ(plan.reset(run.at(local(2027, 1, 14, 20, 0))).events.ended, End::kReset);
  EXPECT_TRUE(plan.update(run.at(local(2027, 1, 15, 9, 59))).quiet);
  const State s = plan.update(run.at(local(2027, 1, 15, 10, 0)));
  EXPECT_EQ(s.events.started, Start::kFallback);
  EXPECT_TRUE(s.light_on);
}

TEST(DayPlan, FW_O03_E261_reset_without_a_valid_time_is_not_stored) {
  // Signal at 08:00 and reset at 09:00 by the own clock: the reset switches
  // off and starts the quiet hours, nothing is stored. Time valid at 09:30:
  // the plan of the clock applies, the day starts at 10:00 (E260 (3)).
  TestStore store;
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 5, 0)};
  run.time_valid = false;
  plan.start();
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 7, 0))).quiet);
  EXPECT_TRUE(plan.signal(run.at(local(2027, 1, 14, 8, 0))).co2_open);
  const State r = plan.reset(run.at(local(2027, 1, 14, 9, 0)));
  EXPECT_EQ(r.events.ended, End::kReset);
  EXPECT_FALSE(r.events.end_utc.has_value());
  EXPECT_FALSE(r.light_on);
  EXPECT_FALSE(r.co2_open);
  EXPECT_TRUE(r.quiet);
  EXPECT_TRUE(store.end_saves.empty());
  EXPECT_FALSE(r.events.saved);
  run.time_valid = true;
  const State valid = plan.update(run.at(local(2027, 1, 14, 9, 30)));
  EXPECT_TRUE(valid.events.own_clock_ended);
  EXPECT_FALSE(valid.light_on);
  EXPECT_EQ(plan.update(run.at(local(2027, 1, 14, 10, 0))).events.started, Start::kFallback);
}

TEST(DayPlan, FW_O03_E261_reset_without_a_valid_time_lets_the_stored_day_start_count_again) {
  // E261: accepted. Day started at 07:00, restart without a valid time, a
  // signal and a reset by the own clock, the time valid at 09:30: the stored
  // day start applies, light and CO2 on until 15:00 and 14:00.
  TestStore store;
  store.value = local(2027, 1, 14, 7, 0);
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 8, 0)};
  run.time_valid = false;
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 8, 30)));
  EXPECT_TRUE(plan.reset(run.at(local(2027, 1, 14, 9, 0))).quiet);
  run.time_valid = true;
  const State s = plan.update(run.at(local(2027, 1, 14, 9, 30)));
  EXPECT_EQ(s.events.started, Start::kStored);
  EXPECT_TRUE(s.light_on);
  EXPECT_TRUE(s.co2_open);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 14, 0))).co2_open);
}

TEST(DayPlan, FW_O03_reset_during_a_reset_changes_nothing) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  plan.reset(run.at(local(2027, 1, 14, 8, 0)));
  const State again = plan.reset(run.at(local(2027, 1, 14, 9, 0)));
  EXPECT_TRUE(again.events.reset_ignored);
  EXPECT_EQ(again.events.ended, End::kNone);
  EXPECT_EQ(store.end_saves.size(), 1u);
  // The day still starts at 10:00, after the first reset.
  EXPECT_EQ(plan.update(run.at(local(2027, 1, 14, 10, 0))).events.started, Start::kFallback);
}

TEST(DayPlan, FW_O03_reset_runs_on_when_the_store_fails) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  store.works = false;
  const State r = plan.reset(run.at(local(2027, 1, 14, 11, 0)));
  EXPECT_TRUE(r.events.saved);
  EXPECT_FALSE(r.events.save_ok);
  EXPECT_FALSE(r.light_on);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 12, 0))).light_on);
}

TEST(DayPlan, FW_O07_without_a_valid_time_a_reset_starts_the_quiet_hours) {
  TestStore store;
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 0, 30)};
  run.time_valid = false;
  plan.start();
  // No quiet hours by the internal clock.
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 1, 0))).quiet);
  const State r = plan.reset(run.at(local(2027, 1, 14, 1, 0)));
  EXPECT_TRUE(r.quiet);
  EXPECT_TRUE(r.events.quiet_changed);
  // A signal after it starts the day by the own clock.
  const State s = plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  EXPECT_EQ(s.events.started, Start::kSignal);
  EXPECT_TRUE(s.co2_open);
  EXPECT_FALSE(s.quiet);
}

// --- FW-O04, E261: "Day ends"

TEST(DayPlan, FW_O04_day_ends_at_12_restart_at_12_30_switched_off_at_13) {
  TestStore store;
  {
    DayPlan plan(berlin(), store);
    const TestRun run{local(2027, 1, 14, 5, 0)};
    plan.start();
    plan.signal(run.at(local(2027, 1, 14, 8, 0)));
    const State e = plan.day_ends(run.at(local(2027, 1, 14, 12, 0)));
    EXPECT_EQ(e.events.ended, End::kDayEnds);
    EXPECT_FALSE(e.light_on);
    EXPECT_FALSE(e.co2_open);
    EXPECT_TRUE(e.quiet);
    ASSERT_EQ(store.end_saves.size(), 1u);
    EXPECT_EQ(store.end_saves[0].kind, End::kDayEnds);
    EXPECT_EQ(store.end_saves[0].at, local(2027, 1, 14, 12, 0));
  }
  // Restart at 12:30: light and CO2 stay off, the quiet hours go on.
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 12, 30)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 12, 30)));
  EXPECT_EQ(s.events.ended, End::kDayEnds);
  EXPECT_TRUE(s.events.end_stored);
  EXPECT_EQ(s.events.started, Start::kNone);
  EXPECT_FALSE(s.light_on);
  EXPECT_FALSE(s.co2_open);
  EXPECT_TRUE(s.quiet);
  EXPECT_FALSE(plan.update(run.at(local(2027, 1, 14, 12, 59))).light_on);
  // Switched off at 13:00: the plan of the day from 08:00, light until
  // 16:00, CO2 until 15:00, nothing made up.
  const State r = plan.resume(run.at(local(2027, 1, 14, 13, 0)));
  EXPECT_TRUE(r.events.resumed);
  EXPECT_TRUE(r.light_on);
  EXPECT_TRUE(r.co2_open);
  EXPECT_FALSE(r.quiet);
  EXPECT_EQ(r.co2_until_uptime_us,
            static_cast<std::uint64_t>(local(2027, 1, 14, 15, 0) - run.started) * kUs);
  EXPECT_FALSE(store.end_value.has_value());
  for (UtcSeconds t = local(2027, 1, 14, 13, 0); t < local(2027, 1, 14, 17, 0); t += kMinute) {
    const State u = plan.update(run.at(t));
    EXPECT_EQ(u.light_on, t < local(2027, 1, 14, 16, 0)) << t;
    EXPECT_EQ(u.co2_open, t < local(2027, 1, 14, 15, 0)) << t;
  }
}

TEST(DayPlan, FW_O04_the_next_day_start_ends_it) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 8, 0)));
  plan.day_ends(run.at(local(2027, 1, 14, 12, 0)));
  // The quiet hours run since "Day ends": a signal starts the day.
  const State s = plan.signal(run.at(local(2027, 1, 14, 13, 0)));
  EXPECT_EQ(s.events.started, Start::kSignal);
  EXPECT_TRUE(s.light_on);
  EXPECT_TRUE(s.co2_open);
  EXPECT_FALSE(s.quiet);
  EXPECT_FALSE(store.end_value.has_value());
  EXPECT_EQ(store.end_clears, 1);
  // Switching off afterwards changes nothing.
  EXPECT_TRUE(plan.resume(run.at(local(2027, 1, 14, 14, 0))).events.resume_ignored);
}

TEST(DayPlan, FW_O04_E261_day_ends_holds_only_until_the_quiet_hours_by_the_clock) {
  // Restart at 01:00 the next day: "Day ends" of 12:00 no longer holds, the
  // quiet hours of the night run and the fallback time starts the day.
  TestStore store;
  store.value = local(2027, 1, 14, 8, 0);
  store.end_value = DayEnd{End::kDayEnds, local(2027, 1, 14, 12, 0)};
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 15, 1, 0)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 15, 1, 0)));
  EXPECT_EQ(s.events.ended, End::kNone);
  EXPECT_TRUE(s.quiet);
  EXPECT_TRUE(plan.resume(run.at(local(2027, 1, 15, 2, 0))).events.resume_ignored);
  EXPECT_EQ(plan.update(run.at(local(2027, 1, 15, 10, 0))).events.started, Start::kFallback);
}

TEST(DayPlan, FW_O04_E261_fallback_time_after_day_ends_starts_the_day) {
  // E261: a fallback time after "Day ends" starts the day as usual, also
  // during a restart (E259).
  TestStore store;
  {
    DayPlan plan(berlin(), store);
    const TestRun run{local(2027, 1, 14, 5, 0)};
    plan.start();
    plan.signal(run.at(local(2027, 1, 14, 6, 0)));
    plan.day_ends(run.at(local(2027, 1, 14, 7, 0)));
  }
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 10, 30)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 10, 30)));
  EXPECT_EQ(s.events.started, Start::kFallback);
  EXPECT_EQ(*s.events.start_utc, local(2027, 1, 14, 10, 0));
  EXPECT_TRUE(s.light_on);
  EXPECT_FALSE(store.end_value.has_value());
}

TEST(DayPlan, FW_O04_day_ends_without_a_valid_time_is_not_stored) {
  // By the own clock: day from 08:00, "Day ends" at 09:00, switched off at
  // 10:00 the light runs until 16:00 and CO2 until 15:00.
  TestStore store;
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 5, 0)};
  run.time_valid = false;
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 8, 0)));
  const State e = plan.day_ends(run.at(local(2027, 1, 14, 9, 0)));
  EXPECT_EQ(e.events.ended, End::kDayEnds);
  EXPECT_FALSE(e.light_on);
  EXPECT_FALSE(e.co2_open);
  EXPECT_TRUE(e.quiet);
  EXPECT_TRUE(store.end_saves.empty());
  EXPECT_FALSE(e.events.saved);
  const State r = plan.resume(run.at(local(2027, 1, 14, 10, 0)));
  EXPECT_TRUE(r.events.resumed);
  EXPECT_FALSE(r.quiet);
  for (UtcSeconds t = local(2027, 1, 14, 10, 0); t < local(2027, 1, 14, 17, 0); t += kMinute) {
    const State u = plan.update(run.at(t));
    EXPECT_EQ(u.light_on, t < local(2027, 1, 14, 16, 0)) << t;
    EXPECT_EQ(u.co2_open, t < local(2027, 1, 14, 15, 0)) << t;
  }
  EXPECT_EQ(store.end_clears, 0);
}

TEST(DayPlan, FW_O04_E261_day_ends_without_a_valid_time_lets_the_stored_day_start_count_again) {
  // Accepted (E261): once the time is valid the stored day start switches
  // light and CO2 on again.
  TestStore store;
  store.value = local(2027, 1, 14, 7, 0);
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 8, 0)};
  run.time_valid = false;
  plan.start();
  EXPECT_TRUE(plan.day_ends(run.at(local(2027, 1, 14, 9, 0))).quiet);
  run.time_valid = true;
  const State s = plan.update(run.at(local(2027, 1, 14, 9, 30)));
  EXPECT_TRUE(s.events.own_clock_ended);
  EXPECT_TRUE(s.light_on);
  EXPECT_TRUE(s.co2_open);
  EXPECT_FALSE(s.quiet);
}

TEST(DayPlan, FW_O04_E264_resume_without_a_valid_time_leaves_a_stored_day_ends) {
  // Day from 08:00, "Day ends" at 12:00, restart at 12:30 without a valid
  // time, "Resume day" at 12:45, the time valid at 13:00.
  for (const bool signal_after : {false, true}) {
    TestStore store;
    store.value = local(2027, 1, 14, 8, 0);
    store.end_value = DayEnd{End::kDayEnds, local(2027, 1, 14, 12, 0)};
    DayPlan plan(berlin(), store);
    TestRun run{local(2027, 1, 14, 12, 30)};
    run.time_valid = false;
    plan.start();
    const State r = plan.resume(run.at(local(2027, 1, 14, 12, 45)));
    EXPECT_TRUE(r.events.resume_ignored);
    EXPECT_FALSE(r.events.resumed);
    EXPECT_FALSE(r.light_on);
    EXPECT_FALSE(r.co2_open);
    EXPECT_EQ(store.end_clears, 0);
    EXPECT_TRUE(store.end_saves.empty());
    run.time_valid = true;
    const State valid = plan.update(run.at(local(2027, 1, 14, 13, 0)));
    EXPECT_EQ(valid.events.ended, End::kDayEnds);
    EXPECT_TRUE(valid.events.end_stored);
    EXPECT_EQ(valid.events.end_utc, local(2027, 1, 14, 12, 0));
    EXPECT_EQ(valid.events.started, Start::kNone);
    // It goes on until the next day start: a signal at 14:00, or without one
    // the fallback time of the next day, after the quiet hours of the night.
    const UtcSeconds next =
        signal_after ? local(2027, 1, 14, 14, 0) : local(2027, 1, 15, 10, 0);
    for (UtcSeconds t = local(2027, 1, 14, 13, 0); t < next; t += kMinute) {
      const State s = plan.update(run.at(t));
      EXPECT_FALSE(s.light_on) << t;
      EXPECT_FALSE(s.co2_open) << t;
      EXPECT_TRUE(s.quiet) << t;
    }
    const State day = signal_after ? plan.signal(run.at(next)) : plan.update(run.at(next));
    EXPECT_EQ(day.events.started, signal_after ? Start::kSignal : Start::kFallback);
    EXPECT_TRUE(day.light_on);
    EXPECT_TRUE(day.co2_open);
    EXPECT_FALSE(day.quiet);
  }
}

TEST(DayPlan, FW_O03_E264_reset_without_a_valid_time_does_not_replace_a_stored_day_ends) {
  // Day from 08:00, "Day ends" at 12:00, restart at 12:30 without a valid
  // time, a reset at 12:45, the time valid at 13:00.
  TestStore store;
  store.value = local(2027, 1, 14, 8, 0);
  store.end_value = DayEnd{End::kDayEnds, local(2027, 1, 14, 12, 0)};
  DayPlan plan(berlin(), store);
  TestRun run{local(2027, 1, 14, 12, 30)};
  run.time_valid = false;
  plan.start();
  const State r = plan.reset(run.at(local(2027, 1, 14, 12, 45)));
  EXPECT_EQ(r.events.ended, End::kReset);
  EXPECT_FALSE(r.light_on);
  EXPECT_FALSE(r.co2_open);
  EXPECT_TRUE(r.quiet);
  EXPECT_TRUE(store.end_saves.empty());
  EXPECT_EQ(store.end_clears, 0);
  run.time_valid = true;
  const State valid = plan.update(run.at(local(2027, 1, 14, 13, 0)));
  EXPECT_EQ(valid.events.ended, End::kDayEnds);
  EXPECT_TRUE(valid.events.end_stored);
  EXPECT_EQ(valid.events.end_utc, local(2027, 1, 14, 12, 0));
  EXPECT_FALSE(valid.light_on);
  EXPECT_FALSE(valid.co2_open);
  EXPECT_TRUE(valid.quiet);
  // It is still "Day ends", not a reset: it can be switched off, the plan of
  // the day from 08:00 applies.
  const State on = plan.resume(run.at(local(2027, 1, 14, 13, 30)));
  EXPECT_TRUE(on.events.resumed);
  EXPECT_TRUE(on.light_on);
  EXPECT_TRUE(on.co2_open);
}

TEST(DayPlan, FW_O04_FW_O03_a_reset_cannot_be_switched_off_and_takes_the_place_of_day_ends) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 8, 0)));
  // A reset cannot be switched off.
  plan.reset(run.at(local(2027, 1, 14, 9, 0)));
  const State r1 = plan.resume(run.at(local(2027, 1, 14, 9, 30)));
  EXPECT_TRUE(r1.events.resume_ignored);
  EXPECT_FALSE(r1.light_on);
  // "Day ends" during the reset changes nothing.
  EXPECT_TRUE(plan.day_ends(run.at(local(2027, 1, 14, 9, 40))).events.day_ends_ignored);
  EXPECT_FALSE(plan.resume(run.at(local(2027, 1, 14, 9, 50))).light_on);
  // The next day: "Day ends", then a reset, then switching off: stays off.
  plan.signal(run.at(local(2027, 1, 15, 8, 0)));
  plan.day_ends(run.at(local(2027, 1, 15, 12, 0)));
  EXPECT_EQ(plan.reset(run.at(local(2027, 1, 15, 12, 30))).events.ended, End::kReset);
  EXPECT_EQ(store.end_value->kind, End::kReset);
  const State r2 = plan.resume(run.at(local(2027, 1, 15, 13, 0)));
  EXPECT_TRUE(r2.events.resume_ignored);
  EXPECT_FALSE(r2.light_on);
  EXPECT_TRUE(r2.quiet);
}

TEST(DayPlan, FW_O04_day_ends_during_day_ends_changes_nothing) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  plan.signal(run.at(local(2027, 1, 14, 8, 0)));
  plan.day_ends(run.at(local(2027, 1, 14, 12, 0)));
  const State again = plan.day_ends(run.at(local(2027, 1, 14, 12, 30)));
  EXPECT_TRUE(again.events.day_ends_ignored);
  EXPECT_EQ(store.end_saves.size(), 1u);
  // Switched off, the plan from 08:00 applies.
  EXPECT_TRUE(plan.resume(run.at(local(2027, 1, 14, 13, 0))).light_on);
}

TEST(DayPlan, E9_stored_day_end_later_than_now_is_not_taken) {
  TestStore store;
  store.value = local(2027, 1, 14, 7, 0);
  store.end_value = DayEnd{End::kDayEnds, local(2027, 1, 14, 12, 0)};
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 9, 0)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 9, 0)));
  EXPECT_EQ(s.events.ended, End::kNone);
  EXPECT_TRUE(s.light_on);
}

TEST(DayPlan, E261_stored_day_end_before_a_stored_day_start_no_longer_holds) {
  // The removal after the day start failed: the day start after it counts.
  TestStore store;
  store.end_value = DayEnd{End::kReset, local(2027, 1, 14, 5, 30)};
  store.value = local(2027, 1, 14, 7, 0);
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 9, 0)};
  plan.start();
  const State s = plan.update(run.at(local(2027, 1, 14, 9, 0)));
  EXPECT_EQ(s.events.ended, End::kNone);
  EXPECT_EQ(s.events.started, Start::kStored);
  EXPECT_TRUE(s.co2_open);
}

TEST(DayPlan, E260_co2_is_never_open_while_the_light_is_off_with_reset_and_day_ends) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  for (UtcSeconds t = run.started; t < local(2027, 1, 16, 5, 0); t += kMinute) {
    State s;
    if (t == local(2027, 1, 14, 7, 0) || t == local(2027, 1, 15, 13, 0)) {
      s = plan.signal(run.at(t));
    } else if (t == local(2027, 1, 14, 9, 0)) {
      s = plan.day_ends(run.at(t));
    } else if (t == local(2027, 1, 14, 9, 30)) {
      s = plan.resume(run.at(t));
    } else if (t == local(2027, 1, 15, 11, 0)) {
      s = plan.reset(run.at(t));
    } else {
      s = plan.update(run.at(t));
    }
    EXPECT_TRUE(s.light_on || !s.co2_open) << t;
    EXPECT_FALSE(s.quiet && s.light_on) << t;
  }
}

TEST(DayPlan, E261_day_end_is_stored_as_9_bytes_and_read_back) {
  using logic::day_plan::decode_end;
  using logic::day_plan::encode_end;
  for (const DayEnd e : {DayEnd{End::kReset, local(2027, 1, 14, 5, 30)},
                         DayEnd{End::kDayEnds, local(2038, 6, 1, 12, 0)}}) {
    const auto bytes = encode_end(e);
    DayEnd back;
    ASSERT_TRUE(decode_end(bytes.data(), bytes.size(), back));
    EXPECT_EQ(back.kind, e.kind);
    EXPECT_EQ(back.at, e.at);
  }
  // E9: a wrong length or an unknown kind counts as not stored.
  auto bytes = encode_end(DayEnd{End::kReset, 1000});
  DayEnd back;
  EXPECT_FALSE(decode_end(bytes.data(), bytes.size() - 1, back));
  EXPECT_FALSE(decode_end(nullptr, bytes.size(), back));
  for (const std::uint8_t kind : {0, 3, 255}) {
    bytes[8] = kind;
    EXPECT_FALSE(decode_end(bytes.data(), bytes.size(), back)) << int{kind};
  }
}

// --- FW-S59: the bounds of the light period and the CO2 duration

TEST(DayPlan, FW_S59_co2_duration_from_0_up_to_the_light_period) {
  TestStore store;
  DayPlan plan(berlin(), store);
  ASSERT_EQ(plan.settings().light_seconds, 8 * kHour);
  // −1 h and, with 8 h of light, 8.1 h are rejected, the old value stays.
  EXPECT_EQ(plan.set_durations(Durations{std::nullopt, -1 * kHour}), Bound::kCo2Min);
  EXPECT_EQ(plan.settings().co2_seconds, 7 * kHour);
  EXPECT_EQ(plan.set_durations(Durations{std::nullopt, 8 * kHour + 6 * kMinute}),
            Bound::kCo2MaxLight);
  EXPECT_EQ(plan.settings().co2_seconds, 7 * kHour);
  // 0 h and 8 h are taken over.
  EXPECT_EQ(plan.set_durations(Durations{std::nullopt, 0}), Bound::kNone);
  EXPECT_EQ(plan.settings().co2_seconds, 0);
  EXPECT_EQ(plan.set_durations(Durations{std::nullopt, 8 * kHour}), Bound::kNone);
  EXPECT_EQ(plan.settings().co2_seconds, 8 * kHour);
  EXPECT_EQ(plan.settings().light_seconds, 8 * kHour);
}

TEST(DayPlan, FW_S59_light_period_from_4_to_12_h) {
  TestStore store;
  DayPlan plan(berlin(), store);
  EXPECT_EQ(plan.set_durations(Durations{static_cast<std::int64_t>(3.9 * kHour), std::nullopt}),
            Bound::kLightMin);
  EXPECT_EQ(plan.set_durations(Durations{13 * kHour, std::nullopt}), Bound::kLightMax);
  EXPECT_EQ(plan.settings().light_seconds, 8 * kHour);
  EXPECT_EQ(plan.set_durations(Durations{4 * kHour, std::nullopt}), Bound::kNone);
  EXPECT_EQ(plan.settings().light_seconds, 4 * kHour);
  EXPECT_EQ(plan.set_durations(Durations{12 * kHour, std::nullopt}), Bound::kNone);
  EXPECT_EQ(plan.settings().light_seconds, 12 * kHour);
}

TEST(DayPlan, FW_S59_light_and_co2_that_arrive_together_are_checked_as_a_pair) {
  TestStore store;
  DayPlan plan(berlin(), store);
  // 10 h of light with 9 h of CO2: within the new light period, taken over
  // although 9 h is above the old 8 h.
  EXPECT_EQ(plan.set_durations(Durations{10 * kHour, 9 * kHour}), Bound::kNone);
  EXPECT_EQ(plan.settings().light_seconds, 10 * kHour);
  EXPECT_EQ(plan.settings().co2_seconds, 9 * kHour);
  // 6 h of light with 7 h of CO2: rejected, both old values stay.
  EXPECT_EQ(plan.set_durations(Durations{6 * kHour, 7 * kHour}), Bound::kCo2MaxLight);
  EXPECT_EQ(plan.settings().light_seconds, 10 * kHour);
  EXPECT_EQ(plan.settings().co2_seconds, 9 * kHour);
  // A light period outside its bounds rejects the pair too.
  EXPECT_EQ(plan.set_durations(Durations{3 * kHour, 2 * kHour}), Bound::kLightMin);
  EXPECT_EQ(plan.settings().light_seconds, 10 * kHour);
  EXPECT_EQ(plan.settings().co2_seconds, 9 * kHour);
}

TEST(DayPlan, FW_S59_light_later_set_shorter_than_the_co2_duration_ends_the_co2_with_the_light) {
  TestStore store;
  DayPlan plan(berlin(), store);
  // CO2 7 h, then the light alone set to 6 h: taken over.
  EXPECT_EQ(plan.set_durations(Durations{6 * kHour, std::nullopt}), Bound::kNone);
  EXPECT_EQ(plan.settings().co2_seconds, 7 * kHour);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  const State s = plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  EXPECT_EQ(s.co2_until_uptime_us,
            static_cast<std::uint64_t>(local(2027, 1, 14, 13, 0) - run.started) * kUs);
  for (UtcSeconds t = local(2027, 1, 14, 7, 0); t < local(2027, 1, 14, 15, 0); t += kMinute) {
    const State u = plan.update(run.at(t));
    EXPECT_EQ(u.light_on, t < local(2027, 1, 14, 13, 0)) << t;
    EXPECT_EQ(u.co2_open, t < local(2027, 1, 14, 13, 0)) << t;
  }
}

TEST(DayPlan, FW_S59_FW_O07_light_set_shorter_ends_the_co2_with_the_light_by_the_own_clock) {
  // The same without a valid time: the control loop gets the end of the
  // light as the end of the CO2 time, not 7 h from the day start.
  TestStore store;
  DayPlan plan(berlin(), store);
  ASSERT_EQ(plan.set_durations(Durations{6 * kHour, std::nullopt}), Bound::kNone);
  TestRun run{local(2027, 1, 14, 5, 0)};
  run.time_valid = false;
  plan.start();
  const State s = plan.signal(run.at(local(2027, 1, 14, 7, 0)));
  EXPECT_EQ(s.events.started, Start::kSignal);
  EXPECT_EQ(s.co2_until_uptime_us,
            static_cast<std::uint64_t>(local(2027, 1, 14, 13, 0) - run.started) * kUs);
  for (UtcSeconds t = local(2027, 1, 14, 7, 0); t < local(2027, 1, 14, 15, 0); t += kMinute) {
    const State u = plan.update(run.at(t));
    EXPECT_EQ(u.light_on, t < local(2027, 1, 14, 13, 0)) << t;
    EXPECT_EQ(u.co2_open, t < local(2027, 1, 14, 13, 0)) << t;
    if (u.co2_open) {
      EXPECT_EQ(u.co2_until_uptime_us,
                static_cast<std::uint64_t>(local(2027, 1, 14, 13, 0) - run.started) * kUs)
          << t;
    }
  }
}

TEST(DayPlan, FW_O03_reset_in_the_second_of_the_fallback_time_does_not_start_the_day_again) {
  TestStore store;
  DayPlan plan(berlin(), store);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  EXPECT_EQ(plan.update(run.at(local(2027, 1, 14, 9, 59))).events.started, Start::kNone);
  const State r = plan.reset(run.at(local(2027, 1, 14, 10, 0)));
  EXPECT_EQ(r.events.started, Start::kFallback);
  EXPECT_EQ(r.events.ended, End::kReset);
  EXPECT_FALSE(r.light_on);
  for (UtcSeconds t = local(2027, 1, 14, 10, 0) + 1; t < local(2027, 1, 14, 10, 5); ++t) {
    const State s = plan.update(run.at(t));
    EXPECT_EQ(s.events.started, Start::kNone) << t;
    EXPECT_FALSE(s.light_on) << t;
  }
}

TEST(DayPlan, FW_S59_co2_duration_0_h_keeps_the_valve_closed) {
  TestStore store;
  DayPlan plan(berlin(), store);
  ASSERT_EQ(plan.set_durations(Durations{std::nullopt, 0}), Bound::kNone);
  const TestRun run{local(2027, 1, 14, 5, 0)};
  plan.start();
  for (UtcSeconds t = local(2027, 1, 14, 7, 0); t < local(2027, 1, 14, 16, 0); t += kMinute) {
    const State s = t == local(2027, 1, 14, 7, 0) ? plan.signal(run.at(t)) : plan.update(run.at(t));
    EXPECT_FALSE(s.co2_open) << t;
    EXPECT_EQ(s.light_on, t < local(2027, 1, 14, 15, 0)) << t;
  }
}
