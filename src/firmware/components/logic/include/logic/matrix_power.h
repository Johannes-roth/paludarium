// Color depth, white balance and brightness of the LED matrix (E228, E232,
// E235).
//
// The output layer (main/matrix.cpp) asks this file which brightness gives
// an OE window. No current limit (E234): at the longest window the library
// allows, full white draws 0.89 A (measured at 4 bits; 8 bits in #309).
// This file is part of the logic: it uses no ESP-IDF header and builds on
// the computer (E225).
#pragma once

#include <cstdint>

#include "logic/matrix_frame.h"

namespace logic::matrix {

// E235: 8 bits per color. At 10 MHz the library weights the four lowest
// bit planes no longer binary (transition bit 4) to stay above 200 Hz
// (refresh_rate_hz below: 256 Hz).
inline constexpr int kColorDepthBits = 8;
// Data sheet houkem_p125_panel.md, "With ESP32-HUB75-MatrixPanel-DMA": the
// library's slowest clock on the S3, enough for this panel.
inline constexpr std::uint32_t kClockHz = 10'000'000;
// led_matrix.md "For the finished device": rather 200 Hz than 100 Hz.
inline constexpr int kMinRefreshHz = 200;
// Clocks per row: one per column bit (32), the library adds none for the
// latch (CLKS_DURING_LATCH = 0).
inline constexpr int kRowClocks = kLibraryWidth;
// Rows per image: 1/64 scan.
inline constexpr int kRowsPerImage = 64;
// E232: OE is kept High for this many clocks at each end of a row around
// the latch, 1 instead of the library's default of 4 up to 10 MHz. No
// ghosting on the breadboard at 4, 2 and 1 (#263).
inline constexpr int kLatchBlanking = 1;
// The longest OE window the library allows: 30 of 32 clocks at 10 MHz.
inline constexpr int kMaxOeClocks = kRowClocks - 2 * kLatchBlanking;
// The documentation and the display test name 1 to 30 clocks.
static_assert(kMaxOeClocks == 30, "latch blanking changed: check README and led_matrix.md");
// The longest OE window for another latch blanking, which only the display
// test sets (#263): kRowClocks - 2 x latch_blanking.
int max_oe_clocks(int latch_blanking);

// The library's correction for the eye (CIE 1931) for one 8 bit value:
// the share of the time the LED of this color lights, 0 to 1, after the
// value is rounded to depth_bits as the library does. Exact with full
// binary weighting (transition bit 0); above it the library shortens the
// lowest bit planes, so at 8 bits it is an approximation.
double lit_share(std::uint8_t value, int depth_bits);

// E228: white balance as a factor per color on the 8 bit value, 255 = 1.0.
// Applied before the correction for the eye. White looks reddish on this
// panel (data sheet houkem_p125_panel.md, "Image"), so red is weaker.
struct WhiteBalance {
  std::uint8_t r = 255;
  std::uint8_t g = 255;
  std::uint8_t b = 255;
};

// E228: set by eye on the breadboard (#261, 04.12.2026): white neutral at
// 210 for red, image 1 at 12 OE clocks.
inline constexpr WhiteBalance kWhiteBalance{210, 255, 255};

Rgb apply_white_balance(Rgb color, WhiteBalance balance);

// When matrix::show() sets the new OE window (FW-H05, #266). The new image never
// runs with the longer window of the old one, so that switching from day to
// night does not flash: a shorter window is set before the new image, a
// longer one only after the new image is on, an equal one not at all.
enum class OeStep { kNone, kBeforeImage, kAfterImage };
OeStep oe_step(int running_clocks, int new_clocks);

// The library takes the brightness as 0-255 and lights
// (max_clocks x brightness) / 255 clocks, max_clocks being the longest OE
// window of its latch blanking. Returns the smallest brightness that gives
// exactly `oe_clocks` (clamped to 0..max_clocks).
std::uint8_t library_brightness(int oe_clocks, int max_clocks = kMaxOeClocks);

// The refresh rate the library reaches, in images per second, with its way
// of weighting the bit planes (transition bit 0 = full binary weighting).
int refresh_rate_hz(int depth_bits, int transition_bit);

}  // namespace logic::matrix
