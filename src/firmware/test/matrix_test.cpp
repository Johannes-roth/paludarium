// Unit tests of the matrix logic: mapping to the library (FW-H05, drive as
// determined on the module), color depth and white balance (E228), the
// brightness (E232) and the test images of the display test.
#include <gtest/gtest.h>

#include <cstdint>
#include <set>
#include <utility>

#include "logic/matrix_frame.h"
#include "logic/matrix_power.h"
#include "logic/matrix_test_images.h"

using namespace logic::matrix;

// --- Mapping (data sheet houkem_p125_panel.md, "Pixel order and orientation")

TEST(MatrixMap, FW_H05_steps_run_from_the_middle_outward_and_back) {
  LibraryPos p;
  // y = 15 is step 0, the last bit shifted in: library pixel 31.
  ASSERT_TRUE(to_library(0, 15, p));
  EXPECT_EQ(p.x, 31);
  // y = 0, top edge, is step 15.
  ASSERT_TRUE(to_library(0, 0, p));
  EXPECT_EQ(p.x, 16);
  // y = 31, bottom edge, is step 16.
  ASSERT_TRUE(to_library(0, 31, p));
  EXPECT_EQ(p.x, 15);
  // y = 16 is step 31, the first bit shifted in: library pixel 0.
  ASSERT_TRUE(to_library(0, 16, p));
  EXPECT_EQ(p.x, 0);
}

TEST(MatrixMap, FW_H05_panel_x_is_the_row_of_the_row_driver) {
  LibraryPos p;
  ASSERT_TRUE(to_library(0, 5, p));
  EXPECT_EQ(p.y, 0);
  ASSERT_TRUE(to_library(63, 5, p));
  EXPECT_EQ(p.y, 63);
}

TEST(MatrixMap, FW_H05_every_pixel_has_its_own_place_in_the_upper_half) {
  std::set<std::pair<int, int>> seen;
  for (int x = 0; x < kWidth; ++x) {
    for (int y = 0; y < kHeight; ++y) {
      LibraryPos p;
      ASSERT_TRUE(to_library(x, y, p));
      EXPECT_GE(p.x, 0);
      EXPECT_LT(p.x, kLibraryWidth);
      EXPECT_GE(p.y, 0);
      EXPECT_LT(p.y, kLibraryHeight / 2);  // R2/G2/B2 are not connected
      seen.insert({p.x, p.y});
    }
  }
  EXPECT_EQ(seen.size(), static_cast<size_t>(kWidth * kHeight));
}

TEST(MatrixMap, FW_H05_pixel_outside_the_panel_has_no_place) {
  LibraryPos p;
  EXPECT_FALSE(to_library(-1, 0, p));
  EXPECT_FALSE(to_library(64, 0, p));
  EXPECT_FALSE(to_library(0, -1, p));
  EXPECT_FALSE(to_library(0, 32, p));
}

TEST(MatrixFrame, FW_H05_pixels_outside_are_ignored_and_read_black) {
  Frame f;
  f.fill(Rgb{1, 2, 3});
  f.set(64, 0, Rgb{9, 9, 9});
  f.set(-1, -1, Rgb{9, 9, 9});
  EXPECT_EQ(f.get(64, 0), (Rgb{0, 0, 0}));
  EXPECT_EQ(f.get(63, 31), (Rgb{1, 2, 3}));
}

// --- Color depth (E228) ---------------------------------------------------

TEST(MatrixDepth, E228_four_bits_give_full_weighting_above_200_hz) {
  EXPECT_EQ(kColorDepthBits, 4);
  EXPECT_GE(refresh_rate_hz(kColorDepthBits, 0), kMinRefreshHz);
  EXPECT_EQ(refresh_rate_hz(4, 0), 325);
  // Five bits would need transition bit 1 for 200 Hz.
  EXPECT_LT(refresh_rate_hz(5, 0), kMinRefreshHz);
}

