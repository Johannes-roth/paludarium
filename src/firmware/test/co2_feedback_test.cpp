// Unit tests of the feedback of the CO2 switch (FW-S29) and of its locks
// "until Re-enable" (FW-S57), against a simulated NVS. The values are written
// out from the rows FW-S29 and FW-S57 and from G48 of the connection table,
// not taken from co2_feedback.h. The same rule in the control loop, with a
// simulated circuit, is in main_switch_test.cpp.
#include <gtest/gtest.h>

#include <cstdint>
#include <optional>

#include "logic/co2_feedback.h"
#include "logic/locks.h"

using logic::co2_feedback::Co2Feedback;
using logic::co2_feedback::Inputs;
using logic::co2_feedback::Output;
using logic::locks::kCo2Feedback;
using logic::locks::kMainSwitchAfterCo2;
using logic::locks::Locks;

namespace {

// FW-S29: a mismatch counts after approx. 2 s without a break; 1.5 s gives
// nothing.
constexpr std::uint64_t kTwoSeconds = 2'000'000;
constexpr std::uint64_t kOneAndAHalfSeconds = 1'500'000;
// FW-S06: one loop cycle every approx. 250 ms.
constexpr std::uint64_t kCycleUs = 250'000;

// FW-S57: a simulated NVS.
class TestStore final : public logic::locks::Store {
 public:
  bool load(std::uint16_t& bits) override {
    if (!stored) return false;
    bits = *stored;
    return true;
  }
  bool save(std::uint16_t bits) override {
    ++saves;
    if (!works) return false;
    stored = bits;
    return true;
  }
  std::optional<std::uint16_t> stored;
  bool works = true;
  int saves = 0;
};

// What a run of cycles did, collected.
struct Seen {
  int unpowered = 0;
  int energized = 0;
  int waits = 0;
  int main_switch_locked = 0;
  // The first time the main switch was kept off, if at all.
  std::optional<std::uint64_t> off_at;
};

struct Rig {
  Rig() { locks.start(); }
  TestStore store;
  Locks locks{store};
  Co2Feedback feedback{locks};
  std::uint64_t now = 0;
  Seen seen;

  // One cycle with the main switch on (check_runs), the target and GPA6.
  Output cycle(bool should_be_open, bool gpa6_high, bool within_co2_time,
               bool check_runs = true) {
    Inputs in;
    in.now_us = now;
    in.check_runs = check_runs;
    in.should_be_open = should_be_open;
    in.gpa6_high = gpa6_high;
    in.within_co2_time = within_co2_time;
    const Output out = feedback.update(in);
    seen.unpowered += out.events.unpowered ? 1 : 0;
    seen.energized += out.events.energized ? 1 : 0;
    seen.waits += out.events.waits_for_co2_end ? 1 : 0;
    seen.main_switch_locked += out.events.main_switch_locked ? 1 : 0;
    if (out.main_switch_off && !seen.off_at) seen.off_at = now;
    now += kCycleUs;
    return out;
  }
  // Cycles with the same inputs for `us`, from now on.
  void run(std::uint64_t us, bool should_be_open, bool gpa6_high, bool within_co2_time,
           bool check_runs = true) {
    const std::uint64_t until = now + us;
    while (now < until) cycle(should_be_open, gpa6_high, within_co2_time, check_runs);
  }
};

}  // namespace

// --- FW-S29: the four combinations of target and GPA6 ----------------------

TEST(Co2Feedback, FW_S29_open_and_energized_gives_nothing_inside_and_outside_the_co2_time) {
  for (const bool within : {true, false}) {
    Rig r;
    r.run(10 * kTwoSeconds, /*open=*/true, /*gpa6_high=*/false, within);
    EXPECT_EQ(r.seen.unpowered + r.seen.energized, 0) << within;
    EXPECT_FALSE(r.seen.off_at) << within;
    EXPECT_EQ(r.locks.bits(), 0) << within;
  }
}

