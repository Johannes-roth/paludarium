// The test images of the display test (src/firmware/README.md, "Display
// test"), the same as in the Arduino sketch src/breadboard/display_test/.
//
// This file is part of the logic: it uses no ESP-IDF header and builds on
// the computer (E225).
#pragma once

#include "logic/matrix_frame.h"

namespace logic::matrix {

// Images by their key, '0' to '9' (README of the sketch, "Keys"). Image 8 is
// the running line at its first step. Returns false for another key and
// leaves the frame as it was.
bool draw_test_image(char key, Frame& frame);

// Image 8: the running line at step 0 .. kWidth + kHeight - 1. A white
// column from left to right, then a white row from top to bottom, on black.
void draw_running_line(int step, Frame& frame);
inline constexpr int kRunningLineSteps = kWidth + kHeight;

}  // namespace logic::matrix