TEST(MatrixDepth, E228_transition_bits_match_the_breadboard_at_10_mhz) {
  // Data sheet houkem_p125_panel.md: transition bit 4 at 8 bits, 2 at 6
  // bits, 0 at 4 bits.
  EXPECT_GE(refresh_rate_hz(8, 4), kMinRefreshHz);
  EXPECT_LT(refresh_rate_hz(8, 3), kMinRefreshHz);
  EXPECT_GE(refresh_rate_hz(6, 2), kMinRefreshHz);
  EXPECT_LT(refresh_rate_hz(6, 1), kMinRefreshHz);
}

TEST(MatrixDepth, E228_lit_share_rises_from_dark_to_full) {
  EXPECT_DOUBLE_EQ(lit_share(0, kColorDepthBits), 0.0);
  EXPECT_DOUBLE_EQ(lit_share(255, kColorDepthBits), 1.0);
  double previous = 0.0;
  for (int v = 0; v < 256; ++v) {
    const double s = lit_share(static_cast<std::uint8_t>(v), kColorDepthBits);
    EXPECT_GE(s, previous) << "value " << v;
    previous = s;
  }
}

TEST(MatrixDepth, E228_lit_share_gives_the_steps_of_the_library_at_4_bits) {
  // Worked out by hand from the CIE 1931 formula of buildBrightnessLUT(),
  // rounded to the nearest of 15 steps. 0, 17, 34 and 51 are the four black
  // steps of image 7 (led_matrix.md, "Breadboard test with DMA output").
  const std::pair<int, int> steps[] = {{0, 0},   {17, 0},   {34, 0},   {51, 0},  {68, 1},
                                       {128, 3}, {230, 12}, {254, 15}, {255, 15}};
  for (const auto& [value, step] : steps) {
    EXPECT_DOUBLE_EQ(lit_share(static_cast<std::uint8_t>(value), 4), step / 15.0) << "value " << value;
  }
}

TEST(MatrixDepth, E228_lit_share_is_a_whole_step_of_the_depth) {
  for (int v = 0; v < 256; ++v) {
    const double steps = lit_share(static_cast<std::uint8_t>(v), 4) * 15.0;
    EXPECT_NEAR(steps, static_cast<double>(static_cast<int>(steps + 0.5)), 1e-9);
  }
}

// --- White balance (E228) -------------------------------------------------

TEST(MatrixWhiteBalance, E228_red_is_weaker_than_green_and_blue) {
  EXPECT_LT(kWhiteBalance.r, kWhiteBalance.g);
  EXPECT_LT(kWhiteBalance.r, kWhiteBalance.b);
  const Rgb white = apply_white_balance(Rgb{255, 255, 255}, kWhiteBalance);
  EXPECT_EQ(white.r, kWhiteBalance.r);
  EXPECT_EQ(white.g, 255);
  EXPECT_EQ(white.b, 255);
}

TEST(MatrixWhiteBalance, E228_full_red_keeps_a_third_of_the_steps_at_4_bits) {
  // Plausibility, not the exact value (that is set by eye, #261): the
  // balance only tones red down, it must not make red elements black or
  // nearly black. Full red after the balance lights at least 5 of the 15
  // steps at 4 bits (#286).
  const Rgb red = apply_white_balance(Rgb{255, 0, 0}, kWhiteBalance);
  const double steps = lit_share(red.r, kColorDepthBits) * 15.0;
  EXPECT_GE(steps, 5.0 - 1e-9) << "kWhiteBalance.r = " << static_cast<int>(kWhiteBalance.r);
}

TEST(MatrixWhiteBalance, E228_black_stays_black_and_full_factor_changes_nothing) {
  EXPECT_EQ(apply_white_balance(Rgb{0, 0, 0}, kWhiteBalance), (Rgb{0, 0, 0}));
  const Rgb c{17, 128, 254};
  EXPECT_EQ(apply_white_balance(c, WhiteBalance{}), c);
}

// --- Brightness (E232) ---------------------------------------------------

