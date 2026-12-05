#include "logic/matrix_frame.h"

namespace logic::matrix {

namespace {
bool inside(int x, int y) { return x >= 0 && x < kWidth && y >= 0 && y < kHeight; }
}  // namespace

void Frame::set(int x, int y, Rgb color) {
  if (inside(x, y)) pixels_[y * kWidth + x] = color;
}

Rgb Frame::get(int x, int y) const {
  return inside(x, y) ? pixels_[y * kWidth + x] : Rgb{};
}

void Frame::fill(Rgb color) {
  for (Rgb& p : pixels_) p = color;
}

void Frame::rect(int x, int y, int w, int h, Rgb color) {
  for (int i = x; i < x + w; ++i)
    for (int j = y; j < y + h; ++j) set(i, j, color);
}

bool to_library(int x, int y, LibraryPos& out) {
  if (!inside(x, y)) return false;
  // Data sheet houkem_p125_panel.md, "Drive": s = 15 - y for y <= 15, s = 47 - y for y >= 16.
  const int step = (y <= 15) ? (15 - y) : (47 - y);
  out.x = (kLibraryWidth - 1) - step;
  out.y = x;
  return true;
}

}  // namespace logic::matrix
