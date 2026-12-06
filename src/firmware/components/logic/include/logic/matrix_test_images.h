// The test images of the display test (src/firmware/README.md, "Display
// test"), the same as in the Arduino sketch src/breadboard/display_test/.
//
// This file is part of the logic: it uses no ESP-IDF header and builds on
// the computer (E225).
#pragma once

#include <cstdint>

#include "logic/matrix_frame.h"

namespace logic::matrix {

// Images by their key, '0' to '9' (README of the sketch, "Keys"), 's' for
// the dim UI states and 'f' for the fades at their start. Image 8 is the
// running line at its first step. Returns false for another key and leaves
// the frame as it was.
bool draw_test_image(char key, Frame& frame);

// Image 8: the running line at step 0 .. kWidth + kHeight - 1. A white
// column from left to right, then a white row from top to bottom, on black.
void draw_running_line(int step, Frame& frame);
inline constexpr int kRunningLineSteps = kWidth + kHeight;

// Image 's' (#269): the values the click prototype gives UI states,
// 255 / 194 / 122 (steps 15 / 8 / 3 at 4 bits), in white, left to right.
// Above as blocks, below as strokes one pixel wide as in a font, so that a
// dim state can be judged as a surface and as text, at night with 1 OE clock.
inline constexpr std::uint8_t kUiStateValues[] = {255, 194, 122};

// Image 'f' (#269): the fade preview of the click prototype
// (src/hmi_prototype, Test image › View › Fades). One band each for white,
// orange 255 / 128 / 0 and blue: the upper four rows a ramp in space from
// full on the left to 0 on the right, the lower four the same color in time,
// full for kFadeHoldMs, fading linearly to black in kFadeMs, black for
// kFadeHoldMs, then again. `ms` is the time since the image was chosen.
inline constexpr int kFadeMs = 2000;
inline constexpr int kFadeHoldMs = 500;
void draw_fades(std::uint32_t ms, Frame& frame);

// The color depths the display test can switch between (#269): 4 (E228),
// 6 and 8. The next one after `depth_bits`, 4 after 8 and after any value
// that is not one of them.
int next_test_depth_bits(int depth_bits);
bool is_test_depth_bits(int depth_bits);
// The color depth matrix::start() gives the library for a requested one
// (#279): a depth of the test as it is, any other value E228's
// kColorDepthBits, never a cast value.
int start_depth_bits(int depth_bits);

// The depth chosen with the key `d` survives the software restart in memory
// that the start does not clear (#269). After power-on that memory holds
// anything: only a value with kSavedDepthMark in the upper 16 bits and a
// depth of the test in the lower 16 bits counts.
inline constexpr std::uint32_t kSavedDepthMark = 0x5A1D0000u;
// The value to keep for `depth_bits`, which must be a depth of the test.
std::uint32_t encode_saved_depth(int depth_bits);
// The color depth for the start of the matrix: the saved one when the
// display test is built in (`display_test`) and `saved` is valid, else
// E228's kColorDepthBits. The normal firmware always gets 4 bits.
int decode_saved_depth(std::uint32_t saved, bool display_test);

// The latch blankings the display test can switch between (#263): 1 (E232,
// kLatchBlanking), 2 and 4 (the library's default up to 10 MHz) clocks at
// each end of a row, for later comparisons. The next one after
// `latch_blanking`: 1 → 2 → 4 → 1, 1 after any value that is not one of
// them.
int next_test_latch_blanking(int latch_blanking);
bool is_test_latch_blanking(int latch_blanking);

// As the saved depth, with a mark of its own: the blanking chosen with the
// key `k` survives the software restart, after power-on only a marked value
// of the test counts, the normal firmware always gets kLatchBlanking.
inline constexpr std::uint32_t kSavedBlankingMark = 0x5A1B0000u;
std::uint32_t encode_saved_latch_blanking(int latch_blanking);
int decode_saved_latch_blanking(std::uint32_t saved, bool display_test);

}  // namespace logic::matrix