TEST(MatrixBrightness, E232_brightness_gives_exactly_the_oe_clocks) {
  for (int c = 0; c <= kMaxOeClocks; ++c) {
    const int b = library_brightness(c);
    EXPECT_LE(b, 255);
    // As setBrightnessOE() of the library computes the window.
    EXPECT_EQ((kMaxOeClocks * b) / 255, c) << "clocks " << c;
  }
  EXPECT_EQ(library_brightness(-3), 0);
  EXPECT_EQ(library_brightness(kMaxOeClocks + 5), 255);
}

TEST(MatrixBrightness, E232_shorter_window_before_the_image_longer_after_it) {
  // A shorter window must be set before the image, or the new image would
  // run for a moment with the old, longer window (#266).
  EXPECT_EQ(oe_step(30, 12), OeStep::kBeforeImage);
  EXPECT_EQ(oe_step(2, 1), OeStep::kBeforeImage);
  EXPECT_EQ(oe_step(5, 0), OeStep::kBeforeImage);
  // A longer window only once the new image is on.
  EXPECT_EQ(oe_step(12, 30), OeStep::kAfterImage);
  // The first show() after start(): the library runs at brightness 0.
  EXPECT_EQ(oe_step(0, 1), OeStep::kAfterImage);
  EXPECT_EQ(oe_step(0, 0), OeStep::kNone);
  EXPECT_EQ(oe_step(17, 17), OeStep::kNone);
}

TEST(MatrixBrightness, E232_latch_blanking_1_2_and_4_gives_30_28_and_24_clocks) {
  // #263: 32 clocks per row minus the blanking at both ends.
  EXPECT_EQ(max_oe_clocks(kLatchBlanking), kMaxOeClocks);
  EXPECT_EQ(max_oe_clocks(1), 30);
  EXPECT_EQ(max_oe_clocks(2), 28);
  EXPECT_EQ(max_oe_clocks(4), 24);
}

TEST(MatrixBrightness, E232_brightness_gives_exactly_the_oe_clocks_at_every_test_blanking) {
  for (int blanking : {4, 2, 1}) {
    const int max_clocks = max_oe_clocks(blanking);
    for (int c = 0; c <= max_clocks; ++c) {
      const int b = library_brightness(c, max_clocks);
      EXPECT_LE(b, 255);
      // As setBrightnessOE() of the library computes the window.
      EXPECT_EQ((max_clocks * b) / 255, c) << "blanking " << blanking << " clocks " << c;
    }
    EXPECT_EQ(library_brightness(-3, max_clocks), 0);
    EXPECT_EQ(library_brightness(max_clocks + 5, max_clocks), 255);
  }
  EXPECT_EQ(library_brightness(5, 0), 0);
}

// --- Test images (the breadboard proof of FW-H05 shows them) ---------------

TEST(MatrixTestImages, FW_H05_breadboard_image_6_has_its_colored_corners_and_white_frame) {
  Frame f;
  ASSERT_TRUE(draw_test_image('6', f));
  EXPECT_EQ(f.get(3, 3), (Rgb{255, 0, 0}));      // top left red
  EXPECT_EQ(f.get(60, 3), (Rgb{0, 255, 0}));     // top right green
  EXPECT_EQ(f.get(3, 28), (Rgb{0, 0, 255}));     // bottom left blue
  EXPECT_EQ(f.get(60, 28), (Rgb{255, 255, 255}));  // bottom right white
  EXPECT_EQ(f.get(0, 10), (Rgb{255, 255, 255}));
  EXPECT_EQ(f.get(63, 10), (Rgb{255, 255, 255}));
  EXPECT_EQ(f.get(30, 0), (Rgb{255, 255, 255}));
  EXPECT_EQ(f.get(30, 31), (Rgb{255, 255, 255}));
  EXPECT_EQ(f.get(30, 15), (Rgb{0, 0, 0}));
}

