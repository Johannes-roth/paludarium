// Unit tests of the line format on the serial console (FW-L09).
#include <gtest/gtest.h>

#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

#include "logic/console_line.h"

using logic::ConsoleLine;

TEST(ConsoleLine, FW_L09_starts_with_marker_uptime_source_and_event) {
  ConsoleLine line(1234, "boot", "start");
  EXPECT_EQ(std::string(line.c_str()), "PAL 1234 boot start");
}

TEST(ConsoleLine, FW_L09_adds_pairs_in_order) {
  ConsoleLine line(5, "boot", "start");
  line.add("fw", "0.1.0").add("reset", "poweron").add("count", std::int64_t{-3});
  EXPECT_EQ(std::string(line.c_str()),
            "PAL 5 boot start fw=0.1.0 reset=poweron count=-3");
}

TEST(ConsoleLine, FW_L09_numbers_use_a_decimal_point) {
  ConsoleLine line(0, "temp", "read");
  line.add("water_c", 24.75, 2).add("room_c", 21.0, 1);
  EXPECT_EQ(std::string(line.c_str()),
            "PAL 0 temp read water_c=24.75 room_c=21.0");
}

// Whether add(key, value) builds for a value of the type T.
template <typename T, typename = void>
struct CanAdd : std::false_type {};
template <typename T>
struct CanAdd<T, std::void_t<decltype(std::declval<ConsoleLine&>().add(
                     std::string_view{}, std::declval<T>()))>>
    : std::true_type {};

TEST(ConsoleLine, FW_L09_number_with_decimal_point_needs_its_decimals) {
  // Without the decimals the value would be cut to a whole number.
  EXPECT_FALSE(CanAdd<double>::value);
  EXPECT_FALSE(CanAdd<float>::value);
  // Whole numbers and text still build.
  EXPECT_TRUE(CanAdd<int>::value);
  EXPECT_TRUE(CanAdd<std::int64_t>::value);
  EXPECT_TRUE(CanAdd<const char*>::value);
}

TEST(ConsoleLine, FW_L09_too_large_number_is_not_called_nan) {
  ConsoleLine line(0, "temp", "read");
  line.add("big", 1e300, 2).add("small", -1e300, 2);
  EXPECT_EQ(std::string(line.c_str()),
            "PAL 0 temp read big=overflow small=overflow");
}

TEST(ConsoleLine, FW_L09_uptime_does_not_wrap_after_49_days) {
  ConsoleLine line(5000000000ULL, "boot", "start");
  EXPECT_EQ(std::string(line.c_str()), "PAL 5000000000 boot start");
}

TEST(ConsoleLine, FW_L09_replaces_characters_that_would_break_the_line) {
  ConsoleLine line(1, "Boot Up", "st=art");
  line.add("my key", "a b=c\n");
  EXPECT_EQ(std::string(line.c_str()), "PAL 1 boot_up st_art my_key=a_b_c_");
}

TEST(ConsoleLine, FW_L09_empty_words_and_values_stay_readable) {
  ConsoleLine line(1, "", "");
  line.add("", "");
  EXPECT_EQ(std::string(line.c_str()), "PAL 1 _ _ _=-");
}

TEST(ConsoleLine, FW_L09_too_long_line_drops_whole_pairs_and_says_so) {
  ConsoleLine line(1, "test", "long");
  const std::string value(40, 'x');
  for (int i = 0; i < 10; ++i) line.add("v", value);
  const std::string text = line.c_str();
  EXPECT_LE(text.size(), ConsoleLine::kMaxLength);
  EXPECT_EQ(text.substr(text.size() - 8), " trunc=1");
  // Every pair that was written is whole.
  EXPECT_EQ(text.find("v=" + value + " trunc=1") + 2 + value.size() + 8,
            text.size());
}

TEST(ConsoleLine, FW_L09_pair_at_the_exact_length_limit_is_kept) {
  // The room for the mark that says pairs were left out is part of the
  // limit, so that a line with the mark is never longer than kMaxLength.
  const std::string start = "PAL 1 test edge";
  const std::string mark = " trunc=1";
  // " k=" and a value that bring the line exactly to the limit for a line
  // without the mark.
  const std::string value(
      ConsoleLine::kMaxLength - mark.size() - start.size() - 3, 'x');

  // The pair that lands exactly on the limit is kept.
  ConsoleLine at_limit(1, "test", "edge");
  at_limit.add("k", value);
  EXPECT_EQ(std::string(at_limit.c_str()), start + " k=" + value);

  // A pair after it is left out: the line is then exactly kMaxLength long.
  ConsoleLine full(1, "test", "edge");
  full.add("k", value).add("z", "1");
  const std::string full_text = full.c_str();
  EXPECT_EQ(full_text, start + " k=" + value + mark);
  EXPECT_EQ(full_text.size(), ConsoleLine::kMaxLength);

  // One character more and the pair is left out.
  ConsoleLine over(1, "test", "edge");
  over.add("k", value + "x");
  EXPECT_EQ(std::string(over.c_str()), start + mark);
}

