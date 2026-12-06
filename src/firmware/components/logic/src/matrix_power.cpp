#include "logic/matrix_power.h"

#include <algorithm>

namespace logic::matrix {

double lit_share(std::uint8_t value, int depth_bits) {
  // The same steps and float precision as buildBrightnessLUT() of the
  // library (components/hub75_dma).
  const std::uint32_t max_val = (1u << depth_bits) - 1u;
  const float l = (static_cast<float>(value) / 255.0f) * 100.0f;
  float y;
  if (l <= 8.0f) {
    y = l / 902.3f;
  } else {
    const float t = (l + 16.0f) / 116.0f;
    y = t * t * t;
  }
  std::uint32_t code = static_cast<std::uint32_t>(y * static_cast<float>(max_val) + 0.5f);
  code = std::min(code, max_val);
  // Full binary weighting: the code is the number of lit units of max_val.
  return static_cast<double>(code) / static_cast<double>(max_val);
}

namespace {
std::uint8_t scale(std::uint8_t value, std::uint8_t factor) {
  return static_cast<std::uint8_t>((static_cast<unsigned>(value) * factor + 127u) / 255u);
}
}  // namespace

Rgb apply_white_balance(Rgb color, WhiteBalance balance) {
  return Rgb{scale(color.r, balance.r), scale(color.g, balance.g), scale(color.b, balance.b)};
}

OeStep oe_step(int running_clocks, int new_clocks) {
  if (new_clocks < running_clocks) return OeStep::kBeforeImage;
  if (new_clocks > running_clocks) return OeStep::kAfterImage;
  return OeStep::kNone;
}

int max_oe_clocks(int latch_blanking) { return kRowClocks - 2 * latch_blanking; }

std::uint8_t library_brightness(int oe_clocks, int max_clocks) {
  if (max_clocks <= 0) return 0;
  const int clocks = std::clamp(oe_clocks, 0, max_clocks);
  return static_cast<std::uint8_t>((clocks * 255 + max_clocks - 1) / max_clocks);
}

int refresh_rate_hz(int depth_bits, int transition_bit) {
  // calculateRefreshRateAndTransitionBit() of the library, in integers.
  const std::uint64_t ps_per_clock = 1'000'000'000'000ULL / kClockHz;
  const std::uint64_t ns_per_latch = (kRowClocks * ps_per_clock) / 1000;
  std::uint64_t ns_per_row = static_cast<std::uint64_t>(depth_bits) * ns_per_latch;
  for (int i = transition_bit + 1; i < depth_bits; ++i) {
    ns_per_row += static_cast<std::uint64_t>(depth_bits - i) *
                  (1ULL << (i - transition_bit - 1)) * ns_per_latch;
  }
  const std::uint64_t ns_per_image = ns_per_row * kRowsPerImage;
  return static_cast<int>(1'000'000'000ULL / ns_per_image);
}

}  // namespace logic::matrix