TEST(MatrixTestImages, FW_H05_breadboard_image_7_has_four_ramps_from_dark_to_bright) {
  Frame f;
  ASSERT_TRUE(draw_test_image('7', f));
  EXPECT_EQ(f.get(0, 0), (Rgb{0, 0, 0}));
  EXPECT_EQ(f.get(63, 0), (Rgb{255, 255, 255}));
  EXPECT_EQ(f.get(63, 8), (Rgb{255, 0, 0}));
  EXPECT_EQ(f.get(63, 16), (Rgb{0, 255, 0}));
  EXPECT_EQ(f.get(63, 24), (Rgb{0, 0, 255}));
  for (int x = 1; x < kWidth; ++x) EXPECT_GE(f.get(x, 0).r, f.get(x - 1, 0).r);
}

TEST(MatrixTestImages, FW_H05_breadboard_running_line_is_one_line_and_unknown_key_changes_nothing) {
  Frame f;
  draw_running_line(5, f);
  int lit = 0;
  for (int x = 0; x < kWidth; ++x)
    for (int y = 0; y < kHeight; ++y) lit += f.get(x, y).r > 0;
  EXPECT_EQ(lit, kHeight);
  f.fill(Rgb{7, 7, 7});
  EXPECT_FALSE(draw_test_image('x', f));
  EXPECT_EQ(f.get(10, 10), (Rgb{7, 7, 7}));
}

// --- Images and depths for the fade test and the dim states (#269) -------

TEST(MatrixTestImages, E228_breadboard_ui_states_show_the_three_values_on_black) {
  Frame f;
  ASSERT_TRUE(draw_test_image('s', f));
  EXPECT_EQ(f.get(5, 5), (Rgb{255, 255, 255}));
  EXPECT_EQ(f.get(26, 5), (Rgb{194, 194, 194}));
  EXPECT_EQ(f.get(47, 5), (Rgb{122, 122, 122}));
  EXPECT_EQ(f.get(5, 0), (Rgb{0, 0, 0}));
  EXPECT_EQ(f.get(0, 5), (Rgb{0, 0, 0}));
  // The strokes are one pixel wide with a dark pixel between them.
  EXPECT_EQ(f.get(43, 18), (Rgb{122, 122, 122}));
  EXPECT_EQ(f.get(44, 18), (Rgb{0, 0, 0}));
  EXPECT_EQ(f.get(45, 18), (Rgb{122, 122, 122}));
  // No other value than the three and black.
  for (int x = 0; x < kWidth; ++x) {
    for (int y = 0; y < kHeight; ++y) {
      const Rgb c = f.get(x, y);
      EXPECT_TRUE(c.r == 0 || c.r == 255 || c.r == 194 || c.r == 122);
      EXPECT_EQ(c.r, c.g);
      EXPECT_EQ(c.r, c.b);
    }
  }
}

TEST(MatrixTestImages, E228_breadboard_fades_ramp_from_full_on_the_left_to_black_on_the_right) {
  Frame f;
  draw_fades(0, f);
  // White band rows 1-4, orange rows 11-14, blue rows 21-24.
  EXPECT_EQ(f.get(0, 1), (Rgb{255, 255, 255}));
  EXPECT_EQ(f.get(0, 11), (Rgb{255, 128, 0}));
  EXPECT_EQ(f.get(0, 21), (Rgb{0, 0, 255}));
  EXPECT_EQ(f.get(63, 1), (Rgb{0, 0, 0}));
  EXPECT_EQ(f.get(63, 11), (Rgb{0, 0, 0}));
  for (int x = 1; x < kWidth; ++x) {
    EXPECT_LE(f.get(x, 1).r, f.get(x - 1, 1).r);
    EXPECT_LE(f.get(x, 11).g, f.get(x - 1, 11).g);
  }
  // The gaps between the bands stay black.
  EXPECT_EQ(f.get(0, 0), (Rgb{0, 0, 0}));
  EXPECT_EQ(f.get(0, 9), (Rgb{0, 0, 0}));
}

