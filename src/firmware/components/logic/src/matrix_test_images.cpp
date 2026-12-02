#include "logic/matrix_test_images.h"

#include <cstdint>

namespace logic::matrix {

namespace {

constexpr Rgb kBlack{0, 0, 0};
constexpr Rgb kWhite{255, 255, 255};
constexpr Rgb kRed{255, 0, 0};
constexpr Rgb kGreen{0, 255, 0};
constexpr Rgb kBlue{0, 0, 255};

void checkerboard(Frame& f) {
  for (int x = 0; x < kWidth; ++x)
    for (int y = 0; y < kHeight; ++y) f.set(x, y, ((x + y) % 2 == 0) ? kWhite : kBlack);
}

// White frame, red top left, green top right, blue bottom left, white
// bottom right: shows orientation and a missing row or column.
void frame_with_corners(Frame& f) {
  f.fill(kBlack);
  f.rect(0, 0, kWidth, 1, kWhite);
  f.rect(0, kHeight - 1, kWidth, 1, kWhite);
  f.rect(0, 0, 1, kHeight, kWhite);
  f.rect(kWidth - 1, 0, 1, kHeight, kWhite);
  f.rect(2, 2, 4, 4, kRed);
  f.rect(kWidth - 6, 2, 4, 4, kGreen);
  f.rect(2, kHeight - 6, 4, 4, kBlue);
  f.rect(kWidth - 6, kHeight - 6, 4, 4, kWhite);
}

// Four bands (white, red, green, blue), each a ramp from dark to bright in
// 16 steps of 4 pixels.
void grayscale(Frame& f) {
  for (int x = 0; x < kWidth; ++x) {
    const auto v = static_cast<std::uint8_t>((x / 4) * 17);  // 0, 17, ... 255
    for (int y = 0; y < 8; ++y) {
      f.set(x, y, Rgb{v, v, v});
      f.set(x, y + 8, Rgb{v, 0, 0});
      f.set(x, y + 16, Rgb{0, v, 0});
      f.set(x, y + 24, Rgb{0, 0, v});
    }
  }
}

// About what the device will show later: roughly 10 % of the pixels lit.
void typical(Frame& f) {
  f.fill(kBlack);
  f.rect(4, 6, 14, 3, kWhite);
  f.rect(4, 12, 3, 14, kWhite);
  f.rect(22, 6, 14, 3, kWhite);
  f.rect(33, 12, 3, 14, kWhite);
  f.rect(44, 20, 6, 6, Rgb{0, 180, 255});
  f.rect(54, 20, 6, 6, Rgb{255, 120, 0});
}

}  // namespace

void draw_running_line(int step, Frame& frame) {
  frame.fill(kBlack);
  if (step < 0 || step >= kRunningLineSteps) return;
  if (step < kWidth) {
    frame.rect(step, 0, 1, kHeight, kWhite);
  } else {
    frame.rect(0, step - kWidth, kWidth, 1, kWhite);
  }
}

bool draw_test_image(char key, Frame& frame) {
  switch (key) {
    case '0': frame.fill(kBlack); return true;
    case '1': frame.fill(kWhite); return true;
    case '2': frame.fill(kRed); return true;
    case '3': frame.fill(kGreen); return true;
    case '4': frame.fill(kBlue); return true;
    case '5': checkerboard(frame); return true;
    case '6': frame_with_corners(frame); return true;
    case '7': grayscale(frame); return true;
    case '8': draw_running_line(0, frame); return true;
    case '9': typical(frame); return true;
    default: return false;
  }
}

}  // namespace logic::matrix
