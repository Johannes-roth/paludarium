// Unit tests of "Re-enable" alone (FW-S12, E269): the pattern on GPB7 and
// the page. The values are written out from FW-S12 and WD-08, not taken from
// re_enable.h. The pattern in the control loop and against a simulated
// watchdog is in main_switch_test.cpp.
#include <gtest/gtest.h>

#include <cstdint>

#include "logic/matrix_frame.h"
#include "logic/re_enable.h"

using logic::re_enable::ReEnable;
using logic::re_enable::Source;

namespace {

// FW-S06: one cycle every approx. 250 ms.
constexpr std::uint64_t kCycle = 250'000;

// The length of the High on GPB7 when gpb7() is called once per cycle
// from `start`, or 0 when it never goes High.
std::uint64_t high_length(ReEnable& re, std::uint64_t start) {
  std::uint64_t from = 0;
  bool high = false;
  for (std::uint64_t t = start; t < start + 20 * 1'000'000; t += kCycle) {
    const bool level = re.gpb7(t);
    if (level && !high) from = t;
    if (!level && high) return t - from;
    high = level;
  }
  return 0;
}

}  // namespace

TEST(ReEnable, FW_S12_WD_08_high_for_a_time_in_the_middle_of_2_5_to_5_s_then_low) {
  ReEnable re;
  ASSERT_TRUE(re.press(Source::kDevice, /*page_is_shown=*/true).pattern);
  const std::uint64_t length = high_length(re, 1'000'000);
  EXPECT_GE(length, 3'500'000u);
  EXPECT_LE(length, 4'000'000u);
  EXPECT_FALSE(re.running());
}

TEST(ReEnable, FW_S12_with_cycles_that_do_not_fit_the_high_still_stays_within_wd_08) {
  // Cycles of approx. 300 ms (held up a little): still 2.5-5 s.
  ReEnable re;
  re.press(Source::kDevice, true);
  std::uint64_t from = 0;
  std::uint64_t length = 0;
  bool high = false;
  for (std::uint64_t t = 0; length == 0 && t < 20'000'000; t += 300'000) {
    const bool level = re.gpb7(t);
    if (level && !high) from = t;
    if (!level && high) length = t - from;
    high = level;
  }
  EXPECT_GE(length, 2'500'000u);
  EXPECT_LE(length, 5'000'000u);
}

TEST(ReEnable, FW_S12_from_the_web_app_never_the_pattern) {
  ReEnable re;
  EXPECT_FALSE(re.press(Source::kWebApp, true).pattern);
  EXPECT_FALSE(re.running());
  EXPECT_EQ(high_length(re, 0), 0u);
}

TEST(ReEnable, E269_without_the_page_a_press_does_nothing) {
  ReEnable re;
  const auto pressed = re.press(Source::kDevice, /*page_is_shown=*/false);
  EXPECT_FALSE(pressed.pattern);
  EXPECT_FALSE(pressed.lift_locks);
  EXPECT_EQ(high_length(re, 0), 0u);
}

TEST(ReEnable, FW_S12_a_second_press_while_the_pattern_runs_does_not_make_it_longer) {
  ReEnable re;
  re.press(Source::kDevice, true);
  std::uint64_t from = 0;
  std::uint64_t length = 0;
  bool high = false;
  for (std::uint64_t t = 0; length == 0 && t < 20'000'000; t += kCycle) {
    if (t == 2'000'000) {
      EXPECT_FALSE(re.press(Source::kDevice, true).pattern);
    }
    const bool level = re.gpb7(t);
    if (level && !high) from = t;
    if (!level && high) length = t - from;
    high = level;
  }
  EXPECT_GE(length, 3'500'000u);
  EXPECT_LE(length, 4'000'000u);
}

TEST(ReEnable, FW_S12_FW_S57_a_press_on_the_page_lifts_the_locks_even_while_the_pattern_runs) {
  ReEnable re;
  EXPECT_TRUE(re.press(Source::kDevice, true).lift_locks);
  EXPECT_TRUE(re.press(Source::kDevice, true).lift_locks);
}

TEST(ReEnable, E269_page_shown_while_the_alarm_of_fw_s11_or_a_lock_stands) {
  EXPECT_FALSE(logic::re_enable::page_shown(false, false));
  EXPECT_TRUE(logic::re_enable::page_shown(true, false));
  EXPECT_TRUE(logic::re_enable::page_shown(false, true));
}

