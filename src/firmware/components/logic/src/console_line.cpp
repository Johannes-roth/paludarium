#include "logic/console_line.h"

#include <cstdio>

namespace logic {

namespace {

// FW-L09: what a line ends with when pairs had to be left out.
constexpr std::string_view kTruncatedMark = " trunc=1";

bool is_word_char(char c) {
  return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';
}

bool is_value_char(char c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
         (c >= '0' && c <= '9') || c == '_' || c == '.' || c == ':' ||
         c == '+' || c == '-' || c == '/';
}

}  // namespace

ConsoleLine::ConsoleLine(std::uint64_t uptime_ms, std::string_view source,
                         std::string_view event) {
  const int written =
      std::snprintf(buffer_, sizeof(buffer_), "%.*s %llu ",
                    static_cast<int>(kMarker.size()), kMarker.data(),
                    static_cast<unsigned long long>(uptime_ms));
  length_ = written > 0 ? static_cast<std::size_t>(written) : 0;
  append_word(source);
  buffer_[length_++] = ' ';
  append_word(event);
  buffer_[length_] = '\0';
}

bool ConsoleLine::fits(std::size_t extra) const {
  // Room is kept for the mark that says pairs were left out.
  return length_ + extra + kTruncatedMark.size() <= kMaxLength;
}

void ConsoleLine::append_word(std::string_view word) {
  if (word.empty()) word = "_";
  // FW-L09: longer words are cut, so that the start of a line always fits.
  if (word.size() > kMaxWordLength) word = word.substr(0, kMaxWordLength);
  for (char c : word) {
    if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    buffer_[length_++] = is_word_char(c) ? c : '_';
  }
}

void ConsoleLine::append_value(std::string_view value) {
  if (value.empty()) value = "-";
  for (char c : value) buffer_[length_++] = is_value_char(c) ? c : '_';
}

ConsoleLine& ConsoleLine::add(std::string_view key, std::string_view value) {
  if (finished_) return *this;  // the line is already given out
  if (truncated_) return *this;
  const std::size_t key_len =
      key.empty() ? 1 : (key.size() > kMaxWordLength ? kMaxWordLength : key.size());
  const std::size_t value_len = value.empty() ? 1 : value.size();
  if (!fits(1 + key_len + 1 + value_len)) {
    // FW-L09: a pair that does not fit is left out, never cut in half.
    truncated_ = true;
    return *this;
  }
  buffer_[length_++] = ' ';
  append_word(key);
  buffer_[length_++] = '=';
  append_value(value);
  buffer_[length_] = '\0';
  return *this;
}

ConsoleLine& ConsoleLine::add(std::string_view key, std::int64_t value) {
  char text[24];
  std::snprintf(text, sizeof(text), "%lld", static_cast<long long>(value));
  return add(key, std::string_view(text));
}

ConsoleLine& ConsoleLine::add(std::string_view key, double value,
                              int decimals) {
  char text[40];
  if (decimals < 0) decimals = 0;
  if (decimals > 6) decimals = 6;
  // snprintf in the "C" locale always writes a decimal point (E136).
  const int written = std::snprintf(text, sizeof(text), "%.*f", decimals, value);
  if (written <= 0 || static_cast<std::size_t>(written) >= sizeof(text)) {
    // Too large to write. It is a number, so it is not called "nan".
    return add(key, std::string_view("overflow"));
  }
  return add(key, std::string_view(text));
}

const char* ConsoleLine::c_str() {
  if (!finished_) {
    if (truncated_) {
      for (char c : kTruncatedMark) buffer_[length_++] = c;
    }
    buffer_[length_] = '\0';
    finished_ = true;
  }
  return buffer_;
}

std::size_t ConsoleLine::size() {
  c_str();
  return length_;
}

}  // namespace logic