TEST(Co2Feedback, FW_S29_closed_and_unpowered_gives_nothing_inside_and_outside_the_co2_time) {
  for (const bool within : {true, false}) {
    Rig r;
    r.run(10 * kTwoSeconds, /*open=*/false, /*gpa6_high=*/true, within);
    EXPECT_EQ(r.seen.unpowered + r.seen.energized, 0) << within;
    EXPECT_FALSE(r.seen.off_at) << within;
    EXPECT_EQ(r.locks.bits(), 0) << within;
  }
}

TEST(Co2Feedback, FW_S29_open_and_unpowered_gives_the_warning_and_locks_co2_inside_and_outside) {
  for (const bool within : {true, false}) {
    Rig r;
    // Still nothing just before approx. 2 s.
    r.run(kTwoSeconds - kCycleUs, /*open=*/true, /*gpa6_high=*/true, within);
    EXPECT_EQ(r.seen.unpowered, 0) << within;
    EXPECT_FALSE(r.locks.held(kCo2Feedback)) << within;
    r.run(kTwoSeconds, true, true, within);
    // The warning once, CO2 locked, the main switch stays on (E197).
    EXPECT_EQ(r.seen.unpowered, 1) << within;
    EXPECT_EQ(r.seen.energized, 0) << within;
    EXPECT_TRUE(r.locks.held(kCo2Feedback)) << within;
    EXPECT_FALSE(r.locks.held(kMainSwitchAfterCo2)) << within;
    EXPECT_FALSE(r.seen.off_at) << within;
  }
}

TEST(Co2Feedback, FW_S29_closed_and_energized_outside_the_co2_time_opens_the_main_switch_at_once) {
  Rig r;
  r.run(kTwoSeconds - kCycleUs, /*open=*/false, /*gpa6_high=*/false, /*within=*/false);
  EXPECT_EQ(r.seen.energized, 0);
  EXPECT_FALSE(r.seen.off_at);
  const std::uint64_t start = 0;
  r.run(kTwoSeconds, false, false, false);
  // The alarm, CO2 locked, the main switch off and locked after approx. 2 s.
  EXPECT_EQ(r.seen.energized, 1);
  EXPECT_EQ(r.seen.waits, 0);
  ASSERT_TRUE(r.seen.off_at);
  EXPECT_EQ(*r.seen.off_at, start + kTwoSeconds);
  EXPECT_TRUE(r.locks.held(kCo2Feedback));
  EXPECT_TRUE(r.locks.held(kMainSwitchAfterCo2));
  EXPECT_EQ(r.seen.main_switch_locked, 1);
}

TEST(Co2Feedback, FW_S29_closed_and_energized_within_the_co2_time_opens_the_main_switch_at_its_end) {
  Rig r;
  // The cycles 0 to 2 s, the last one at 2 s.
  r.run(kTwoSeconds + kCycleUs, /*open=*/false, /*gpa6_high=*/false, /*within=*/true);
  // The alarm and the CO2 lock at once, the main switch stays on.
  EXPECT_EQ(r.seen.energized, 1);
  EXPECT_EQ(r.seen.waits, 1);
  EXPECT_TRUE(r.locks.held(kCo2Feedback));
  EXPECT_FALSE(r.locks.held(kMainSwitchAfterCo2));
  r.run(60 * kTwoSeconds, false, false, true);
  EXPECT_FALSE(r.seen.off_at);
  EXPECT_EQ(r.seen.energized, 1);
  // The CO2 time ends, GPA6 still shows "energized": off in this cycle.
  const std::uint64_t end = r.now;
  r.cycle(false, false, /*within=*/false);
  ASSERT_TRUE(r.seen.off_at);
  EXPECT_EQ(*r.seen.off_at, end);
  EXPECT_TRUE(r.locks.held(kMainSwitchAfterCo2));
  EXPECT_EQ(r.seen.main_switch_locked, 1);
}