TEST(ReEnable, E269_the_page_names_one_cause_fw_s11_first_then_the_main_switch_then_co2) {
  using logic::re_enable::Page;
  using logic::re_enable::page_of;
  EXPECT_EQ(page_of(false, false, false, false), Page::kNone);
  EXPECT_EQ(page_of(true, false, false, false), Page::kWatchdog);
  EXPECT_EQ(page_of(true, false, true, true), Page::kWatchdog);
  EXPECT_EQ(page_of(false, false, true, false), Page::kMainSwitchLocked);
  EXPECT_EQ(page_of(false, false, true, true), Page::kMainSwitchLocked);
  EXPECT_EQ(page_of(false, false, false, true), Page::kCo2ValveLocked);
}

TEST(ReEnable, E269_FW_S29_co2_energized_comes_after_fw_s11_before_the_other_locks) {
  using logic::re_enable::Page;
  using logic::re_enable::page_of;
  EXPECT_EQ(page_of(false, true, true, true), Page::kCo2Energized);
  EXPECT_EQ(page_of(true, true, true, true), Page::kWatchdog);
}

TEST(ReEnable, E269_each_cause_draws_its_own_text_and_none_draws_black) {
  using logic::re_enable::Page;
  const Page pages[] = {Page::kWatchdog, Page::kMainSwitchLocked, Page::kCo2ValveLocked,
                        Page::kCo2Energized};
  constexpr int kPages = 4;
  logic::matrix::Frame frames[kPages];
  for (int i = 0; i < kPages; ++i) logic::re_enable::draw_page(pages[i], frames[i]);
  for (int i = 0; i < kPages; ++i) {
    for (int j = i + 1; j < kPages; ++j) {
      int differ = 0;
      for (int y = 0; y < logic::matrix::kHeight; ++y) {
        for (int x = 0; x < logic::matrix::kWidth; ++x) {
          if (!(frames[i].get(x, y) == frames[j].get(x, y))) {
            ++differ;
            EXPECT_LT(y, 18) << i << j;  // only the cause differs, the button stays
          }
        }
      }
      EXPECT_GT(differ, 0) << i << j;
    }
  }
  logic::matrix::Frame frame;
  frame.fill({1, 2, 3});
  logic::re_enable::draw_page(Page::kNone, frame);
  for (int y = 0; y < logic::matrix::kHeight; ++y) {
    for (int x = 0; x < logic::matrix::kWidth; ++x) {
      EXPECT_TRUE(frame.get(x, y) == (logic::matrix::Rgb{0, 0, 0})) << x << "," << y;
    }
  }
}

class ReEnablePage : public ::testing::TestWithParam<logic::re_enable::Page> {};

INSTANTIATE_TEST_SUITE_P(EachCause, ReEnablePage,
                         ::testing::Values(logic::re_enable::Page::kWatchdog,
                                           logic::re_enable::Page::kMainSwitchLocked,
                                           logic::re_enable::Page::kCo2ValveLocked,
                                           logic::re_enable::Page::kCo2Energized));

TEST_P(ReEnablePage, E269_page_shows_the_cause_in_red_and_the_focused_button_in_white) {
  logic::matrix::Frame frame;
  frame.fill({1, 2, 3});
  logic::re_enable::draw_page(GetParam(), frame);
  int red = 0;
  int white = 0;
  int other = 0;
  for (int y = 0; y < logic::matrix::kHeight; ++y) {
    for (int x = 0; x < logic::matrix::kWidth; ++x) {
      const auto p = frame.get(x, y);
      if (p == logic::matrix::Rgb{255, 0, 0}) {
        ++red;
        EXPECT_LT(y, 18) << x;  // the cause above the button
      } else if (p == logic::matrix::Rgb{255, 255, 255}) {
        ++white;
        EXPECT_GE(y, 18) << x;  // the button and its focus frame below
      } else if (!(p == logic::matrix::Rgb{0, 0, 0})) {
        ++other;
      }
    }
  }
  EXPECT_GT(red, 0);
  EXPECT_GT(white, 0);
  EXPECT_EQ(other, 0);  // the rest is dark
}