TEST(MatrixTestImages, E228_breadboard_fades_hold_fade_out_in_2_s_and_stay_black) {
  Frame f;
  ASSERT_TRUE(draw_test_image('f', f));
  Frame start;
  draw_fades(0, start);
  for (int x = 0; x < kWidth; ++x)
    for (int y = 0; y < kHeight; ++y) EXPECT_EQ(f.get(x, y), start.get(x, y));
  EXPECT_EQ(f.get(40, 15), (Rgb{255, 128, 0}));  // orange, row in time
  draw_fades(kFadeHoldMs - 1, f);
  EXPECT_EQ(f.get(40, 15), (Rgb{255, 128, 0}));
  draw_fades(kFadeHoldMs + kFadeMs / 2, f);
  EXPECT_EQ(f.get(40, 15), (Rgb{128, 64, 0}));
  EXPECT_EQ(f.get(40, 5), (Rgb{128, 128, 128}));
  draw_fades(kFadeHoldMs + kFadeMs, f);
  EXPECT_EQ(f.get(40, 15), (Rgb{0, 0, 0}));
  EXPECT_EQ(f.get(40, 25), (Rgb{0, 0, 0}));
  // Never brighter on the way down.
  Rgb previous{255, 128, 0};
  for (std::uint32_t ms = kFadeHoldMs; ms <= kFadeHoldMs + kFadeMs; ms += 10) {
    draw_fades(ms, f);
    const Rgb c = f.get(40, 15);
    EXPECT_LE(c.r, previous.r);
    EXPECT_LE(c.g, previous.g);
    previous = c;
  }
  // Then it starts again full.
  draw_fades(2 * kFadeHoldMs + kFadeMs, f);
  EXPECT_EQ(f.get(40, 15), (Rgb{255, 128, 0}));
  // The ramp in space does not move.
  EXPECT_EQ(f.get(0, 11), (Rgb{255, 128, 0}));
}

TEST(MatrixDepth, E228_display_test_switches_between_4_6_and_8_bits) {
  EXPECT_EQ(next_test_depth_bits(4), 6);
  EXPECT_EQ(next_test_depth_bits(6), 8);
  EXPECT_EQ(next_test_depth_bits(8), 4);
  EXPECT_EQ(next_test_depth_bits(0), 4);
  EXPECT_EQ(next_test_depth_bits(12), 4);
  EXPECT_TRUE(is_test_depth_bits(kColorDepthBits));
  EXPECT_TRUE(is_test_depth_bits(6));
  EXPECT_TRUE(is_test_depth_bits(8));
  EXPECT_FALSE(is_test_depth_bits(0));
  EXPECT_FALSE(is_test_depth_bits(5));
  EXPECT_FALSE(is_test_depth_bits(10));
  EXPECT_FALSE(is_test_depth_bits(12));
  EXPECT_FALSE(is_test_depth_bits(-1));
}

TEST(MatrixDepth, E228_start_takes_a_depth_of_the_test_and_else_4_bits) {
  EXPECT_EQ(start_depth_bits(kColorDepthBits), kColorDepthBits);
  EXPECT_EQ(start_depth_bits(6), 6);
  EXPECT_EQ(start_depth_bits(8), 8);
  // Not offered by the test: E228's 4 bits, not the value cast to uint8_t.
  for (int bad : {-1, 0, 1, 3, 5, 7, 10, 12, 256, 260})
    EXPECT_EQ(start_depth_bits(bad), kColorDepthBits) << "requested " << bad;
}

TEST(MatrixBlanking, FW_H05_display_test_switches_between_1_2_and_4_clocks) {
  EXPECT_EQ(next_test_latch_blanking(1), 2);
  EXPECT_EQ(next_test_latch_blanking(2), 4);
  EXPECT_EQ(next_test_latch_blanking(4), 1);
  EXPECT_EQ(next_test_latch_blanking(0), 1);
  EXPECT_EQ(next_test_latch_blanking(8), 1);
  EXPECT_EQ(next_test_latch_blanking(3), 1);
  EXPECT_TRUE(is_test_latch_blanking(kLatchBlanking));
  EXPECT_TRUE(is_test_latch_blanking(2));
  EXPECT_TRUE(is_test_latch_blanking(1));
  EXPECT_TRUE(is_test_latch_blanking(4));
  EXPECT_FALSE(is_test_latch_blanking(0));
  EXPECT_FALSE(is_test_latch_blanking(3));
  EXPECT_FALSE(is_test_latch_blanking(8));
  EXPECT_FALSE(is_test_latch_blanking(-1));
}

