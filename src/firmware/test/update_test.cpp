// Unit tests of the check of a new firmware after an update (FW-S23): when
// it marks itself as valid, with simulated loop cycles every 250 ms.
#include <gtest/gtest.h>

#include <cstdint>
#include <functional>

#include "logic/mcp23017.h"
#include "logic/update.h"
#include "simulated_mcp23017.h"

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

// The cycle with the time of its reading.
Cycle at(Cycle c, std::uint64_t read_us) {
  c.read_us = read_us;
  return c;
}

// Runs cycles until `until_us` with the given cycle, returns the time at
// which the firmware was to be marked (0: not at all).
std::uint64_t run(Validation& v, std::uint64_t& now, std::uint64_t until_us, const Cycle& c) {
  std::uint64_t marked_at = 0;
  for (; now < until_us; now += kCycleUs) {
    if (v.after_cycle(at(c, now)) && marked_at == 0) marked_at = now;
  }
  return marked_at;
}

// The loop of logic/control_loop.h on a simulated MCP23017, as the hardware
// side runs it: GPB3 is an input the test sets.
class TestClock final : public logic::control_loop::Clock {
 public:
  std::uint64_t now_us() override { return now; }
  std::uint64_t now = 0;
};

class TestPin final : public logic::control_loop::HeartbeatPin {
 public:
  bool send_pulse() override {
    if (on_pulse) on_pulse();
    return true;
  }
  // Called when the cycle sends its heartbeat, after its reading.
  std::function<void()> on_pulse;
};

struct Rig {
  SimulatedMcp23017 chip;
  logic::mcp23017::Mcp23017 driver{chip};
  TestClock clock;
  TestPin pin;
  logic::control_loop::ControlLoop loop{driver, clock, pin};
  Validation validation{true};
  Rig() { EXPECT_TRUE(driver.set_up()); }
  void gpb3(bool high) { chip.set_outside(11, high); }
  // Waits for the next cycle as the hardware side does, runs it and asks.
  bool next() {
    if (clock.now < loop.next_cycle_us()) clock.now = loop.next_cycle_us();
    return validation.after_cycle(loop.run_cycle());
  }
};

}  // namespace

TEST(Update, FW_S23_with_the_loop_a_good_update_is_marked_after_approx_10_s) {
  Rig r;
  r.gpb3(true);
  int cycles = 0;
  while (!r.next()) {
    ASSERT_LT(++cycles, 200);
  }
  // First heartbeat at 0, first reading that counts at 250 ms.
  EXPECT_EQ(r.clock.now, 250'000u + kValidAfterEnableUs);
}

TEST(Update, FW_S23_a_cycle_that_hangs_after_its_reading_is_a_break) {
  // The third cycle reads GPB3 High at 500 ms, then hangs for 10 s before
  // its heartbeat; the watchdog removes the enable after approx. 3 s (WD-02)
  // and gives it back only after three heartbeats in a row (WD-04). Counted
  // by the end of the cycle, two readings 250 ms apart would look like 10 s
  // of enable.
  Rig r;
  r.gpb3(true);
  EXPECT_FALSE(r.next());  // first own heartbeat
  EXPECT_FALSE(r.next());  // GPB3 High at 250 ms
  r.pin.on_pulse = [&r] {
    r.clock.now += 10'000'000;
    r.gpb3(false);
    r.pin.on_pulse = nullptr;
  };
  EXPECT_FALSE(r.next());  // reads High at 500 ms, ends at 10.5 s
  for (int i = 0; i < 20; ++i) EXPECT_FALSE(r.next()) << i;  // GPB3 Low
  EXPECT_TRUE(r.validation.pending());
  // When the enable comes back, the 10 s start again from there.
  r.gpb3(true);
  EXPECT_FALSE(r.next());
  const std::uint64_t again = r.clock.now;
  int cycles = 0;
  while (!r.next()) {
    ASSERT_LT(++cycles, 200);
  }
  EXPECT_EQ(r.clock.now, again + kValidAfterEnableUs);
}

TEST(Update, FW_S23_good_update_is_marked_after_10_s_of_enable_since_the_first_heartbeat) {
  Validation v(true);
  std::uint64_t now = 0;
  // The first cycle sends the first own heartbeat; GPB3 shows the enable
  // from the next cycle on (at 250 ms).
  ASSERT_FALSE(v.after_cycle(at(cycle(true), now)));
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
    if (v.after_cycle(at(cycle(true), now))) ++marks;
  }
  EXPECT_EQ(marks, 1);
}

TEST(Update, FW_S23_not_marked_before_10_s) {
  Validation v(true);
  std::uint64_t now = 0;
  v.after_cycle(at(cycle(true), now));
  now += kCycleUs;
  const std::uint64_t first_enabled = now;
  for (; now < first_enabled + kValidAfterEnableUs; now += kCycleUs) {
    EXPECT_FALSE(v.after_cycle(at(cycle(true), now))) << now;
  }
  EXPECT_TRUE(v.pending());
}

TEST(Update, FW_S23_the_enable_must_last_approx_10_s) {
  // The starting value of FW-S23.
  EXPECT_EQ(kValidAfterEnableUs, 10'000'000u);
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
  v.after_cycle(at(cycle(true), now));  // first own heartbeat
  now += kCycleUs;
  const std::uint64_t first_enabled = now;
  EXPECT_EQ(run(v, now, 40'000'000, cycle(true)), first_enabled + kValidAfterEnableUs);
}

TEST(Update, FW_S23_a_break_of_the_enable_starts_the_10_s_again) {
  // E252: after a break the 10 s start again, the update is not rejected.
  Validation v(true);
  std::uint64_t now = 0;
  EXPECT_EQ(run(v, now, 9'000'000, cycle(true)), 0u);
  // One cycle with GPB3 Low.
  EXPECT_FALSE(v.after_cycle(at(cycle(false), now)));
  now += kCycleUs;
  const std::uint64_t again = now;
  EXPECT_EQ(run(v, now, 40'000'000, cycle(true)), again + kValidAfterEnableUs);
}

TEST(Update, FW_S23_a_failed_reading_is_a_break_too) {
  Validation v(true);
  std::uint64_t now = 0;
  EXPECT_EQ(run(v, now, 9'000'000, cycle(true)), 0u);
  EXPECT_FALSE(v.after_cycle(at(failed_cycle(), now)));
  now += kCycleUs;
  const std::uint64_t again = now;
  EXPECT_EQ(run(v, now, 40'000'000, cycle(true)), again + kValidAfterEnableUs);
}

TEST(Update, FW_S23_enabled_needs_inputs_that_can_be_trusted_and_gpb3_high) {
  // E210: with a pull-up on GPB3 the reading says "enabled". The reading of
  // the MCP23017 then gives no inputs (tested in mcp23017_test.cpp); here:
  // no inputs is no enable.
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
