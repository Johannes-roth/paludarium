// One line of output on the serial console in the fixed format (FW-L09).
//
// The format is described in src/firmware/README.md, "Output on the serial
// console". This file is part of the logic: it uses no ESP-IDF header and
// builds on the computer for the unit tests (E225).
#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace logic {

class ConsoleLine {
 public:
  // FW-L09: every line starts with this marker.
  static constexpr std::string_view kMarker = "PAL";
  // FW-L09: a line is at most this long, without the line end.
  static constexpr std::size_t kMaxLength = 160;
  // FW-L09: source, event and keys are cut to this length.
  static constexpr std::size_t kMaxWordLength = 32;

  // uptime_ms: time since the start in milliseconds.
  // source and event: words of lowercase letters, digits and "_".
  ConsoleLine(std::uint64_t uptime_ms, std::string_view source,
              std::string_view event);

  // Adds " key=value". Keys follow the rule of source and event.
  ConsoleLine& add(std::string_view key, std::string_view value);
  ConsoleLine& add(std::string_view key, std::int64_t value);
  // Writes the value with a decimal point and the given number of decimals.
  ConsoleLine& add(std::string_view key, double value, int decimals);
  // FW-L09: a number with a decimal point is never written without its
  // decimals. Without this line, add("water_c", 24.75) would build and write
  // "water_c=24". With it the build stops.
  template <typename T,
            typename = std::enable_if_t<std::is_floating_point_v<T>>>
  ConsoleLine& add(std::string_view key, T value) = delete;

  // The finished line, without the line end. Valid as long as this object.
  const char* c_str();
  std::size_t size();

 private:
  void append_word(std::string_view word);
  void append_value(std::string_view value);
  bool fits(std::size_t extra) const;

  char buffer_[kMaxLength + 1];
  std::size_t length_ = 0;
  bool truncated_ = false;
  bool finished_ = false;
};

}  // namespace logic
