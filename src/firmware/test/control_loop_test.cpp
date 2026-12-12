// Unit tests of the control loop (FW-S06, with FW-S25 in the cycle) against a
// simulated MCP23017, a simulated clock and a simulated heartbeat pin. The
// values are written out from the rows FW-S06, FW-S25 and WD-01, not taken
// from control_loop.h.
#include <gtest/gtest.h>

#include <cstdint>
#include <functional>
#include <vector>

#include "fw_s25_doubles.h"
#include "logic/control_loop.h"
#include "logic/mcp23017.h"
#include "logic/mcp23017_supervisor.h"
#include "simulated_mcp23017.h"

using logic::control_loop::Clock;
using logic::control_loop::ControlLoop;
using logic::control_loop::Cycle;
using logic::control_loop::HeartbeatPin;
using logic::control_loop::Incomplete;
using logic::mcp23017::Cause;
using logic::mcp23017::Mcp23017;
using logic::mcp23017::State;
using logic::mcp23017::Supervisor;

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

// A set-up MCP23017 and the loop on it, at time 0. `after_restart`: the
// start after the restart of FW-S25.
struct Rig {
  explicit Rig(bool after_restart = false)
      : supervisor(driver, recovery, shutdown, note, after_restart) {
    EXPECT_TRUE(driver.set_up());
  }
  SimulatedMcp23017 chip;
  Bus bus{chip};
  Mcp23017 driver{bus};
  CallLog log;
  TestBusRecovery recovery{log};
  TestShutdown shutdown{log};
  TestNote note{log};
  Supervisor supervisor;
  TestClock clock;
  TestPin pin{clock};
  ControlLoop loop{driver, supervisor, clock, pin};

  // Waits for the next cycle as the hardware side does, then runs it.
  Cycle next() {
    if (clock.now < loop.next_cycle_us()) clock.now = loop.next_cycle_us();
    return loop.run_cycle();
  }
};

// The transfers of one set-up of FW-S05.
int set_up_transfers() {
  SimulatedMcp23017 chip;
  Mcp23017 driver(chip);
  const int before = chip.transfers;
  EXPECT_TRUE(driver.set_up());
  return chip.transfers - before;
}

// The transfers of one reading of FW-S27.
int reading_transfers() {
  SimulatedMcp23017 chip;
  Mcp23017 driver(chip);
  EXPECT_TRUE(driver.set_up());
  const int before = chip.transfers;
  driver.read_and_compare();
  return chip.transfers - before;
}

}  // namespace

// --- FW-S06: the heartbeat only from a complete loop cycle -----------------

