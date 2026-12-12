// Unit tests of the control loop (FW-S06) against a simulated MCP23017, a
// simulated clock and a simulated heartbeat pin. The values are written out
// from the rows FW-S06 and WD-01, not taken from control_loop.h.
#include <gtest/gtest.h>

#include <cstdint>
#include <functional>
#include <vector>

#include "logic/control_loop.h"
#include "logic/mcp23017.h"
#include "simulated_mcp23017.h"

using logic::control_loop::Clock;
using logic::control_loop::ControlLoop;
using logic::control_loop::Cycle;
using logic::control_loop::HeartbeatPin;
using logic::control_loop::Incomplete;
using logic::mcp23017::Mcp23017;

namespace {

// FW-S06: approx. 250 ms between two heartbeats, a pulse of approx. 5 ms.
constexpr std::uint64_t kPeriodUs = 250'000;
// WD-01: a heartbeat closer than 100 ms to the previous pulse does not count.
constexpr std::uint64_t kWd01MinSpacingUs = 100'000;
// FW-S08: the longest gap between two heartbeats stays below approx. 1 s.
constexpr std::uint64_t kFwS08MaxGapUs = 1'000'000;

// FW-S05: GPA0-GPA5, GPA7, GPB4, GPB5 and GPB7 are outputs.
const std::vector<int> kOutputPins = {0, 1, 2, 3, 4, 5, 7, 12, 13, 15};
constexpr int kGpa0 = 0;

// Thrown by a transfer that never returns: the cycle hangs there.
struct Hang {};

// The bus between driver and chip: counts the transfers and can hang at one.
class Bus final : public logic::mcp23017::RegisterBus {
 public:
  explicit Bus(SimulatedMcp23017& chip) : chip_(chip) {}
  bool write(std::uint8_t reg, std::uint8_t value) override {
    step();
    return chip_.write(reg, value);
  }
  bool read(std::uint8_t first_reg, std::uint8_t* values, std::size_t count) override {
    step();
    return chip_.read(first_reg, values, count);
  }
  int transfers = 0;
  int hang_at = -1;
  // Called before every transfer, e.g. to let time pass.
  std::function<void()> before_transfer;

 private:
  void step() {
    if (before_transfer) before_transfer();
    if (transfers++ == hang_at) throw Hang{};
  }
  SimulatedMcp23017& chip_;
};

class TestClock final : public Clock {
 public:
  std::uint64_t now_us() override { return now; }
  std::uint64_t now = 0;
};

class TestPin final : public HeartbeatPin {
 public:
  bool send_pulse() override {
    if (on_pulse) on_pulse();
    if (!works) return false;
    pulses.push_back(clock.now);
    return true;
  }
  explicit TestPin(TestClock& c) : clock(c) {}
  TestClock& clock;
  std::vector<std::uint64_t> pulses;  // the time of every pulse
  bool works = true;
  std::function<void()> on_pulse;
};

// A set-up MCP23017 and the loop on it, at time 0.
struct Rig {
  SimulatedMcp23017 chip;
  Bus bus{chip};
  Mcp23017 driver{bus};
  TestClock clock;
  TestPin pin{clock};
  ControlLoop loop{driver, clock, pin};
  Rig() { EXPECT_TRUE(driver.set_up()); }

  // Waits for the next cycle as the hardware side does, then runs it.
  Cycle next() {
    if (clock.now < loop.next_cycle_us()) clock.now = loop.next_cycle_us();
    return loop.run_cycle();
  }
};

}  // namespace

// --- FW-S06: the heartbeat only from a complete loop cycle -----------------

