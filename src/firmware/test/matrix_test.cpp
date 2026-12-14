// Unit tests of the matrix logic: mapping to the library (FW-H05, drive as
// determined on the module), color depth (E235) and white balance (E228), the
// brightness (E232) and the test images of the display test, the text test
// included (#291).
#include <gtest/gtest.h>

#include <cstdint>
#include <set>
#include <utility>

#include "logic/matrix_frame.h"
#include "logic/matrix_power.h"
#include "logic/matrix_test_images.h"
#include "logic/matrix_text_fonts.h"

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

// --- Color depth (E228, E235) ----------------------------------------------

TEST(MatrixDepth, E235_eight_bits_stay_above_200_hz_with_transition_bit_4) {
  EXPECT_EQ(kColorDepthBits, 8);
  // The library picks the lowest transition bit that reaches kMinRefreshHz.
  EXPECT_GE(refresh_rate_hz(kColorDepthBits, 4), kMinRefreshHz);
  EXPECT_LT(refresh_rate_hz(kColorDepthBits, 3), kMinRefreshHz);
  EXPECT_EQ(refresh_rate_hz(kColorDepthBits, 4), 256);
  EXPECT_EQ(refresh_rate_hz(4, 0), 325);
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

TEST(MatrixWhiteBalance, E228_full_red_keeps_a_third_of_the_light) {
  // Plausibility, not the exact value (that is set by eye, #261): the
  // balance only tones red down, it must not make red elements black or
  // nearly black. Full red after the balance lights at least a third of the
  // time of full red, at 4 bits 5 of the 15 steps (#286), and at the 8 bits
  // of E235.
  const Rgb red = apply_white_balance(Rgb{255, 0, 0}, kWhiteBalance);
  for (int depth : {4, kColorDepthBits}) {
    EXPECT_GE(lit_share(red.r, depth), 1.0 / 3.0 - 1e-9)
        << "depth " << depth << " kWhiteBalance.r = " << static_cast<int>(kWhiteBalance.r);
  }
}

TEST(MatrixWhiteBalance, E228_black_stays_black_and_full_factor_changes_nothing) {
  EXPECT_EQ(apply_white_balance(Rgb{0, 0, 0}, kWhiteBalance), (Rgb{0, 0, 0}));
  const Rgb c{17, 128, 254};
  EXPECT_EQ(apply_white_balance(c, WhiteBalance{}), c);
}

// --- Brightness (E232), order of the OE window (FW-H05) ------------------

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

TEST(MatrixBrightness, FW_H05_shorter_window_before_the_image_longer_after_it) {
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
  EXPECT_EQ(decode_saved_latch_blanking(0x5A1D0001u, true), kLatchBlanking);  // another mark
  EXPECT_EQ(decode_saved_latch_blanking(0x5A1B0000u, true), kLatchBlanking);
  EXPECT_EQ(decode_saved_latch_blanking(0x5A1B0003u, true), kLatchBlanking);
  EXPECT_EQ(decode_saved_latch_blanking(0x5A1B0101u, true), kLatchBlanking);  // stray bit
}

TEST(MatrixBlanking, FW_H05_normal_firmware_always_starts_with_1_clock) {
  // E232.
  for (int b : {4, 2, 1}) EXPECT_EQ(decode_saved_latch_blanking(encode_saved_latch_blanking(b), false), 1);
  EXPECT_EQ(decode_saved_latch_blanking(0, false), kLatchBlanking);
}

// --- Text test (#291) -------------------------------------------------------

namespace {

// Pixels of a glyph as the click prototype has them: "#" lit, "." dark.
bool glyph_lit(const TextGlyph& g, int col, int row) { return (g.rows[row] & (0x80 >> col)) != 0; }

int lit_count(const Frame& f) {
  int n = 0;
  for (int x = 0; x < kWidth; ++x)
    for (int y = 0; y < kHeight; ++y)
      if (!(f.get(x, y) == Rgb{0, 0, 0})) ++n;
  return n;
}

}  // namespace

TEST(MatrixTextTest, Issue291_fonts_keep_the_glyphs_of_the_prototype) {
  // Fixed 5x7, "T" in js/fonts/fixed_5x7.js: ".###.|..#..|..#..|..#..|..#..|..#..|.....".
  const TextFont& f = kTextFonts[2];
  EXPECT_STREQ(f.name, "fixed_5x7");
  EXPECT_EQ(f.height, 7);
  const TextGlyph& t = f.glyphs['T' - 32];
  EXPECT_EQ(t.width, 5);
  const char* rows[] = {".###.", "..#..", "..#..", "..#..", "..#..", "..#..", "....."};
  for (int row = 0; row < 7; ++row)
    for (int col = 0; col < 5; ++col) EXPECT_EQ(glyph_lit(t, col, row), rows[row][col] == '#') << col << "," << row;
}

TEST(MatrixTextTest, Issue291_text_is_drawn_glyph_by_glyph_from_its_corner) {
  Frame f;
  const Rgb white{255, 255, 255};
  const TextGlyph& t = kTextFonts[2].glyphs['T' - 32];
  const TextGlyph& a = kTextFonts[2].glyphs['a' - 32];
  EXPECT_EQ(draw_text(2, "Ta", 10, 3, white, f), 10 + t.width + a.width);
  for (int row = 0; row < 7; ++row) {
    for (int col = 0; col < t.width; ++col)
      EXPECT_EQ(f.get(10 + col, 3 + row) == white, glyph_lit(t, col, row)) << col << "," << row;
    for (int col = 0; col < a.width; ++col)
      EXPECT_EQ(f.get(10 + t.width + col, 3 + row) == white, glyph_lit(a, col, row)) << col << "," << row;
  }
}

TEST(MatrixTextTest, Issue291_unknown_characters_are_a_question_mark_and_degree_has_its_glyph) {
  // The placeholder font has no "#": it is drawn as "?", as a control byte.
  ASSERT_EQ(kTextFonts[0].glyphs['#' - 32].width, 0);
  Frame hash, control, question;
  draw_text(0, "#", 0, 0, Rgb{255, 255, 255}, hash);
  draw_text(0, "\x01", 0, 0, Rgb{255, 255, 255}, control);
  draw_text(0, "?", 0, 0, Rgb{255, 255, 255}, question);
  for (int x = 0; x < 8; ++x)
    for (int y = 0; y < 8; ++y) {
      EXPECT_EQ(hash.get(x, y), question.get(x, y));
      EXPECT_EQ(control.get(x, y), question.get(x, y));
    }
  // A font without small letters draws them as capitals (js/fonts.js, glyph).
  Frame lower, upper;
  draw_text(0, "abz", 0, 0, Rgb{255, 255, 255}, lower);
  draw_text(0, "ABZ", 0, 0, Rgb{255, 255, 255}, upper);
  for (int x = 0; x < kWidth; ++x)
    for (int y = 0; y < 8; ++y) EXPECT_EQ(lower.get(x, y), upper.get(x, y));
  // UTF-8 "°" is one character with the degree glyph, not two unknown ones.
  Frame degree;
  const TextGlyph& g = kTextFonts[2].glyphs[kTextDegreeIndex];
  ASSERT_GT(g.width, 0);
  EXPECT_EQ(draw_text(2, "\xc2\xb0", 0, 0, Rgb{255, 255, 255}, degree), g.width);
  EXPECT_EQ(degree.get(1, 0) == (Rgb{255, 255, 255}), glyph_lit(g, 1, 0));
}

TEST(MatrixTextTest, Issue291_text_outside_the_frame_is_left_out) {
  Frame f;
  draw_text(4, "WWWWWWWWWWWWWWWW", 0, 28, Rgb{255, 255, 255}, f);  // wider and lower than the frame
  EXPECT_GT(lit_count(f), 0);
}

TEST(MatrixTextTest, E228_text_test_uses_the_three_ui_states_of_the_prototype) {
  for (int level = 0; level < 3; ++level) {
    Frame f;
    draw_text_test(0, 0, level, f);  // white
    ASSERT_GT(lit_count(f), 0);
    for (int x = 0; x < kWidth; ++x)
      for (int y = 0; y < kHeight; ++y) {
        const Rgb c = f.get(x, y);
        if (c == Rgb{0, 0, 0}) continue;
        EXPECT_EQ(c, (Rgb{kUiStateValues[level], kUiStateValues[level], kUiStateValues[level]}));
      }
  }
  // Level 3: line by line 255, 194, 122, then again. Fixed 5x7: lines 8 rows
  // apart from y = 1, the fourth (y = 25 to 31) just fits.
  Frame f;
  draw_text_test(2, 0, 3, f);
  for (int line = 0; line < 4; ++line) {
    std::set<std::uint8_t> values;
    for (int y = 1 + 8 * line; y < 1 + 8 * line + 7; ++y)
      for (int x = 0; x < kWidth; ++x)
        if (f.get(x, y).r != 0) values.insert(f.get(x, y).r);
    EXPECT_EQ(values, std::set<std::uint8_t>{kUiStateValues[line % 3]}) << "line " << line;
  }
}

TEST(MatrixTextTest, Issue291_text_test_colors_are_scaled_by_the_ui_state) {
  Frame f;
  draw_text_test(2, 1, 1, f);  // orange 255 / 128 / 0 at 194
  bool seen = false;
  for (int x = 0; x < kWidth; ++x)
    for (int y = 0; y < kHeight; ++y) {
      const Rgb c = f.get(x, y);
      if (c == Rgb{0, 0, 0}) continue;
      seen = true;
      EXPECT_EQ(c, (Rgb{194, 128 * 194 / 255, 0}));
    }
  EXPECT_TRUE(seen);
  // Every font fits its lines into the frame and draws something; indices wrap.
  for (int font = 0; font < kTextFontCount; ++font) {
    Frame g;
    draw_text_test(font, 0, 0, g);
    EXPECT_GT(lit_count(g), 0) << kTextFonts[font].name;
  }
  Frame wrapped, first;
  draw_text_test(kTextFontCount, kTextTestColorCount, kTextTestLevelCount, wrapped);
  draw_text_test(0, 0, 0, first);
  for (int x = 0; x < kWidth; ++x)
    for (int y = 0; y < kHeight; ++y) EXPECT_EQ(wrapped.get(x, y), first.get(x, y));
}
