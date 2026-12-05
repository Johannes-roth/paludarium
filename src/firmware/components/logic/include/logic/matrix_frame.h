// One image of the LED matrix and where each of its pixels goes in the
// library (FW-H05, data sheet houkem_p125_panel.md "Drive").
//
// Graphics draw into a Frame in panel coordinates, the output layer
// (main/matrix.cpp) hands it to the library. This file is part of the logic:
// it uses no ESP-IDF header and builds on the computer (E225).
#pragma once

#include <cstdint>

namespace logic::matrix {

// The panel in landscape (data sheet houkem_p125_panel.md, "Drive",
// "Pixel order and orientation").
inline constexpr int kWidth = 64;
inline constexpr int kHeight = 32;

// The panel as the library sees it: 32 wide x 128 high, the upper 64 rows
// are ours (data sheet houkem_p125_panel.md, "With
// ESP32-HUB75-MatrixPanel-DMA").
inline constexpr int kLibraryWidth = 32;
inline constexpr int kLibraryHeight = 128;

struct Rgb {
  std::uint8_t r = 0;
  std::uint8_t g = 0;
  std::uint8_t b = 0;
};

inline bool operator==(Rgb a, Rgb b) {
  return a.r == b.r && a.g == b.g && a.b == b.b;
}

class Frame {
 public:
  // A pixel outside the panel is ignored.
  void set(int x, int y, Rgb color);
  // A pixel outside the panel reads as black.
  Rgb get(int x, int y) const;
  void fill(Rgb color);
  void rect(int x, int y, int w, int h, Rgb color);

 private:
  Rgb pixels_[kWidth * kHeight];
};

struct LibraryPos {
  int x = 0;
  int y = 0;
};

// x 0-63: the row of the row driver, 0 at the IN connector (left).
// y 0-31: 0 at the long edge on the side of the red core of the ribbon
// cable (top). The 32 column bits run from the middle out to the top edge
// (steps 0-15) and from the bottom edge back to the middle (steps 16-31),
// step 31 is shifted in first and is pixel 0 of a library row.
// Returns false for a pixel outside the panel.
bool to_library(int x, int y, LibraryPos& out);

}  // namespace logic::matrix