TEST(ControlLoop, FW_S06_complete_cycle_sends_one_heartbeat_as_its_last_step) {
  Rig r;
  int transfers_at_pulse = -1;
  r.pin.on_pulse = [&r, &transfers_at_pulse] { transfers_at_pulse = r.bus.transfers; };
  const int before = r.bus.transfers;
  const Cycle cycle = r.loop.run_cycle();
  EXPECT_EQ(cycle.incomplete, Incomplete::kNo);
  EXPECT_TRUE(cycle.reading.ok());
  EXPECT_TRUE(cycle.heartbeat);
  ASSERT_EQ(r.pin.pulses.size(), 1u);
  // Every transfer of the cycle (the reading and the writes of the outputs)
  // came before the pulse, none after it.
  EXPECT_GT(transfers_at_pulse, before);
  EXPECT_EQ(transfers_at_pulse, r.bus.transfers);
}

TEST(ControlLoop, FW_S06_cycle_reads_the_inputs_and_reads_back_the_outputs) {
  // The heartbeat needs the reading of FW-S27: GPIO, OLAT and the
  // configuration. A cycle that left them out would pass the next test.
  Rig r;
  for (int pin : {6, 8, 9, 11, 14}) r.chip.set_outside(pin, false);
  r.chip.set_outside(10, true);  // GPB2, the leak sensor
  const Cycle cycle = r.loop.run_cycle();
  ASSERT_TRUE(cycle.reading.inputs.has_value());
  EXPECT_EQ(*cycle.reading.inputs, 1u << 10);
}

TEST(ControlLoop, FW_S06_cycle_sets_the_outputs_every_time) {
  // No rule switches anything on yet: every cycle writes every load off and
  // the circulation pump on (GPA2 Low), whatever the outputs were.
  Rig r;
  ASSERT_TRUE(r.driver.write_outputs(0xFFFF));
  r.chip.writes.clear();
  r.loop.run_cycle();
  EXPECT_FALSE(r.chip.writes.empty());
  for (int pin : kOutputPins) EXPECT_FALSE(r.chip.drives_high(pin)) << pin;
}

TEST(ControlLoop, FW_S17_outputs_are_switched_off_also_after_a_failed_reading) {
  // Off wins: switching off never waits for a good reading. An output
  // register that turned over by itself (a load on) is written off in the
  // same cycle that finds it, and so after a reading with an I²C error.
  for (int pin : kOutputPins) {
    SCOPED_TRACE(pin);
    Rig r;
    r.chip.disturb(pin < 8 ? OLATA : OLATB, static_cast<std::uint8_t>(1u << (pin % 8)));
    ASSERT_TRUE(r.chip.drives_high(pin));
    const Cycle cycle = r.loop.run_cycle();
    EXPECT_EQ(cycle.incomplete, Incomplete::kMcp23017Reading);
    EXPECT_FALSE(r.chip.drives_high(pin));
  }
  Rig r;
  r.chip.disturb(OLATA, 0x01);  // the CO2 valve
  r.chip.failing_transfers = {r.chip.transfers};  // the first transfer of the reading
  const Cycle cycle = r.loop.run_cycle();
  EXPECT_FALSE(cycle.reading.bus_ok);
  for (int pin : kOutputPins) EXPECT_FALSE(r.chip.drives_high(pin)) << pin;
}

TEST(ControlLoop, FW_S06_time_alone_sends_no_heartbeat) {
  // Never by a timer: without a cycle no pulse, however much time passes.
  Rig r;
  r.next();
  ASSERT_EQ(r.pin.pulses.size(), 1u);
  for (int i = 0; i < 100; ++i) {
    r.clock.now += kPeriodUs;
    (void)r.loop.next_cycle_us();
  }
  EXPECT_EQ(r.pin.pulses.size(), 1u);
}

