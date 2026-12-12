// Unit tests of the check of a new firmware after an update (FW-S23): when
// it marks itself as valid, with simulated loop cycles every 250 ms.
#include <gtest/gtest.h>

#include <cstdint>

#include "logic/update.h"

using logic::control_loop::Cycle;
using logic::update::kValidAfterEnableUs;
using logic::update::Validation;

namespace {

constexpr std::uint64_t kCycleUs = 250'000;
// GPB3, bit 8 + 3 of the 16 inputs, High = enabled (connection table B09).
constexpr std::uint16_t kEnabledBit = 1u << 11;

// A cycle as the loop gives it: complete with its heartbeat, and GPB3 read.
Cycle cycle(bool enabled, bool heartbeat = true) {
  Cycle c;
  c.reading.bus_ok = true;
  c.reading.set_up = true;
  c.reading.inputs = enabled ? kEnabledBit : std::uint16_t{0};
  c.heartbeat = heartbeat;
  return c;
}

// A cycle whose reading failed: no heartbeat, inputs cannot be trusted.
Cycle failed_cycle() {
  Cycle c;
  c.incomplete = logic::control_loop::Incomplete::kMcp23017Reading;
  return c;
}

// Runs cycles until `until_us` with the given cycle, returns the time at
// which the firmware was to be marked (0: not at all).
std::uint64_t run(Validation& v, std::uint64_t& now, std::uint64_t until_us, const Cycle& c) {
  std::uint64_t marked_at = 0;
  for (; now < until_us; now += kCycleUs) {
    if (v.after_cycle(c, now) && marked_at == 0) marked_at = now;
  }
  return marked_at;
}

}  // namespace

TEST(Update, FW_S23_good_update_is_marked_after_10_s_of_enable_since_the_first_heartbeat) {
  Validation v(true);
  std::uint64_t now = 0;
  // The first cycle sends the first own heartbeat; GPB3 shows the enable
  // from the next cycle on (at 250 ms).
  ASSERT_FALSE(v.after_cycle(cycle(true), now));
  now += kCycleUs;
  const std::uint64_t first_enabled = now;
  const std::uint64_t marked_at = run(v, now, 30'000'000, cycle(true));
  EXPECT_EQ(marked_at, first_enabled + kValidAfterEnableUs);
  EXPECT_FALSE(v.pending());
}

TEST(Update, FW_S23_marked_exactly_once) {
  Validation v(true);
  std::uint64_t now = 0;
  int marks = 0;
  for (; now < 60'000'000; now += kCycleUs) {
    if (v.after_cycle(cycle(true), now)) ++marks;
  }
  EXPECT_EQ(marks, 1);
}

TEST(Update, FW_S23_not_marked_before_10_s) {
  Validation v(true);
  std::uint64_t now = 0;
  v.after_cycle(cycle(true), now);
  now += kCycleUs;
  const std::uint64_t first_enabled = now;
  for (; now < first_enabled + kValidAfterEnableUs; now += kCycleUs) {
    EXPECT_FALSE(v.after_cycle(cycle(true), now)) << now;
  }
  EXPECT_TRUE(v.pending());
}

TEST(Update, FW_S23_firmware_that_hangs_before_its_first_loop_cycle_is_never_marked) {
  // No cycle ever runs: nothing calls after_cycle, and nothing is marked.
  Validation v(true);
  EXPECT_TRUE(v.pending());
}

TEST(Update, FW_S23_no_own_heartbeat_never_marked_even_with_the_enable_shown) {
  // The loop runs, but no cycle is complete enough for a heartbeat: GPB3
  // still shows the enable of the old firmware (or anything else).
  Validation v(true);
  std::uint64_t now = 0;
  EXPECT_EQ(run(v, now, 60'000'000, cycle(true, false)), 0u);
  EXPECT_TRUE(v.pending());
}

TEST(Update, FW_S23_enable_of_the_old_firmware_for_3_s_then_none_is_never_marked) {
  // Heartbeats of 1 ms (not valid, WD-01): the new firmware sends them, the
  // enable of the old firmware lasts up to approx. 3 s (WD-02), then GPB3
  // stays Low. The watchdog resets the ESP32 after approx. 30 s.
  Validation v(true);
  std::uint64_t now = 0;
  EXPECT_EQ(run(v, now, 3'000'000, cycle(true)), 0u);
  EXPECT_EQ(run(v, now, 30'000'000, cycle(false)), 0u);
  EXPECT_TRUE(v.pending());
}

TEST(Update, FW_S23_enable_before_the_first_heartbeat_does_not_count) {
  // Cycles without a heartbeat for 9 s with GPB3 High, then the first own
  // heartbeat: the 10 s start only after it.
  Validation v(true);
  std::uint64_t now = 0;
  EXPECT_EQ(run(v, now, 9'000'000, cycle(true, false)), 0u);
  v.after_cycle(cycle(true), now);  // first own heartbeat
  now += kCycleUs;
  const std::uint64_t first_enabled = now;
  EXPECT_EQ(run(v, now, 40'000'000, cycle(true)), first_enabled + kValidAfterEnableUs);
}

TEST(Update, FW_S23_a_break_of_the_enable_starts_the_10_s_again) {
  Validation v(true);
  std::uint64_t now = 0;
  EXPECT_EQ(run(v, now, 9'000'000, cycle(true)), 0u);
  // One cycle with GPB3 Low.
  EXPECT_FALSE(v.after_cycle(cycle(false), now));
  now += kCycleUs;
  const std::uint64_t again = now;
  EXPECT_EQ(run(v, now, 40'000'000, cycle(true)), again + kValidAfterEnableUs);
}

TEST(Update, FW_S23_a_failed_reading_is_a_break_too) {
  Validation v(true);
  std::uint64_t now = 0;
  EXPECT_EQ(run(v, now, 9'000'000, cycle(true)), 0u);
  EXPECT_FALSE(v.after_cycle(failed_cycle(), now));
  now += kCycleUs;
  const std::uint64_t again = now;
  EXPECT_EQ(run(v, now, 40'000'000, cycle(true)), again + kValidAfterEnableUs);
}

TEST(Update, FW_S23_a_reading_that_cannot_be_trusted_is_not_enabled) {
  // E210: with a pull-up on GPB3 the reading says "enabled": the reading has
  // no inputs then, and that is no enable.
  logic::mcp23017::Reading r;
  r.bus_ok = true;
  r.set_up = true;
  r.pull_up_deviates = kEnabledBit;
  EXPECT_FALSE(logic::update::enabled(r));
  r.inputs = kEnabledBit;
  EXPECT_TRUE(logic::update::enabled(r));
  r.inputs = static_cast<std::uint16_t>(~kEnabledBit);
  EXPECT_FALSE(logic::update::enabled(r));
}

TEST(Update, FW_S23_firmware_that_is_not_pending_is_never_marked) {
  // Flashed over USB, or already marked before a restart.
  Validation v(false);
  std::uint64_t now = 0;
  EXPECT_EQ(run(v, now, 60'000'000, cycle(true)), 0u);
  EXPECT_FALSE(v.pending());
}
