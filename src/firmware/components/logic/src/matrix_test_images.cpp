#include "logic/matrix_test_images.h"

#include <cstddef>
#include <cstdint>

#include "logic/matrix_power.h"
#include "logic/matrix_text_fonts.h"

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

// Image 's': per value a column 20 pixels wide.
void ui_states(Frame& f) {
  f.fill(kBlack);
  for (int i = 0; i < 3; ++i) {
    const std::uint8_t v = kUiStateValues[i];
    const Rgb c{v, v, v};
    const int x0 = 1 + i * 21;
    f.rect(x0, 2, 20, 10, c);  // a surface
    // Strokes as in a 5 x 7 font: vertical lines with one pixel between
    // them, a horizontal line through the middle.
    for (int x = x0; x < x0 + 20; x += 2) f.rect(x, 16, 1, 7, c);
    f.rect(x0, 25, 20, 1, c);
    f.rect(x0, 27, 1, 3, c);
    f.rect(x0 + 19, 27, 1, 3, c);
  }
}

// value x num / den, rounded.
std::uint8_t part(std::uint8_t value, std::uint32_t num, std::uint32_t den) {
  return static_cast<std::uint8_t>((value * num + den / 2) / den);
}

constexpr Rgb kFadeColors[] = {{255, 255, 255}, {255, 128, 0}, {0, 0, 255}};

}  // namespace

void draw_fades(std::uint32_t ms, Frame& frame) {
  frame.fill(kBlack);
  // The share of the color in the rows that fade in time, as num / den.
  constexpr std::uint32_t kCycle = kFadeHoldMs + kFadeMs + kFadeHoldMs;
  const std::uint32_t t = ms % kCycle;
  std::uint32_t num;
  if (t < kFadeHoldMs) {
    num = kFadeMs;
  } else if (t < kFadeHoldMs + kFadeMs) {
    num = kFadeMs - (t - kFadeHoldMs);
  } else {
    num = 0;
  }
  int band = 0;
  for (const Rgb c : kFadeColors) {
    const int y0 = 1 + band * 10;
    for (int x = 0; x < kWidth; ++x) {
      const auto left = static_cast<std::uint32_t>(kWidth - 1 - x);
      const Rgb ramp{part(c.r, left, kWidth - 1), part(c.g, left, kWidth - 1),
                     part(c.b, left, kWidth - 1)};
      const Rgb now{part(c.r, num, kFadeMs), part(c.g, num, kFadeMs), part(c.b, num, kFadeMs)};
      for (int y = y0; y < y0 + 4; ++y) frame.set(x, y, ramp);
      for (int y = y0 + 4; y < y0 + 8; ++y) frame.set(x, y, now);
    }
    ++band;
  }
}

bool is_test_latch_blanking(int latch_blanking) {
  return latch_blanking == 1 || latch_blanking == 2 || latch_blanking == 4;
}

int next_test_latch_blanking(int latch_blanking) {
  switch (latch_blanking) {
    case 1: return 2;
    case 2: return 4;
    default: return 1;
  }
}
static_assert(kLatchBlanking == 1, "the cycle of the key k starts at kLatchBlanking");

std::uint32_t encode_saved_latch_blanking(int latch_blanking) {
  return kSavedBlankingMark | (static_cast<std::uint32_t>(latch_blanking) & 0xFFFFu);
}

int decode_saved_latch_blanking(std::uint32_t saved, bool display_test) {
  if (!display_test) return kLatchBlanking;
  if ((saved & 0xFFFF0000u) != kSavedBlankingMark) return kLatchBlanking;
  const int blanking = static_cast<int>(saved & 0xFFFFu);
  return is_test_latch_blanking(blanking) ? blanking : kLatchBlanking;
}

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
    case 's': ui_states(frame); return true;
    case 'f': draw_fades(0, frame); return true;
    default: return false;
  }
}

namespace {

int positive_mod(int value, int count) { return ((value % count) + count) % count; }

}  // namespace

int draw_text(int font, std::string_view text, int x, int y, Rgb color, Frame& frame) {
  const TextFont& f = kTextFonts[positive_mod(font, kTextFontCount)];
  const TextGlyph& unknown = f.glyphs['?' - 32];
  for (std::size_t i = 0; i < text.size(); ++i) {
    const auto byte = static_cast<unsigned char>(text[i]);
    const TextGlyph* g = &unknown;
    if (byte >= 32 && byte <= 126) {
      g = &f.glyphs[byte - 32];
    } else if (byte == 0xc2 && i + 1 < text.size() && static_cast<unsigned char>(text[i + 1]) == 0xb0) {
      g = &f.glyphs[kTextDegreeIndex];
      ++i;
    }
    if (g->width == 0) g = &unknown;
    for (int row = 0; row < f.height; ++row)
      for (int col = 0; col < g->width; ++col)
        if (g->rows[row] & (0x80 >> col)) frame.set(x + col, y + row, color);
    x += g->width;
  }
  return x;
}

void draw_text_test(int font, int color, int level, Frame& frame) {
  const TextFont& f = kTextFonts[positive_mod(font, kTextFontCount)];
  const Rgb c = kTextTestColors[positive_mod(color, kTextTestColorCount)];
  level = positive_mod(level, kTextTestLevelCount);
  frame.fill(kBlack);
  int y = 1;
  int line = 0;
  for (std::string_view text : kTextTestLines) {
    if (y + f.height > kHeight) break;
    const int value = kUiStateValues[level < 3 ? level : line % 3];
    const Rgb scaled{static_cast<std::uint8_t>(c.r * value / 255), static_cast<std::uint8_t>(c.g * value / 255),
                     static_cast<std::uint8_t>(c.b * value / 255)};
    draw_text(font, text, 1, y, scaled, frame);
    y += f.height + f.line_gap;
    ++line;
  }
}

}  // namespace logic::matrix