TEST(ControlLoop, FW_S06_cycle_that_hangs_sends_no_heartbeat) {
  // At every transfer of the cycle: the reading, then the writes.
  Rig counter;
  const int before = counter.bus.transfers;
  counter.loop.run_cycle();
  const int transfers = counter.bus.transfers - before;
  ASSERT_GT(transfers, 0);

  for (int at = 0; at < transfers; ++at) {
    SCOPED_TRACE(at);
    Rig r;
    r.next();  // one good cycle first
    ASSERT_EQ(r.pin.pulses.size(), 1u);
    r.bus.hang_at = r.bus.transfers + at;
    r.clock.now = r.loop.next_cycle_us();
    EXPECT_THROW(r.loop.run_cycle(), Hang);
    EXPECT_EQ(r.pin.pulses.size(), 1u);
  }
}

TEST(ControlLoop, FW_S06_cycle_without_the_mcp23017_sends_no_heartbeat) {
  // A dead bus: the reading fails, and the error is not handled yet (FW-S25
  // comes with #340), so the cycle is not complete.
  Rig r;
  r.chip.dead = true;
  for (int i = 0; i < 8; ++i) {
    const Cycle cycle = r.next();
    EXPECT_FALSE(cycle.reading.bus_ok);
    EXPECT_EQ(cycle.incomplete, Incomplete::kMcp23017Reading);
    EXPECT_FALSE(cycle.heartbeat);
  }
  EXPECT_TRUE(r.pin.pulses.empty());
}

TEST(ControlLoop, FW_S06_single_i2c_error_in_the_reading_sends_no_heartbeat) {
  // At every transfer of the reading.
  Rig counter;
  const int before = counter.bus.transfers;
  counter.driver.read_and_compare();
  const int reading_transfers = counter.bus.transfers - before;

  for (int failing = 0; failing < reading_transfers; ++failing) {
    SCOPED_TRACE(failing);
    Rig r;
    r.chip.failing_transfers = {r.chip.transfers + failing};
    const Cycle cycle = r.loop.run_cycle();
    EXPECT_EQ(cycle.incomplete, Incomplete::kMcp23017Reading);
    EXPECT_TRUE(r.pin.pulses.empty());
  }
}

TEST(ControlLoop, FW_S06_failed_write_of_the_outputs_sends_no_heartbeat) {
  for (int failing = 0; failing < 2; ++failing) {  // OLATA, OLATB
    SCOPED_TRACE(failing);
    Rig r;
    // The writes come after the reading.
    SimulatedMcp23017 counter;
    Mcp23017 counting_driver(counter);
    ASSERT_TRUE(counting_driver.set_up());
    const int before = counter.transfers;
    counting_driver.read_and_compare();
    const int reading_transfers = counter.transfers - before;
    r.chip.failing_transfers = {r.chip.transfers + reading_transfers + failing};
    const Cycle cycle = r.loop.run_cycle();
    EXPECT_TRUE(cycle.reading.ok());
    EXPECT_EQ(cycle.incomplete, Incomplete::kMcp23017Write);
    EXPECT_TRUE(r.pin.pulses.empty());
  }
}

TEST(ControlLoop, FW_S06_deviation_of_the_mcp23017_sends_no_heartbeat) {
  // FW-S27: an output at the other level, a wrong direction, a wrong pull-up,
  // an inverted input and IOCON. Not handled until FW-S25.
  const std::vector<std::function<void(SimulatedMcp23017&)>> faults = {
      [](SimulatedMcp23017& c) { c.force(kGpa0, true); },
      [](SimulatedMcp23017& c) { c.disturb(IODIRB, 0xCF); },
      [](SimulatedMcp23017& c) { c.disturb(GPPUB, 0x0F); },
      [](SimulatedMcp23017& c) { c.disturb(IPOLB, 0x04); },
      [](SimulatedMcp23017& c) { c.disturb(IOCON, 0x20); },
  };
  for (std::size_t i = 0; i < faults.size(); ++i) {
    SCOPED_TRACE(i);
    Rig r;
    faults[i](r.chip);
    const Cycle cycle = r.next();
    EXPECT_TRUE(cycle.reading.bus_ok);
    EXPECT_FALSE(cycle.reading.ok());
    EXPECT_EQ(cycle.incomplete, Incomplete::kMcp23017Reading);
    EXPECT_TRUE(r.pin.pulses.empty());
  }
}

