// Unit tests of the encoder logic: detents from the edge count of the PCNT
// (FW-H04, E120) and the push button (E59, connection table E04).
#include <gtest/gtest.h>

#include <cstdint>
#include <limits>

#include "logic/encoder.h"

using namespace logic::encoder;

namespace {

// Feeds the count edge by edge, as a slow turn read after every edge, and
// returns the sum of the steps.
int turn_edge_by_edge(Detents& d, std::int32_t& edges, int count) {
  int steps = 0;
  const int dir = count > 0 ? 1 : -1;
  for (int i = 0; i != count; i += dir) {
    edges += dir;
    steps += d.update(edges);
  }
  return steps;
}

}  // namespace

// --- Detents (FW-H04)

TEST(EncoderDetents, FW_H04_one_detent_is_two_edges) {
  EXPECT_EQ(kEdgesPerDetent, 2);
  EXPECT_EQ(kDetentsPerTurn, 32);
}

TEST(EncoderDetents, FW_H04_first_reading_is_the_start_and_gives_no_step) {
  Detents d;
  EXPECT_EQ(d.update(1234), 0);
  EXPECT_EQ(d.update(1234), 0);
  EXPECT_EQ(d.update(1236), 1);
}

TEST(EncoderDetents, FW_H04_one_turn_gives_32_steps_clockwise_and_back) {
  Detents d;
  std::int32_t edges = 0;
  d.update(edges);
  EXPECT_EQ(turn_edge_by_edge(d, edges, kDetentsPerTurn * kEdgesPerDetent), 32);
  EXPECT_EQ(turn_edge_by_edge(d, edges, -kDetentsPerTurn * kEdgesPerDetent), -32);
}

TEST(EncoderDetents, FW_H04_a_step_comes_with_the_second_edge_not_the_first) {
  Detents d;
  d.update(0);
  EXPECT_EQ(d.update(1), 0);
  EXPECT_EQ(d.update(2), 1);
  EXPECT_EQ(d.update(1), 0);
  EXPECT_EQ(d.update(0), -1);
}

TEST(EncoderDetents, FW_H04_turned_fast_many_edges_in_one_reading) {
  // "Hard left" of #208: a whole turn between two readings.
  Detents d;
  d.update(0);
  EXPECT_EQ(d.update(-64), -32);
  EXPECT_EQ(d.update(0), 32);
  // An odd count waits for its last edge.
  EXPECT_EQ(d.update(7), 3);
  EXPECT_EQ(d.update(8), 1);
}

TEST(EncoderDetents, FW_H04_bounce_and_wobble_in_a_detent_give_no_step) {
  Detents d;
  d.update(10);
  for (int i = 0; i < 100; ++i) {
    EXPECT_EQ(d.update(11), 0);
    EXPECT_EQ(d.update(10), 0);
    EXPECT_EQ(d.update(9), 0);
    EXPECT_EQ(d.update(10), 0);
  }
}

TEST(EncoderDetents, FW_H04_bounce_while_turning_gives_one_step_per_detent) {
  // Quadrature: a bouncing contact counts one edge forward and back again.
  Detents d;
  std::int32_t edges = 0;
  d.update(edges);
  int steps = 0;
  for (int detent = 0; detent < kDetentsPerTurn; ++detent) {
    for (int edge = 0; edge < kEdgesPerDetent; ++edge) {
      steps += d.update(edges + 1);
      steps += d.update(edges);
      steps += d.update(edges + 1);
      edges += 1;
    }
  }
  EXPECT_EQ(steps, 32);
}

TEST(EncoderDetents, FW_H04_wobble_back_from_a_detent_gives_no_step) {
  Detents d;
  d.update(0);
  EXPECT_EQ(d.update(-1), 0);
  EXPECT_EQ(d.update(1), 0);
  EXPECT_EQ(d.update(2), 1);
}

TEST(EncoderDetents, FW_H04_count_running_over_gives_the_right_steps) {
  Detents d;
  const std::int32_t top = std::numeric_limits<std::int32_t>::max();
  d.update(top - 1);
  // top - 1 + 4 runs over to min + 2.
  EXPECT_EQ(d.update(std::numeric_limits<std::int32_t>::min() + 2), 2);
  EXPECT_EQ(d.update(top - 1), -2);
}

// --- Push button (E59, connection table E04)

