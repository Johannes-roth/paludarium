// Color depth, white balance and the current limit of the LED matrix
// (FW-H05, E228, E231).
//
// The output layer (main/matrix.cpp) asks this file how long OE may light
// for a given frame, so that the matrix never draws more than about 1.5 A.
// This file is part of the logic: it uses no ESP-IDF header and builds on
// the computer (E225).
#pragma once

#include <cstdint>

#include "logic/matrix_frame.h"

namespace logic::matrix {

// E228: 4 bits per color. At 10 MHz the binary weighting is complete
// (transition bit 0) at every brightness, the refresh rate stays above
// 200 Hz (refresh_rate_hz below).
inline constexpr int kColorDepthBits = 4;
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

// FW-H05, E231: the matrix must never draw more than approx. 1.5 A.
// Full white at kMaxOeClocks stays below it (approx. 1.35 A in the model
// below, measured 0.89 A), so at 10 MHz the limit cuts nothing the library
// can light.
inline constexpr double kCurrentLimitA = 1.5;

// Current model, from the measurements on the breadboard (data sheet
// houkem_p125_panel.md, "Supply"): black 0.004 A, white at 1, 12 and 24 OE
// clocks 0.065 A, 0.47 A and 0.91 A. A straight line through the two upper
// points meets the third: I = idle + lit share x (0.026 A + 0.0367 A x OE clocks).
//
// The color depth of these measurements is not recorded. At 8 bits
// (transition bit 4) the library shortens the OE window of the four lowest
// bit planes, so full white lights only kMeasuredLitShare of the time it
// lights at 4 bits. The model assumes this worse case: the lit part of the
// line divided by that share. Measured with the firmware at 4 bits (#261),
// the constants can come down.
inline constexpr double kIdleCurrentA = 0.004;
// 8 bits, transition bit 4: per row 19 transmissions, of which the four
// lowest bit planes light 1/16 + 1/8 + 1/4 + 1/2 of the window: 15.9375 / 19.
inline constexpr double kMeasuredLitShare = 15.9375 / 19.0;
inline constexpr double kLitOffsetA = 0.026 / kMeasuredLitShare;
inline constexpr double kCurrentPerOeClockA = 0.0367 / kMeasuredLitShare;

// The library's correction for the eye (CIE 1931) for one 8 bit value:
// the share of the time the LED of this color lights, 0 to 1, after the
// value is rounded to depth_bits as the library does.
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

// The load of a frame: for each color the mean lit share over all pixels,
// the largest of the three counts. Full white is 1. Counting the largest
// color as if it were white keeps the estimate on the safe side of the
// unknown split of the current between the colors. At small loads the
// estimate can be below the real current (led_matrix.md, "Supply"): that
// does not matter for the limit, because no frame draws more than full
// white with the same OE window.
double frame_load(const Frame& frame, int depth_bits);

// The estimated current of the matrix in amperes for a load and OE window.
double estimated_current_a(double load, int oe_clocks);

// FW-H05: the longest OE window, at most `requested` and at most
// `max_clocks`, for which the estimated current stays within `limit_a`.
// 0 for a negative request. matrix::show() passes `max_clocks` of the
// running latch blanking, which the display test can change (#263).
int capped_oe_clocks(double load, int requested, double limit_a = kCurrentLimitA,
                     int max_clocks = kMaxOeClocks);

// FW-H05: when matrix::show() sets the new OE window. The image on the
// panel never runs with a window longer than its own limit allows: a
// shorter window is set before the new image, a longer one only after the
// new image is on, an equal one not at all (#266).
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