TEST(ControlLoop, FW_S06_failed_set_up_sends_no_heartbeat) {
  SimulatedMcp23017 chip;
  Bus bus(chip);
  Mcp23017 driver(bus);
  chip.dead = true;
  ASSERT_FALSE(driver.set_up());
  chip.dead = false;  // answers again, but it is not set up
  TestClock clock;
  TestPin pin(clock);
  ControlLoop loop(driver, clock, pin);
  for (int i = 0; i < 4; ++i) {
    clock.now = loop.next_cycle_us();
    const Cycle cycle = loop.run_cycle();
    EXPECT_FALSE(cycle.reading.set_up);
    EXPECT_NE(cycle.incomplete, Incomplete::kNo);
  }
  EXPECT_TRUE(pin.pulses.empty());
}

TEST(ControlLoop, FW_S06_heartbeat_comes_back_when_the_fault_is_gone) {
  Rig r;
  r.next();
  r.chip.force(kGpa0, true);
  r.next();
  r.next();
  EXPECT_EQ(r.pin.pulses.size(), 1u);
  r.chip.release(kGpa0);
  const Cycle cycle = r.next();
  EXPECT_TRUE(cycle.heartbeat);
  EXPECT_EQ(r.pin.pulses.size(), 2u);
}

TEST(ControlLoop, FW_S06_pulse_that_is_not_taken_counts_as_none) {
  // Time passes during the cycle, so that the start of the cycle and the
  // moment of the pulse differ.
  Rig r;
  r.bus.before_transfer = [&r] { r.clock.now += 1'000; };
  r.clock.now = 1'000'000;
  r.pin.works = false;
  const Cycle cycle = r.loop.run_cycle();
  EXPECT_TRUE(cycle.pulse_failed);
  EXPECT_FALSE(cycle.heartbeat);
  // The next cycle waits from the start of this one, not from a heartbeat
  // that never was, and then sends it.
  EXPECT_EQ(r.loop.next_cycle_us(), 1'000'000u + kPeriodUs);
  r.pin.works = true;
  r.clock.now = r.loop.next_cycle_us();
  EXPECT_TRUE(r.loop.run_cycle().heartbeat);
}

// --- FW-S06, WD-01: the spacing ---------------------------------------------

TEST(ControlLoop, FW_S06_first_cycle_runs_at_once) {
  // FW-S07: the first heartbeat must come early, the loop does not wait.
  Rig r;
  r.clock.now = 123'000;
  EXPECT_EQ(r.loop.next_cycle_us(), 0u);
  EXPECT_TRUE(r.loop.run_cycle().heartbeat);
  EXPECT_EQ(r.pin.pulses.front(), 123'000u);
}

TEST(ControlLoop, FW_S06_heartbeat_every_250_ms) {
  Rig r;
  for (int i = 0; i < 40; ++i) r.next();
  ASSERT_EQ(r.pin.pulses.size(), 40u);
  for (std::size_t i = 1; i < r.pin.pulses.size(); ++i) {
    EXPECT_EQ(r.pin.pulses[i] - r.pin.pulses[i - 1], kPeriodUs);
  }
}

TEST(ControlLoop, FW_S06_cycles_too_early_send_no_second_heartbeat) {
  // Whatever the hardware side does: two heartbeats are never closer than
  // 250 ms, so WD-01 never sees one closer than 100 ms.
  Rig r;
  for (int i = 0; i < 200; ++i) {
    r.loop.run_cycle();
    r.clock.now += 10'000;  // every 10 ms
  }
  ASSERT_GE(r.pin.pulses.size(), 2u);
  for (std::size_t i = 1; i < r.pin.pulses.size(); ++i) {
    EXPECT_GE(r.pin.pulses[i] - r.pin.pulses[i - 1], kPeriodUs);
  }
}

TEST(ControlLoop, FW_S06_held_up_cycle_does_not_bring_two_heartbeats_close) {
  // A cycle held up before its heartbeat (e.g. by a write to the flash): the
  // next cycle waits from that heartbeat, not from its planned start.
  for (std::uint64_t stall : {1'000ull, 100'000ull, 240'000ull, 600'000ull}) {
    SCOPED_TRACE(stall);
    Rig r;
    r.next();
    // Hold up the second cycle at its last transfer.
    Rig counter;
    const int before = counter.bus.transfers;
    counter.loop.run_cycle();
    const int per_cycle = counter.bus.transfers - before;
    const int stall_at = r.bus.transfers + per_cycle - 1;
    r.bus.before_transfer = [&r, stall, stall_at] {
      if (r.bus.transfers == stall_at) r.clock.now += stall;
    };
    r.next();
    r.bus.before_transfer = nullptr;
    r.next();
    ASSERT_EQ(r.pin.pulses.size(), 3u);
    EXPECT_GE(r.pin.pulses[1] - r.pin.pulses[0], kPeriodUs);
    EXPECT_GE(r.pin.pulses[2] - r.pin.pulses[1], kPeriodUs);
    EXPECT_GE(r.pin.pulses[2] - r.pin.pulses[1], kWd01MinSpacingUs);
    // And it does not wait longer than one period after it.
    EXPECT_EQ(r.pin.pulses[2] - r.pin.pulses[1], kPeriodUs);
  }
}

TEST(ControlLoop, FW_S06_held_up_start_of_the_pulse_does_not_bring_the_next_one_close) {
  // #394: the task is held up after the cycle read the clock for its
  // heartbeat and before the pulse starts (e.g. while the other core writes
  // the flash). The pulse goes out late; the next one still keeps 250 ms
  // from it, and so far more than the 100 ms of WD-01.
  for (std::uint64_t stall : {1'000ull, 150'000ull, 200'000ull, 249'000ull, 600'000ull}) {
    SCOPED_TRACE(stall);
    Rig r;
    r.next();
    r.pin.on_pulse = [&r, stall] {
      r.clock.now += stall;
      r.pin.on_pulse = nullptr;
    };
    r.next();
    r.next();
    ASSERT_EQ(r.pin.pulses.size(), 3u);
    EXPECT_GE(r.pin.pulses[1] - r.pin.pulses[0], kPeriodUs);
    EXPECT_GE(r.pin.pulses[2] - r.pin.pulses[1], kPeriodUs);
    EXPECT_GE(r.pin.pulses[2] - r.pin.pulses[1], kWd01MinSpacingUs);
  }
}

TEST(ControlLoop, FW_S06_cycles_of_varying_length_keep_the_spacing) {
  // Each cycle takes between 0 and 50 ms. The spacing stays at least 250 ms
  // and the gap far below the 1 s of FW-S08.
  Rig r;
  std::uint64_t seed = 1;
  r.bus.before_transfer = [&r, &seed] {
    seed = seed * 6364136223846793005ull + 1442695040888963407ull;
    r.clock.now += (seed >> 33) % 6'000;  // up to 6 ms per transfer
  };
  for (int i = 0; i < 200; ++i) r.next();
  ASSERT_EQ(r.pin.pulses.size(), 200u);
  for (std::size_t i = 1; i < r.pin.pulses.size(); ++i) {
    const std::uint64_t spacing = r.pin.pulses[i] - r.pin.pulses[i - 1];
    EXPECT_GE(spacing, kPeriodUs);
    EXPECT_LT(spacing, kFwS08MaxGapUs);
  }
}

TEST(ControlLoop, FW_S06_constants_match_the_rows) {
  EXPECT_EQ(logic::control_loop::kHeartbeatPeriodUs, kPeriodUs);
  EXPECT_EQ(logic::control_loop::kHeartbeatPulseUs, 5'000u);
}
