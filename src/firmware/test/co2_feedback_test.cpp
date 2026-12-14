// Unit tests of the check of the CO2 feedback alone (FW-S29, E267). The
// times are written out from FW-S29 (approx. 2 s), not taken from
// co2_feedback.h. The check in the control loop, with the locks and the main
// switch, is in main_switch_test.cpp.
#include <gtest/gtest.h>

#include <cstdint>

#include "logic/co2_feedback.h"

using logic::co2_feedback::Co2Feedback;
using logic::co2_feedback::Events;
using logic::co2_feedback::Inputs;

namespace {

// FW-S06: one cycle every approx. 250 ms.
constexpr std::uint64_t kCycle = 250'000;

Inputs reading(std::uint64_t now_us, bool should_be_open, bool gpa6_high) {
  Inputs in;
  in.now_us = now_us;
  in.check_runs = true;
  in.should_be_open = should_be_open;
  in.gpa6_high = gpa6_high;
  return in;
}

Inputs pause(std::uint64_t now_us) {
  Inputs in;
  in.now_us = now_us;
  return in;
}

// The events of a run of cycles with the same reading, from `from` for
// `us`, summed up.
struct Sum {
  int unpowered_raised = 0;
  int unpowered_ended = 0;
  int energized = 0;
  std::uint64_t first_event_us = 0;
};

Sum run(Co2Feedback& f, std::uint64_t from, std::uint64_t us, bool should_be_open,
        bool gpa6_high) {
  Sum s;
  for (std::uint64_t t = from; t < from + us; t += kCycle) {
    const Events ev = f.update(reading(t, should_be_open, gpa6_high));
    if (ev.any() && s.first_event_us == 0) s.first_event_us = t;
    s.unpowered_raised += ev.unpowered_raised ? 1 : 0;
    s.unpowered_ended += ev.unpowered_ended ? 1 : 0;
    s.energized += ev.energized ? 1 : 0;
  }
  return s;
}

}  // namespace

TEST(Co2Feedback, FW_S29_open_and_low_is_as_it_should_be) {
  Co2Feedback f;
  const Sum s = run(f, 0, 20'000'000, /*should_be_open=*/true, /*gpa6_high=*/false);
  EXPECT_EQ(s.unpowered_raised + s.energized, 0);
}

TEST(Co2Feedback, FW_S29_closed_and_high_is_as_it_should_be) {
  Co2Feedback f;
  const Sum s = run(f, 0, 20'000'000, false, true);
  EXPECT_EQ(s.unpowered_raised + s.energized, 0);
}

TEST(Co2Feedback, FW_S29_open_and_high_gives_the_warning_unpowered_after_approx_2_s) {
  Co2Feedback f;
  const Sum s = run(f, 0, 20'000'000, true, true);
  EXPECT_EQ(s.unpowered_raised, 1);  // once while it lasts
  EXPECT_EQ(s.energized, 0);
  EXPECT_GE(s.first_event_us, 2'000'000u);
  EXPECT_LE(s.first_event_us, 2'250'000u);
}

TEST(Co2Feedback, FW_S29_closed_and_low_gives_the_alarm_energized_after_approx_2_s) {
  Co2Feedback f;
  const Sum s = run(f, 0, 20'000'000, false, false);
  EXPECT_EQ(s.energized, 1);
  EXPECT_EQ(s.unpowered_raised, 0);
  EXPECT_GE(s.first_event_us, 2'000'000u);
  EXPECT_LE(s.first_event_us, 2'250'000u);
}

TEST(Co2Feedback, FW_S29_a_mismatch_of_1_5_s_gives_nothing) {
  for (const bool open : {true, false}) {
    Co2Feedback f;
    Sum s = run(f, 0, 1'500'000, open, open);
    // Then it matches again.
    const Sum after = run(f, 1'500'000, 20'000'000, open, !open);
    EXPECT_EQ(s.unpowered_raised + s.energized + after.unpowered_raised + after.energized, 0)
        << open;
  }
}

TEST(Co2Feedback, FW_S29_E267_a_pause_of_the_check_starts_the_2_s_again) {
  for (const bool open : {true, false}) {
    Co2Feedback f;
    // 1.5 s of mismatch, one cycle paused (main switch not on, or a reading
    // that cannot be used), 1.5 s of mismatch: never 2 s without a break.
    Sum s = run(f, 0, 1'500'000, open, open);
    EXPECT_FALSE(f.update(pause(1'500'000)).any());
    const Sum again = run(f, 1'750'000, 1'500'000, open, open);
    EXPECT_EQ(s.unpowered_raised + s.energized + again.unpowered_raised + again.energized, 0)
        << open;
    // Counted from the end of the pause, it comes after approx. 2 s.
    const Sum later = run(f, 3'250'000, 1'000'000, open, open);
    EXPECT_EQ(later.unpowered_raised + later.energized, 1) << open;
    EXPECT_GE(later.first_event_us, 1'750'000u + 2'000'000u) << open;
  }
}

TEST(Co2Feedback, FW_S29_a_match_in_between_starts_the_2_s_again) {
  Co2Feedback f;
  run(f, 0, 1'500'000, false, false);
  EXPECT_FALSE(f.update(reading(1'500'000, false, true)).any());
  const Sum again = run(f, 1'750'000, 1'500'000, false, false);
  EXPECT_EQ(again.energized, 0);
}

TEST(Co2Feedback, FW_S29_E267_unpowered_warns_once_while_it_lasts_and_again_after_it_ended) {
  Co2Feedback f;
  Sum s = run(f, 0, 30'000'000, true, true);
  EXPECT_EQ(s.unpowered_raised, 1);
  const Events end = f.update(reading(30'000'000, true, false));
  EXPECT_TRUE(end.unpowered_ended);
  // A new mismatch is a new warning.
  s = run(f, 30'250'000, 5'000'000, true, true);
  EXPECT_EQ(s.unpowered_raised, 1);
  // A pause ends it too.
  EXPECT_TRUE(f.update(pause(35'250'000)).unpowered_ended);
}

TEST(Co2Feedback, FW_S29_an_unpowered_that_never_warned_gives_no_end) {
  Co2Feedback f;
  run(f, 0, 1'500'000, true, true);
  EXPECT_FALSE(f.update(reading(1'500'000, true, false)).unpowered_ended);
}

TEST(Co2Feedback, FW_S29_the_other_mismatch_starts_the_2_s_again) {
  // The target changes from open to closed with GPA6 High, then GPA6 goes
  // Low: unpowered for 1.5 s, then energized for 1.5 s, nothing.
  Co2Feedback f;
  const Sum a = run(f, 0, 1'500'000, true, true);
  const Sum b = run(f, 1'500'000, 1'500'000, false, false);
  EXPECT_EQ(a.unpowered_raised + b.energized, 0);
}

TEST(Co2Feedback, FW_S29_the_check_paused_gives_nothing_whatever_gpa6_shows) {
  Co2Feedback f;
  for (std::uint64_t t = 0; t < 20'000'000; t += kCycle) {
    Inputs in = pause(t);
    in.should_be_open = false;
    in.gpa6_high = false;  // e.g. +12V_SW falling slowly
    EXPECT_FALSE(f.update(in).any()) << t;
  }
}