TEST(MatrixBlanking, FW_H05_saved_blanking_survives_the_restart_in_the_display_test) {
  for (int b : {4, 2, 1}) EXPECT_EQ(decode_saved_latch_blanking(encode_saved_latch_blanking(b), true), b);
  EXPECT_EQ(encode_saved_latch_blanking(2), 0x5A1B0002u);
}

TEST(MatrixBlanking, FW_H05_invalid_saved_blanking_starts_with_1_clock) {
  EXPECT_EQ(kLatchBlanking, 1);  // E232
  // After power-on the memory holds anything.
  EXPECT_EQ(decode_saved_latch_blanking(0x00000000u, true), kLatchBlanking);
  EXPECT_EQ(decode_saved_latch_blanking(0xFFFFFFFFu, true), kLatchBlanking);
  EXPECT_EQ(decode_saved_latch_blanking(0x00000001u, true), kLatchBlanking);  // without mark
  EXPECT_EQ(decode_saved_latch_blanking(0x5A1D0001u, true), kLatchBlanking);  // mark of the depth
  EXPECT_EQ(decode_saved_latch_blanking(0x5A1B0000u, true), kLatchBlanking);
  EXPECT_EQ(decode_saved_latch_blanking(0x5A1B0003u, true), kLatchBlanking);
  EXPECT_EQ(decode_saved_latch_blanking(0x5A1B0101u, true), kLatchBlanking);  // stray bit
}

TEST(MatrixBlanking, FW_H05_normal_firmware_always_starts_with_1_clock) {
  // E232.
  for (int b : {4, 2, 1}) EXPECT_EQ(decode_saved_latch_blanking(encode_saved_latch_blanking(b), false), 1);
  EXPECT_EQ(decode_saved_latch_blanking(0, false), kLatchBlanking);
}

TEST(MatrixDepth, E228_saved_depth_survives_the_restart_in_the_display_test) {
  for (int depth : {4, 6, 8}) EXPECT_EQ(decode_saved_depth(encode_saved_depth(depth), true), depth);
  // The mark is in the value, so that power-on noise does not count.
  EXPECT_EQ(encode_saved_depth(6), 0x5A1D0006u);
}

TEST(MatrixDepth, E228_invalid_saved_depth_starts_with_4_bits) {
  // After power-on the memory holds anything.
  EXPECT_EQ(decode_saved_depth(0x00000000u, true), kColorDepthBits);
  EXPECT_EQ(decode_saved_depth(0xFFFFFFFFu, true), kColorDepthBits);
  EXPECT_EQ(decode_saved_depth(0x00000008u, true), kColorDepthBits);  // depth without mark
  EXPECT_EQ(decode_saved_depth(0x5A1E0008u, true), kColorDepthBits);  // mark off by one bit
  // The mark with a depth the test does not offer.
  EXPECT_EQ(decode_saved_depth(0x5A1D0000u, true), kColorDepthBits);
  EXPECT_EQ(decode_saved_depth(0x5A1D0005u, true), kColorDepthBits);
  EXPECT_EQ(decode_saved_depth(0x5A1D000Cu, true), kColorDepthBits);
  EXPECT_EQ(decode_saved_depth(0x5A1DFFFFu, true), kColorDepthBits);
  EXPECT_EQ(decode_saved_depth(0x5A1D0106u, true), kColorDepthBits);  // stray bit above the depth
}

TEST(MatrixDepth, E228_normal_firmware_always_starts_with_4_bits) {
  EXPECT_EQ(kColorDepthBits, 4);
  for (std::uint32_t saved : {0x00000000u, 0xFFFFFFFFu, 0x5A1D0004u, 0x5A1D0006u, 0x5A1D0008u})
    EXPECT_EQ(decode_saved_depth(saved, false), 4);
}