TEST(Co2Feedback, FW_S29_within_the_co2_time_main_switch_stays_on_if_unpowered_again_at_its_end) {
  Rig r;
  r.run(kTwoSeconds + kCycleUs, /*open=*/false, /*gpa6_high=*/false, /*within=*/true);
  ASSERT_EQ(r.seen.energized, 1);
  // GPA6 shows "unpowered" again before the end: nothing more at the end.
  r.run(kTwoSeconds, false, true, true);
  r.run(10 * kTwoSeconds, false, true, false);
  EXPECT_FALSE(r.seen.off_at);
  EXPECT_FALSE(r.locks.held(kMainSwitchAfterCo2));
  // CO2 stays locked until "Re-enable".
  EXPECT_TRUE(r.locks.held(kCo2Feedback));
}

// --- FW-S29: approx. 2 s without a break -----------------------------------

TEST(Co2Feedback, FW_S29_a_mismatch_of_1_5_s_gives_nothing) {
  for (const bool open : {true, false}) {
    for (const bool within : {true, false}) {
      Rig r;
      // Mismatches of 1.5 s, each followed by a match: they never add up.
      for (int i = 0; i < 10; ++i) {
        r.run(kOneAndAHalfSeconds, open, /*gpa6_high=*/open, within);
        r.cycle(open, /*gpa6_high=*/!open, within);
      }
      EXPECT_EQ(r.seen.unpowered + r.seen.energized, 0) << open << within;
      EXPECT_FALSE(r.seen.off_at) << open << within;
      EXPECT_EQ(r.locks.bits(), 0) << open << within;
    }
  }
}

TEST(Co2Feedback, FW_S29_a_pause_of_the_check_is_a_break) {
  // FW-S14: while the main switch is not on the check pauses; a mismatch
  // before and after it does not add up.
  Rig r;
  for (int i = 0; i < 10; ++i) {
    r.run(kOneAndAHalfSeconds, /*open=*/false, /*gpa6_high=*/false, /*within=*/false);
    r.cycle(false, false, false, /*check_runs=*/false);
  }
  EXPECT_EQ(r.seen.energized, 0);
  EXPECT_FALSE(r.seen.off_at);
}

TEST(Co2Feedback, FW_S29_paused_check_gives_nothing_whatever_gpa6_shows) {
  // FW-S14, FW-S29: GPB3 removed while the valve should be closed and
  // +12V_SW falls slowly: GPA6 Low, but the check does not run.
  Rig r;
  r.run(30 * kTwoSeconds, /*open=*/false, /*gpa6_high=*/false, /*within=*/false,
        /*check_runs=*/false);
  r.run(30 * kTwoSeconds, /*open=*/true, /*gpa6_high=*/true, /*within=*/true,
        /*check_runs=*/false);
  EXPECT_EQ(r.seen.unpowered + r.seen.energized, 0);
  EXPECT_FALSE(r.seen.off_at);
  EXPECT_EQ(r.locks.bits(), 0);
}

TEST(Co2Feedback, FW_S29_check_runs_while_co2_is_locked) {
  // After "unpowered" CO2 is locked and the valve should be closed: a
  // shorted switch afterwards still gives the alarm and opens the main
  // switch.
  Rig r;
  r.run(kTwoSeconds + kCycleUs, /*open=*/true, /*gpa6_high=*/true, /*within=*/true);
  ASSERT_TRUE(r.locks.held(kCo2Feedback));
  r.run(kTwoSeconds + kCycleUs, /*open=*/false, /*gpa6_high=*/false, /*within=*/false);
  EXPECT_EQ(r.seen.energized, 1);
  EXPECT_TRUE(r.seen.off_at);
  EXPECT_TRUE(r.locks.held(kMainSwitchAfterCo2));
}