TEST(ControlLoop, FW_S06_complete_cycle_sends_one_heartbeat_as_its_last_step) {
  Rig r;
  int transfers_at_pulse = -1;
  r.pin.on_pulse = [&r, &transfers_at_pulse] { transfers_at_pulse = r.bus.transfers; };
  const int before = r.bus.transfers;
  const Cycle cycle = r.loop.run_cycle();
  EXPECT_EQ(cycle.incomplete, Incomplete::kNo);
  EXPECT_TRUE(cycle.mcp.reading.ok());
  EXPECT_TRUE(cycle.outputs_set);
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
  ASSERT_TRUE(cycle.mcp.reading.inputs.has_value());
  EXPECT_EQ(*cycle.mcp.reading.inputs, 1u << 10);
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
  // register that turned over by itself (a load on) is switched off in the
  // same cycle that finds it: FW-S25 sets the MCP23017 up again, outputs
  // first (FW-S05). The same after a reading with an I2C error.
  for (int pin : kOutputPins) {
    SCOPED_TRACE(pin);
    Rig r;
    r.chip.disturb(pin < 8 ? OLATA : OLATB, static_cast<std::uint8_t>(1u << (pin % 8)));
    ASSERT_TRUE(r.chip.drives_high(pin));
    const Cycle cycle = r.loop.run_cycle();
    EXPECT_EQ(cycle.mcp.confirmed, Cause::kOutput);
    EXPECT_TRUE(cycle.mcp.set_up_again);
    EXPECT_EQ(r.shutdown.main_switch, 1);
    EXPECT_FALSE(r.chip.drives_high(pin));
  }
  Rig r;
  r.chip.disturb(OLATA, 0x01);  // the CO2 valve
  r.chip.failing_transfers = {r.chip.transfers};  // the first transfer of the reading
  const Cycle cycle = r.loop.run_cycle();
  EXPECT_TRUE(cycle.mcp.repeated);
  EXPECT_TRUE(cycle.mcp.set_up_again);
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

TEST(ControlLoop, FW_S06_FW_S25_cycle_without_the_mcp23017_sends_no_heartbeat) {
  // A dead bus: confirmed, the set-up fails, FW-S25 stops the heartbeats on
  // purpose until the watchdog resets. Also after good cycles before it, and
  // also when the bus answers again.
  Rig r;
  r.next();
  ASSERT_EQ(r.pin.pulses.size(), 1u);
  r.chip.dead = true;
  const Cycle first = r.next();
  EXPECT_EQ(first.mcp.confirmed, Cause::kConnection);
  EXPECT_TRUE(first.mcp.reset_requested);
  EXPECT_EQ(first.incomplete, Incomplete::kMcp23017Reset);
  EXPECT_FALSE(first.heartbeat);
  for (int i = 0; i < 8; ++i) {
    if (i == 4) r.chip.dead = false;
    const Cycle cycle = r.next();
    EXPECT_EQ(cycle.incomplete, Incomplete::kMcp23017Reset);
    EXPECT_FALSE(cycle.heartbeat);
    EXPECT_FALSE(cycle.outputs_set);
  }
  EXPECT_EQ(r.pin.pulses.size(), 1u);
}

TEST(ControlLoop, FW_S25_single_i2c_error_in_the_reading_still_sends_the_heartbeat) {
  // At every transfer of the reading: the repeat is fine, a single error.
  const int transfers = reading_transfers();
  for (int failing = 0; failing < transfers; ++failing) {
    SCOPED_TRACE(failing);
    Rig r;
    r.chip.failing_transfers = {r.chip.transfers + failing};
    const Cycle cycle = r.loop.run_cycle();
    EXPECT_TRUE(cycle.mcp.repeated);
    EXPECT_EQ(cycle.mcp.confirmed, Cause::kNone);
    EXPECT_TRUE(cycle.outputs_set);
    EXPECT_EQ(cycle.incomplete, Incomplete::kNo);
    EXPECT_EQ(r.pin.pulses.size(), 1u);
    EXPECT_EQ(r.shutdown.main_switch, 0);
  }
}

TEST(ControlLoop, FW_S25_failed_write_of_the_outputs_is_written_again_then_read) {
  // #340: the write comes after the reading. A write that fails is written
  // once more and read back: a single error, the heartbeat goes.
  for (int failing = 0; failing < 2; ++failing) {  // OLATA, OLATB
    SCOPED_TRACE(failing);
    Rig r;
    r.chip.failing_transfers = {r.chip.transfers + reading_transfers() + failing};
    const int before = r.bus.transfers;
    const Cycle cycle = r.loop.run_cycle();
    EXPECT_FALSE(cycle.outputs_set);
    EXPECT_FALSE(cycle.mcp.repeated);
    EXPECT_TRUE(cycle.write_failed);
    EXPECT_TRUE(cycle.after_write.repeated);
    EXPECT_TRUE(cycle.after_write.reading.ok());
    EXPECT_EQ(cycle.after_write.confirmed, Cause::kNone);
    // The reading, two writes, two writes again, the reading after them.
    EXPECT_EQ(r.bus.transfers - before, 2 * reading_transfers() + 4);
    EXPECT_EQ(r.shutdown.main_switch, 0);
    EXPECT_TRUE(cycle.heartbeat);
  }
  // A write that fails and leaves loads on: the second write switches them
  // off, nothing else happens.
  for (int failing = 0; failing < 2; ++failing) {
    SCOPED_TRACE(failing);
    Rig r;
    ASSERT_TRUE(r.driver.write_outputs(0xFFFF));  // every load on
    r.chip.failing_transfers = {r.chip.transfers + reading_transfers() + failing};
    const Cycle cycle = r.loop.run_cycle();
    EXPECT_TRUE(cycle.write_failed);
    EXPECT_EQ(cycle.after_write.confirmed, Cause::kNone);
    EXPECT_EQ(r.shutdown.main_switch, 0);
    for (int pin : kOutputPins) EXPECT_FALSE(r.chip.drives_high(pin)) << pin;
    EXPECT_TRUE(cycle.heartbeat);
  }
}

TEST(ControlLoop, FW_S25_write_that_fails_twice_switches_off_and_sets_up_again) {
  // The first and the second write fail (each at OLATA), with loads on from
  // before: confirmed, cause connection, main switch off, set up again with
  // every output off, then the heartbeat.
  Rig r;
  ASSERT_TRUE(r.driver.write_outputs(0xFFFF));  // every load on
  const int write_at = r.chip.transfers + reading_transfers();
  r.chip.failing_transfers = {write_at, write_at + 2};
  const Cycle cycle = r.loop.run_cycle();
  EXPECT_TRUE(cycle.write_failed);
  EXPECT_EQ(cycle.after_write.confirmed, Cause::kConnection);
  EXPECT_EQ(r.shutdown.main_switch, 1);
  EXPECT_EQ(r.recovery.count, 1);
  EXPECT_TRUE(cycle.after_write.set_up_again_ok);
  EXPECT_TRUE(cycle.after_write.alarm_ended);
  for (int pin : kOutputPins) EXPECT_FALSE(r.chip.drives_high(pin)) << pin;
  EXPECT_TRUE(cycle.heartbeat);
}

TEST(ControlLoop, FW_S25_write_error_after_a_confirmed_error_keeps_both_steps) {
  // The reading and its repeat fail (each at its first transfer): confirmed,
  // set up again, read back fine. Then the write of OLATA fails, the reading
  // after it is fine. The alarm and the set-up of the first part stay in the
  // cycle, so that the console shows them.
  Rig r;
  const int t = r.chip.transfers;
  r.chip.failing_transfers = {t, t + 1, t + 2 + set_up_transfers() + reading_transfers()};
  const Cycle cycle = r.loop.run_cycle();
  EXPECT_EQ(cycle.mcp.confirmed, Cause::kConnection);
  EXPECT_TRUE(cycle.mcp.set_up_again_ok);
  EXPECT_TRUE(cycle.mcp.alarm_ended);
  EXPECT_TRUE(cycle.write_failed);
  EXPECT_TRUE(cycle.after_write.repeated);
  EXPECT_EQ(cycle.after_write.confirmed, Cause::kNone);
  EXPECT_EQ(r.shutdown.main_switch, 1);
  EXPECT_TRUE(cycle.heartbeat);
}

TEST(ControlLoop, FW_S25_write_error_with_a_dead_bus_after_it_stops_the_heartbeats) {
  // The reading is fine, the bus dies at the write: the reading after it
  // confirms, the set-up fails, FW-S25 waits for the reset. No heartbeat,
  // although the first part of the cycle was fine.
  Rig r;
  r.next();
  const int write_at = r.bus.transfers + reading_transfers();
  r.bus.before_transfer = [&r, write_at] {
    if (r.bus.transfers == write_at) r.chip.dead = true;
  };
  const Cycle cycle = r.next();
  EXPECT_TRUE(cycle.mcp.done);
  EXPECT_TRUE(cycle.write_failed);
  EXPECT_EQ(cycle.after_write.confirmed, Cause::kConnection);
  EXPECT_TRUE(cycle.after_write.reset_requested);
  EXPECT_EQ(cycle.incomplete, Incomplete::kMcp23017Reset);
  EXPECT_FALSE(cycle.heartbeat);
  EXPECT_EQ(r.pin.pulses.size(), 1u);
}

TEST(ControlLoop, FW_S25_write_error_after_coming_back_keeps_the_end_of_the_alarm) {
  // Out of the loop cycle after the restart, the retry works, then the write
  // of OLATA fails and the reading after it is fine: the end of the alarm
  // stays in the cycle.
  Rig r(/*after_restart=*/true);
  r.chip.dead = true;
  ASSERT_TRUE(r.next().mcp.left_the_loop);
  r.chip.dead = false;
  // No transfer until the retry: its set-up, its reading back, then the write.
  r.chip.failing_transfers = {r.chip.transfers + set_up_transfers() + reading_transfers()};
  bool back = false;
  for (int i = 0; i < 300 && !back; ++i) {
    const Cycle cycle = r.next();
    if (!cycle.mcp.alarm_ended) continue;
    back = true;
    EXPECT_TRUE(cycle.write_failed);
    EXPECT_TRUE(cycle.after_write.repeated);
    EXPECT_EQ(cycle.after_write.confirmed, Cause::kNone);
    EXPECT_TRUE(cycle.heartbeat);
  }
  EXPECT_TRUE(back);
  EXPECT_EQ(r.supervisor.state(), State::kRunning);
}

TEST(ControlLoop, FW_S25_deviation_that_a_set_up_fixes_keeps_the_heartbeat) {
  // FW-S27: a wrong direction, a wrong pull-up, an inverted input and IOCON.
  // Handled in the same cycle: the cycle counts as complete (FW-S06).
  const std::vector<std::function<void(SimulatedMcp23017&)>> faults = {
      [](SimulatedMcp23017& c) { c.disturb(IODIRB, 0xCF); },
      [](SimulatedMcp23017& c) { c.disturb(GPPUB, 0x0F); },
      [](SimulatedMcp23017& c) { c.disturb(IPOLB, 0x04); },
      [](SimulatedMcp23017& c) { c.disturb(IOCON, 0x20); },
      [](SimulatedMcp23017& c) { c.disturb(IOCON, 0x80); },
  };
  for (std::size_t i = 0; i < faults.size(); ++i) {
    SCOPED_TRACE(i);
    Rig r;
    faults[i](r.chip);
    const Cycle cycle = r.next();
    EXPECT_EQ(cycle.mcp.confirmed, Cause::kConfiguration);
    EXPECT_TRUE(cycle.mcp.set_up_again_ok);
    EXPECT_TRUE(cycle.mcp.main_switch_off);
    EXPECT_EQ(cycle.incomplete, Incomplete::kNo);
    EXPECT_EQ(r.pin.pulses.size(), 1u);
  }
}

TEST(ControlLoop, FW_S25_deviation_that_stays_stops_the_heartbeats) {
  // An output held at the other level: the set-up does not fix it, the
  // watchdog must reset.
  Rig r;
  r.next();
  r.chip.force(kGpa0, true);
  const Cycle cycle = r.next();
  EXPECT_EQ(cycle.mcp.confirmed, Cause::kOutput);
  EXPECT_FALSE(cycle.mcp.set_up_again_ok);
  EXPECT_EQ(cycle.incomplete, Incomplete::kMcp23017Reset);
  // Until the reset nothing is written any more, also when the pin is
  // released: no levels behind a reading that is not ok (e.g. IOCON.BANK = 1).
  r.chip.writes.clear();
  r.chip.release(kGpa0);
  for (int i = 0; i < 4; ++i) {
    const Cycle later = r.next();
    EXPECT_FALSE(later.heartbeat);
    EXPECT_FALSE(later.outputs_set);
  }
  EXPECT_TRUE(r.chip.writes.empty());
  EXPECT_EQ(r.pin.pulses.size(), 1u);
}

TEST(ControlLoop, FW_S06_failed_set_up_sends_no_heartbeat_through_the_reading_alone) {
  // The set-up of FW-S05 at the start failed, the chip answers again with
  // registers that look right. The reading alone is not enough: the heartbeat
  // comes only after FW-S25 has set it up again, and never if that fails.
  for (bool set_up_again_works : {true, false}) {
    SCOPED_TRACE(set_up_again_works);
    SimulatedMcp23017 chip;
    Bus bus(chip);
    Mcp23017 driver(bus);
    chip.dead = true;
    ASSERT_FALSE(driver.set_up());
    chip.dead = false;
    CallLog log;
    TestBusRecovery recovery(log);
    TestShutdown shutdown(log);
    TestNote note(log);
    Supervisor supervisor(driver, recovery, shutdown, note, false);
    TestClock clock;
    TestPin pin(clock);
    ControlLoop loop(driver, supervisor, clock, pin);
    // The first write of the set-up again: after the reading and its repeat.
    if (!set_up_again_works) chip.failing_transfers = {chip.transfers + 2 * reading_transfers()};
    const Cycle cycle = loop.run_cycle();
    EXPECT_FALSE(cycle.mcp.confirmed_reading.set_up);
    EXPECT_TRUE(cycle.mcp.set_up_again);
    EXPECT_EQ(recovery.count, 1);
    EXPECT_EQ(cycle.heartbeat, set_up_again_works);
    EXPECT_EQ(pin.pulses.size(), set_up_again_works ? 1u : 0u);
  }
}

TEST(ControlLoop, FW_S06_FW_S25_out_of_the_loop_cycle_the_heartbeats_go_on) {
  // After the restart of FW-S25 the bus is still dead: the MCP23017 is no
  // longer part of the complete cycle, the heartbeats go on without it, the
  // outputs are not written. When it answers again it is part of it again.
  Rig r(/*after_restart=*/true);
  r.chip.dead = true;
  const Cycle first = r.next();
  EXPECT_TRUE(first.mcp.left_the_loop);
  EXPECT_TRUE(first.heartbeat);
  for (int i = 0; i < 100; ++i) {
    const Cycle cycle = r.next();
    EXPECT_TRUE(cycle.heartbeat);
    EXPECT_FALSE(cycle.outputs_set);
    EXPECT_TRUE(cycle.mcp.main_switch_off);
  }
  EXPECT_EQ(r.supervisor.state(), State::kOutOfLoop);
  r.chip.dead = false;
  bool back = false;
  for (int i = 0; i < 300 && !back; ++i) back = r.next().mcp.alarm_ended;
  ASSERT_TRUE(back);
  const Cycle cycle = r.next();
  EXPECT_TRUE(cycle.outputs_set);
  EXPECT_FALSE(cycle.mcp.main_switch_off);
  EXPECT_TRUE(cycle.heartbeat);
  for (std::size_t i = 1; i < r.pin.pulses.size(); ++i) {
    EXPECT_EQ(r.pin.pulses[i] - r.pin.pulses[i - 1], kPeriodUs);
  }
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