// An empty value is written as "-" and an empty key as "_" (one character
// each), so add() must count them as 1 character. Counted as 0, a pair
// could pass the check and the line would end up longer than kMaxLength.
//
// Both pairs below are " k=-" and " _=v", 4 characters. The filler pair
// brings the line to the point where the empty pair is the last one that
// fits (with the room for the mark) or the first one that does not.
namespace {

constexpr std::string_view kStart = "PAL 1 test edge";
constexpr std::string_view kMark = " trunc=1";
constexpr std::size_t kEmptyPairLength = 4;

// Filler value so that the line is exactly `room` characters short of the
// limit (the room for the mark counted) after the filler pair " f=<value>".
std::string filler_value(std::size_t room) {
  return std::string(ConsoleLine::kMaxLength - kMark.size() - kStart.size() -
                         room - 3,
                     'x');
}

}  // namespace

TEST(ConsoleLine, FW_L09_empty_value_at_the_exact_length_limit_is_kept) {
  const std::string filler = filler_value(kEmptyPairLength);
  ConsoleLine line(1, "test", "edge");
  line.add("f", filler).add("k", "");
  const std::string kept = std::string(kStart) + " f=" + filler + " k=-";
  EXPECT_EQ(std::string(line.c_str()), kept);

  // A pair after it is left out: the line is exactly kMaxLength long.
  ConsoleLine full(1, "test", "edge");
  full.add("f", filler).add("k", "").add("z", "1");
  EXPECT_EQ(std::string(full.c_str()), kept + std::string(kMark));
  EXPECT_EQ(full.size(), ConsoleLine::kMaxLength);
}

TEST(ConsoleLine, FW_L09_empty_value_one_character_over_the_limit_is_dropped) {
  const std::string filler = filler_value(kEmptyPairLength - 1);
  ConsoleLine line(1, "test", "edge");
  line.add("f", filler).add("k", "");
  EXPECT_EQ(std::string(line.c_str()),
            std::string(kStart) + " f=" + filler + std::string(kMark));
  EXPECT_LE(line.size(), ConsoleLine::kMaxLength);
}

TEST(ConsoleLine, FW_L09_empty_key_at_the_exact_length_limit_is_kept) {
  const std::string filler = filler_value(kEmptyPairLength);
  ConsoleLine line(1, "test", "edge");
  line.add("f", filler).add("", "v");
  const std::string kept = std::string(kStart) + " f=" + filler + " _=v";
  EXPECT_EQ(std::string(line.c_str()), kept);

  ConsoleLine full(1, "test", "edge");
  full.add("f", filler).add("", "v").add("z", "1");
  EXPECT_EQ(std::string(full.c_str()), kept + std::string(kMark));
  EXPECT_EQ(full.size(), ConsoleLine::kMaxLength);
}

TEST(ConsoleLine, FW_L09_empty_key_one_character_over_the_limit_is_dropped) {
  const std::string filler = filler_value(kEmptyPairLength - 1);
  ConsoleLine line(1, "test", "edge");
  line.add("f", filler).add("", "v");
  EXPECT_EQ(std::string(line.c_str()),
            std::string(kStart) + " f=" + filler + std::string(kMark));
  EXPECT_LE(line.size(), ConsoleLine::kMaxLength);
}

TEST(ConsoleLine, FW_L09_pairs_after_a_dropped_one_are_dropped_too) {
  ConsoleLine line(1, "test", "order");
  line.add("big", std::string(200, 'x')).add("small", "1");
  EXPECT_EQ(std::string(line.c_str()), "PAL 1 test order trunc=1");
}

TEST(ConsoleLine, FW_L09_too_long_words_are_cut) {
  const std::string word(500, 'a');
  ConsoleLine line(1, word, word);
  line.add(word, "v");
  const std::string cut(ConsoleLine::kMaxWordLength, 'a');
  EXPECT_EQ(std::string(line.c_str()),
            "PAL 1 " + cut + " " + cut + " " + cut + "=v");
}

TEST(ConsoleLine, FW_L09_never_longer_than_the_limit) {
  const std::string word(500, 'a');
  ConsoleLine line(18446744073709551615ULL, word, word);
  for (int i = 0; i < 20; ++i) line.add(word, word);
  EXPECT_LE(line.size(), ConsoleLine::kMaxLength);
}

TEST(ConsoleLine, FW_L09_adding_after_output_changes_nothing) {
  ConsoleLine line(1, "boot", "start");
  const std::string before = line.c_str();
  line.add("late", "1");
  EXPECT_EQ(std::string(line.c_str()), before);
}