TEST(Co2Feedback, FW_S29_change_from_one_mismatch_to_the_other_counts_again) {
  // "Unpowered" for 1.5 s, then the target closes and GPA6 shows
  // "energized": the 2 s start again.
  Rig r;
  r.run(kOneAndAHalfSeconds, /*open=*/true, /*gpa6_high=*/true, /*within=*/false);
  r.run(kOneAndAHalfSeconds, /*open=*/false, /*gpa6_high=*/false, /*within=*/false);
  EXPECT_EQ(r.seen.unpowered + r.seen.energized, 0);
  EXPECT_FALSE(r.seen.off_at);
}

TEST(Co2Feedback, FW_S29_constant_matches_the_row) {
  EXPECT_EQ(logic::co2_feedback::kMismatchUs, kTwoSeconds);
}

// --- FW-S57: the locks of FW-S29 until "Re-enable" -------------------------

TEST(Locks, FW_S57_locks_survive_a_restart_and_go_only_with_reenable) {
  TestStore store;
  {
    Locks locks(store);
    EXPECT_EQ(locks.start(), 0);
    locks.lock(kCo2Feedback | kMainSwitchAfterCo2);
    EXPECT_TRUE(locks.held(kMainSwitchAfterCo2));
    // Stored only by save_pending(), once.
    EXPECT_EQ(store.saves, 0);
    EXPECT_EQ(locks.save_pending(), std::optional<bool>(true));
    EXPECT_EQ(locks.save_pending(), std::nullopt);
    EXPECT_EQ(store.saves, 1);
  }
  // Several restarts: the locks hold from the start on.
  for (int restart = 0; restart < 3; ++restart) {
    Locks locks(store);
    EXPECT_EQ(locks.start(), kCo2Feedback | kMainSwitchAfterCo2);
    EXPECT_TRUE(locks.held(kCo2Feedback));
    EXPECT_TRUE(locks.held(kMainSwitchAfterCo2));
  }
  {
    Locks locks(store);
    locks.start();
    const auto r = locks.reenable();
    EXPECT_EQ(r.lifted, kCo2Feedback | kMainSwitchAfterCo2);
    EXPECT_TRUE(r.save_ok);
    EXPECT_EQ(locks.bits(), 0);
  }
  Locks after(store);
  EXPECT_EQ(after.start(), 0);
}

TEST(Locks, FW_S57_reenable_without_a_lock_changes_nothing) {
  TestStore store;
  Locks locks(store);
  locks.start();
  EXPECT_EQ(locks.reenable().lifted, 0);
  EXPECT_EQ(store.saves, 0);
}

TEST(Locks, FW_S57_a_failed_store_keeps_the_lock_in_this_run) {
  TestStore store;
  store.works = false;
  Locks locks(store);
  locks.start();
  locks.lock(kMainSwitchAfterCo2);
  EXPECT_EQ(locks.save_pending(), std::optional<bool>(false));
  EXPECT_TRUE(locks.held(kMainSwitchAfterCo2));
}

TEST(Locks, FW_S57_reenable_that_cannot_be_stored_holds_again_after_a_restart) {
  TestStore store;
  {
    Locks locks(store);
    locks.start();
    locks.lock(kMainSwitchAfterCo2);
    ASSERT_EQ(locks.save_pending(), std::optional<bool>(true));
    store.works = false;
    const auto r = locks.reenable();
    EXPECT_EQ(r.lifted, kMainSwitchAfterCo2);
    EXPECT_FALSE(r.save_ok);
  }
  Locks locks(store);
  EXPECT_TRUE(locks.start() & kMainSwitchAfterCo2);
}

TEST(Locks, FW_S57_a_stored_bit_this_firmware_does_not_know_stays) {
  // A lock of a later firmware (e.g. after a rollback): kept, not lifted by
  // the "Re-enable" of the locks of FW-S29.
  constexpr std::uint16_t kUnknown = 1u << 9;
  TestStore store;
  store.stored = kUnknown | kCo2Feedback;
  Locks locks(store);
  EXPECT_EQ(locks.start(), kUnknown | kCo2Feedback);
  EXPECT_EQ(locks.reenable().lifted, kCo2Feedback);
  EXPECT_EQ(store.stored, std::optional<std::uint16_t>(kUnknown));
}