TEST(EncoderButton, E59_a_press_gives_exactly_one_event_on_the_way_down) {
  PushButton b;
  std::uint32_t t = 1000;
  EXPECT_FALSE(b.update(false, t));
  int events = 0;
  // Held down for 2 s, read every 5 ms.
  for (int i = 0; i <= 400; ++i) events += b.update(true, t += 5) ? 1 : 0;
  EXPECT_EQ(events, 1);
  for (int i = 0; i < 100; ++i) events += b.update(false, t += 5) ? 1 : 0;
  EXPECT_EQ(events, 1);
}

TEST(EncoderButton, E59_the_event_comes_after_kPressMs_down_not_on_release) {
  PushButton b;
  EXPECT_FALSE(b.update(false, 0));
  EXPECT_FALSE(b.update(true, 10));
  EXPECT_FALSE(b.update(true, 10 + kPressMs - 1));
  EXPECT_TRUE(b.update(true, 10 + kPressMs));
}

TEST(EncoderButton, E59_bounce_on_press_and_release_gives_one_event) {
  PushButton b;
  std::uint32_t t = 0;
  b.update(false, t);
  int events = 0;
  // Bounce on the way down: Low and High in turn every ms for 2 ms.
  for (int i = 0; i < 4; ++i) events += b.update(i % 2 == 0, t += 1) ? 1 : 0;
  for (int i = 0; i < 50; ++i) events += b.update(true, t += 1) ? 1 : 0;
  // Bounce on release, then released.
  for (int i = 0; i < 4; ++i) events += b.update(i % 2 == 1, t += 1) ? 1 : 0;
  for (int i = 0; i < 50; ++i) events += b.update(false, t += 1) ? 1 : 0;
  EXPECT_EQ(events, 1);
  // The next press counts again.
  for (int i = 0; i < 10; ++i) events += b.update(true, t += 1) ? 1 : 0;
  EXPECT_EQ(events, 2);
}

TEST(EncoderButton, E59_a_short_disturbance_gives_no_event) {
  PushButton b;
  b.update(false, 0);
  EXPECT_FALSE(b.update(true, 100));
  EXPECT_FALSE(b.update(false, 100 + kPressMs - 1));
  EXPECT_FALSE(b.update(false, 200));
  EXPECT_FALSE(b.update(true, 300));
  EXPECT_FALSE(b.update(false, 301));
}

TEST(EncoderButton, E59_released_shorter_than_kReleaseMs_is_still_the_same_press) {
  PushButton b;
  b.update(false, 0);
  b.update(true, 10);
  EXPECT_TRUE(b.update(true, 20));
  EXPECT_FALSE(b.update(false, 30));
  EXPECT_FALSE(b.update(false, 30 + kReleaseMs - 1));
  // Down again before kReleaseMs: held for long, still no second event.
  for (std::uint32_t t = 30 + kReleaseMs - 1; t < 200; t += 1) EXPECT_FALSE(b.update(true, t));
}

TEST(EncoderButton, E59_released_for_kReleaseMs_the_next_press_counts) {
  PushButton b;
  b.update(false, 0);
  b.update(true, 10);
  EXPECT_TRUE(b.update(true, 20));
  EXPECT_FALSE(b.update(false, 30));
  EXPECT_FALSE(b.update(false, 30 + kReleaseMs));
  EXPECT_FALSE(b.update(true, 30 + kReleaseMs));
  EXPECT_TRUE(b.update(true, 30 + kReleaseMs + kPressMs));
}

TEST(EncoderButton, E59_down_at_the_start_gives_no_event_until_released) {
  // A line stuck Low must not give a press at every start.
  PushButton b;
  std::uint32_t t = 0;
  int events = 0;
  for (int i = 0; i < 1000; ++i) events += b.update(true, t += 5) ? 1 : 0;
  EXPECT_EQ(events, 0);
  for (int i = 0; i < 10; ++i) events += b.update(false, t += 5) ? 1 : 0;
  for (int i = 0; i < 10; ++i) events += b.update(true, t += 5) ? 1 : 0;
  EXPECT_EQ(events, 1);
}

TEST(EncoderButton, E59_time_running_over_still_gives_the_event) {
  PushButton b;
  const std::uint32_t top = std::numeric_limits<std::uint32_t>::max();
  b.update(false, top - 10);
  EXPECT_FALSE(b.update(true, top - 2));
  // 5 ms later the time has run over to 2.
  EXPECT_TRUE(b.update(true, 2));
}
