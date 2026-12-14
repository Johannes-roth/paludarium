// Unit tests of the main switch at the start (FW-S13 with E249, FW-S14,
// FW-S17) and of the first load behind it, the CO2 valve (FW-O02), in the
// control loop, against a simulated MCP23017, a simulated
// clock and a simulated circuit of the main switch: Q1, the transistors Q2
// (ESP32 side) and Q3 (watchdog side), the gate pull-up R1, and a watchdog
// that enables with the third heartbeat (WD-04). The values are written out
// from the rows and from MA3 of the failure analysis, not taken from
// main_switch.h.
#include <gtest/gtest.h>

#include <cstdint>
#include <optional>
#include <vector>

#include "fw_s25_doubles.h"
#include "logic/control_loop.h"
#include "logic/locks.h"
#include "logic/main_switch.h"
#include "logic/mcp23017.h"
#include "logic/mcp23017_supervisor.h"
#include "simulated_mcp23017.h"

using logic::control_loop::Clock;
using logic::control_loop::ControlLoop;
using logic::control_loop::Cycle;
using logic::control_loop::EnablePin;
using logic::control_loop::HeartbeatPin;
using logic::main_switch::MainSwitch;
using logic::mcp23017::Mcp23017;
using logic::mcp23017::Supervisor;

namespace {

// Connection table B09 and B20: GPB3 (bit 11) the enable of the watchdog,
// GPB6 (bit 14) the voltage behind the main switch.
constexpr int kGpb3 = 11;
constexpr int kGpb6 = 14;
// Connection table G48: GPA6 (bit 6), the feedback of the CO2 switch.
constexpr int kGpa6 = 6;
// FW-S13, MA3: +12V_SW off within approx. 10 s in steps 3 and 5.
constexpr std::uint64_t kTenSeconds = 10'000'000;
// FW-S13: steps 3 to 5 only with the enable within approx. 3 s.
constexpr std::uint64_t kThreeSeconds = 3'000'000;
// FW-S14: GPIO15 and GPB3 for longer than approx. 1 s: the main switch is on.
constexpr std::uint64_t kOneSecond = 1'000'000;

// The circuit of the main switch (connection table B, MA3). Q1 conducts when
// Q2 (GPIO15) and Q3 (the watchdog) both pull its gate. A shorted transistor
// always conducts, an open Q1 never. With R1 open the gate keeps its charge:
// once on, Q1 stays on. Without load +12V_SW stays up for `discharge_us`
// after Q1 goes off (FW-S14).
struct Circuit {
  bool q1_short = false;
  bool q1_open = false;
  bool q2_short = false;
  bool q3_short = false;
  bool r1_open = false;
  // WD-04: the watchdog enables with this heartbeat. 0: it enables from the
  // start (enable still on after a software restart, or a fault, E249).
  // -1: never (ATtiny missing or locked out).
  int enables_with_heartbeat = 3;
  // GPB3 without the watchdog, e.g. a wire to +3V3 (breadboard of E249).
  bool gpb3_wire = false;
  // Connection table G48: the CO2 switch shorted (M1), or the valve cable
  // pulled (or the coil open, F6 blown). Both read Low at GPA6.
  bool co2_switch_short = false;
  bool co2_cable_pulled = false;
  // The CO2 switch does not switch on (e.g. a D4184 at 3.3 V, #158).
  bool co2_switch_open = false;
  std::uint64_t discharge_us = 100'000;

  bool gpio15 = false;
  bool q1_on = false;
  bool voltage = false;
  std::uint64_t off_since_us = 0;
  std::size_t heartbeats = 0;

  bool enable() const {
    if (gpb3_wire) return true;
    if (enables_with_heartbeat < 0) return false;
    return heartbeats >= static_cast<std::size_t>(enables_with_heartbeat);
  }

  // Connection table G48: GPA6 High only while +12V_SW is up and pulls
  // `CO2−` up through the unpowered coil. Energized (`CO2−` at GND), a
  // pulled cable (R66 to GND) or the main switch off: Low.
  bool gpa6(bool gpa0_high) const {
    const bool energized = (gpa0_high && !co2_switch_open) || co2_switch_short;
    return voltage && !energized && !co2_cable_pulled;
  }

  void settle(std::uint64_t now) {
    const bool chain = (gpio15 || q2_short) && (enable() || q3_short);
    const bool on = !q1_open && (q1_short || chain || (r1_open && q1_on));
    if (on) {
      voltage = true;
    } else if (q1_on) {
      off_since_us = now;
    }
    q1_on = on;
    if (!on && voltage && now - off_since_us >= discharge_us) voltage = false;
  }
};

class TestClock final : public Clock {
 public:
  std::uint64_t now_us() override { return now; }
  std::uint64_t now = 0;
};

// Connection table G03: the CO2 valve at GPA0.
constexpr int kGpa0Co2 = 0;

// FW-O02: the day plan as the loop sees it, the end of the CO2 time.
class TestCo2Plan final : public logic::control_loop::Co2Plan {
 public:
  std::uint64_t co2_open_until_us() override { return until_us; }
  std::uint64_t until_us = 0;
};

// FW-S57: a simulated NVS for the locks. It outlives a Rig, so that a new
// Rig on it is a restart.
class TestLockStore final : public logic::locks::Store {
 public:
  bool load(std::uint16_t& bits) override {
    if (!stored) return false;
    bits = *stored;
    return true;
  }
  bool save(std::uint16_t bits) override {
    ++saves;
    if (!works) return false;
    stored = bits;
    return true;
  }
  std::optional<std::uint16_t> stored;
  bool works = true;
  int saves = 0;
};

struct Rig;

class TestHeartbeat final : public HeartbeatPin {
 public:
  explicit TestHeartbeat(Rig& r) : rig(r) {}
  bool send_pulse() override;
  Rig& rig;
};

class TestEnable final : public EnablePin {
 public:
  explicit TestEnable(Rig& r) : rig(r) {}
  void set(bool on) override;
  Rig& rig;
};

// What the whole start did, collected over the cycles.
struct Seen {
  std::uint8_t passed = 0;
  std::uint8_t failed = 0;
  std::uint8_t skipped = 0;
  bool warning_e249 = false;
  int incomplete = 0;
  bool done = false;
};

struct Rig {
  // `store`: the NVS of the locks, shared across a restart; without one the
  // Rig has its own.
  explicit Rig(bool after_power_on = true, TestLockStore* store = nullptr)
      : supervisor(driver, recovery, shutdown, note, false),
        main_switch(after_power_on),
        locks(store != nullptr ? *store : own_store) {
    EXPECT_TRUE(driver.set_up());
    locks.start();
    loop.attach_main_switch(main_switch, enable_pin);
    loop.attach_co2(co2_plan, locks);
  }
  SimulatedMcp23017 chip;
  Mcp23017 driver{chip};
  CallLog log;
  TestBusRecovery recovery{log};
  TestShutdown shutdown{log};
  TestNote note{log};
  Supervisor supervisor;
  TestClock clock;
  TestHeartbeat heartbeat{*this};
  TestEnable enable_pin{*this};
  ControlLoop loop{driver, supervisor, clock, heartbeat};
  MainSwitch main_switch;
  TestLockStore own_store;
  logic::locks::Locks locks;
  Circuit circuit;
  TestCo2Plan co2_plan;

  // GPIO15 at every heartbeat, and every change of GPIO15 with the number
  // of heartbeats sent before it.
  std::vector<bool> gpio15_at_heartbeat;
  struct Change {
    bool on;
    std::size_t heartbeats;
  };
  std::vector<Change> gpio15_changes;
  // Whether +12V_SW came up before step 4 switched GPIO15 on with the
  // enable.
  Seen seen;

  Cycle next() {
    if (clock.now < loop.next_cycle_us()) clock.now = loop.next_cycle_us();
    circuit.settle(clock.now);
    chip.set_outside(kGpb3, circuit.enable());
    chip.set_outside(kGpb6, circuit.voltage);
    chip.set_outside(kGpa6, circuit.gpa6(chip.drives_high(kGpa0Co2)));
    const Cycle cycle = loop.run_cycle();
    const auto& ev = cycle.main_switch;
    seen.passed |= ev.passed;
    seen.failed |= ev.failed;
    seen.skipped |= ev.skipped;
    seen.warning_e249 |= ev.enables_without_heartbeats;
    seen.incomplete += ev.incomplete ? 1 : 0;
    seen.done |= ev.done;
    return cycle;
  }
  void run_for(std::uint64_t us) {
    const std::uint64_t until = clock.now + us;
    while (clock.now < until) next();
  }
  void run_until_done(std::uint64_t at_most_us = 30'000'000) {
    const std::uint64_t until = clock.now + at_most_us;
    while (!main_switch.self_test_done() && clock.now < until) next();
  }
};

bool TestHeartbeat::send_pulse() {
  rig.gpio15_at_heartbeat.push_back(rig.circuit.gpio15);
  ++rig.circuit.heartbeats;
  rig.circuit.settle(rig.clock.now);
  return true;
}

void TestEnable::set(bool on) {
  if (on != rig.circuit.gpio15) rig.gpio15_changes.push_back({on, rig.circuit.heartbeats});
  rig.circuit.gpio15 = on;
  rig.circuit.settle(rig.clock.now);
}

using logic::main_switch::step_bit;
constexpr std::uint8_t kAllSteps = 0x1F;

}  // namespace

// --- FW-S13: the five steps of MA3 -----------------------------------------

TEST(MainSwitch, FW_S13_healthy_circuit_passes_all_five_steps_then_gpio15_stays_on) {
  Rig r;
  r.run_until_done();
  EXPECT_EQ(r.seen.passed, kAllSteps);
  EXPECT_EQ(r.seen.failed, 0);
  EXPECT_EQ(r.seen.skipped, 0);
  EXPECT_EQ(r.seen.incomplete, 0);
  EXPECT_FALSE(r.seen.warning_e249);
  // The order of MA3: on (step 2), off, on (step 4), off (step 5), on.
  ASSERT_EQ(r.gpio15_changes.size(), 5u);
  for (std::size_t i = 0; i < 5; ++i) EXPECT_EQ(r.gpio15_changes[i].on, i % 2 == 0) << i;
  r.run_for(5 * kOneSecond);
  EXPECT_TRUE(r.circuit.gpio15);
  EXPECT_TRUE(r.circuit.voltage);
}

TEST(MainSwitch, FW_S13_step_2_switches_gpio15_off_before_the_third_heartbeat) {
  // WD-04: the watchdog enables with the third heartbeat. Step 2 is GPIO15
  // on with the watchdog off: GPIO15 must be on with at most the second.
  Rig r;
  r.run_until_done();
  ASSERT_GE(r.gpio15_changes.size(), 2u);
  EXPECT_TRUE(r.gpio15_changes[0].on);
  EXPECT_LE(r.gpio15_changes[0].heartbeats, 1u);
  EXPECT_FALSE(r.gpio15_changes[1].on);
  EXPECT_LE(r.gpio15_changes[1].heartbeats, 2u);
  ASSERT_GE(r.gpio15_at_heartbeat.size(), 3u);
  EXPECT_FALSE(r.gpio15_at_heartbeat[2]);
}

TEST(MainSwitch, FW_S13_step_1_finds_q1_shorted_warning_and_operation_continues) {
  // E256: voltage at GPB6 when step 2 no longer fits fails step 1.
  Rig r;
  r.circuit.q1_short = true;
  r.run_until_done();
  EXPECT_TRUE(r.seen.failed & step_bit(1));
  EXPECT_FALSE(r.seen.failed & step_bit(4));  // no alarm
  EXPECT_TRUE(r.main_switch.self_test_done());
  r.run_for(kOneSecond);
  EXPECT_TRUE(r.circuit.gpio15);
}

TEST(MainSwitch, FW_S13_step_1_finds_q2_and_q3_both_shorted) {
  Rig r;
  r.circuit.q2_short = true;
  r.circuit.q3_short = true;
  r.run_until_done();
  EXPECT_TRUE(r.seen.failed & step_bit(1));
}

TEST(MainSwitch, FW_S13_step_2_finds_q3_shorted) {
  Rig r;
  r.circuit.q3_short = true;
  r.run_until_done();
  EXPECT_EQ(r.seen.failed, step_bit(2));
  EXPECT_TRUE(r.seen.passed & step_bit(1));
}

TEST(MainSwitch, FW_S13_step_2_finds_a_watchdog_that_enables_too_early_without_e249_warning) {
  // "Enabled" only after the first heartbeat gives no warning of E249.
  Rig r;
  r.circuit.enables_with_heartbeat = 1;
  r.run_until_done();
  EXPECT_TRUE(r.seen.failed & step_bit(2));
  EXPECT_FALSE(r.seen.warning_e249);
}

TEST(MainSwitch, FW_S13_step_3_finds_q2_shorted) {
  Rig r;
  r.circuit.q2_short = true;
  r.run_until_done();
  EXPECT_TRUE(r.seen.failed & step_bit(3));
  // Step 5 fails too: with the enable on, a shorted Q2 holds Q1 on.
  EXPECT_TRUE(r.seen.failed & step_bit(5));
  EXPECT_EQ(r.seen.failed & (step_bit(1) | step_bit(2) | step_bit(4)), 0);
}

TEST(MainSwitch, FW_S13_step_3_waits_approx_10_s_before_it_fails) {
  Rig r;
  r.circuit.q2_short = true;
  std::uint64_t failed_at = 0;
  std::uint64_t enable_seen_at = 0;
  while (!r.main_switch.self_test_done() && r.clock.now < 30'000'000) {
    const Cycle c = r.next();
    if (enable_seen_at == 0 && r.circuit.enable()) enable_seen_at = r.clock.now;
    if (c.main_switch.failed & step_bit(3)) failed_at = r.clock.now;
  }
  ASSERT_NE(failed_at, 0u);
  EXPECT_GE(failed_at - enable_seen_at, kTenSeconds - 250'000);
  EXPECT_LE(failed_at - enable_seen_at, kTenSeconds + 500'000);
}

TEST(MainSwitch, FW_S13_step_4_finds_q1_open_as_alarm_and_operation_continues) {
  Rig r;
  r.circuit.q1_open = true;
  r.run_until_done();
  EXPECT_EQ(r.seen.failed, step_bit(4));
  // E9: +12V_SW was never up, step 5 tested nothing.
  EXPECT_EQ(r.seen.skipped, step_bit(5));
  EXPECT_FALSE(r.seen.passed & step_bit(5));
  r.run_for(kOneSecond);
  EXPECT_TRUE(r.circuit.gpio15);
}

TEST(MainSwitch, FW_S13_step_5_finds_r1_open_after_approx_10_s) {
  Rig r;
  r.circuit.r1_open = true;
  std::uint64_t step4_at = 0;
  std::uint64_t failed_at = 0;
  while (!r.main_switch.self_test_done() && r.clock.now < 30'000'000) {
    const Cycle c = r.next();
    if (c.main_switch.passed & step_bit(4)) step4_at = r.clock.now;
    if (c.main_switch.failed & step_bit(5)) failed_at = r.clock.now;
  }
  EXPECT_EQ(r.seen.failed, step_bit(5));
  ASSERT_NE(step4_at, 0u);
  EXPECT_GE(failed_at - step4_at, kTenSeconds);
  EXPECT_LE(failed_at - step4_at, kTenSeconds + 500'000);
}

TEST(MainSwitch, FW_S13_step_5_passes_while_12v_sw_falls_within_10_s) {
  Rig r;
  r.circuit.discharge_us = 6'000'000;
  r.run_until_done();
  EXPECT_EQ(r.seen.passed, kAllSteps);
  EXPECT_EQ(r.seen.failed, 0);
}

// --- FW-S13, E142, E249: the skip of steps 1 and 2 -------------------------

TEST(MainSwitch, FW_S13_software_restart_with_enable_skips_steps_1_and_2_with_log_entry_only) {
  // After a software restart the enable is still on (E111).
  Rig r(/*after_power_on=*/false);
  r.circuit.enables_with_heartbeat = 0;
  r.run_until_done();
  EXPECT_EQ(r.seen.skipped, step_bit(1) | step_bit(2));
  EXPECT_EQ(r.seen.incomplete, 1);
  EXPECT_FALSE(r.seen.warning_e249);
  EXPECT_EQ(r.seen.passed, step_bit(3) | step_bit(4) | step_bit(5));
}

TEST(MainSwitch, FW_S13_E249_enabled_before_first_heartbeat_after_power_on_gives_the_warning) {
  Rig r(/*after_power_on=*/true);
  r.circuit.gpb3_wire = true;
  r.run_until_done();
  EXPECT_TRUE(r.seen.warning_e249);
  EXPECT_EQ(r.seen.incomplete, 1);  // and the log entry
  EXPECT_EQ(r.seen.skipped, step_bit(1) | step_bit(2));
  // GPIO15 stays off until step 4: the first change is the one of step 4,
  // after step 3 passed.
  ASSERT_FALSE(r.gpio15_changes.empty());
  EXPECT_EQ(r.seen.passed, step_bit(3) | step_bit(4) | step_bit(5));
  EXPECT_EQ(r.gpio15_changes.size(), 3u);  // on (4), off (5), on
}

TEST(MainSwitch, FW_S13_E249_other_reset_reason_gives_only_the_log_entry) {
  Rig r(/*after_power_on=*/false);
  r.circuit.gpb3_wire = true;
  r.run_until_done();
  EXPECT_FALSE(r.seen.warning_e249);
  EXPECT_EQ(r.seen.incomplete, 1);
  EXPECT_EQ(r.seen.skipped, step_bit(1) | step_bit(2));
  EXPECT_EQ(r.gpio15_changes.size(), 3u);
}

TEST(MainSwitch, FW_S13_E249_with_a_locked_main_switch_gpio15_stays_off) {
  // The lock itself comes with FW-S19 (#344): here the logic alone.
  MainSwitch m(/*after_power_on=*/true);
  logic::main_switch::Inputs in;
  in.watchdog_enables = true;
  in.voltage_behind = false;
  in.locked = true;
  bool warned = false;
  for (int i = 0; i < 200; ++i) {
    in.now_us = static_cast<std::uint64_t>(i) * 250'000;
    in.heartbeats_sent = static_cast<std::uint32_t>(i);
    in.first_heartbeat_us = 250'000;
    const auto out = m.update(in);
    warned |= out.events.enables_without_heartbeats;
    EXPECT_FALSE(out.enable) << i;
    EXPECT_EQ(out.events.failed, 0) << i;
  }
  EXPECT_TRUE(warned);
  EXPECT_FALSE(m.on());
}

TEST(MainSwitch, FW_S13_E249_enabled_only_after_the_first_heartbeat_gives_no_warning) {
  Rig r(/*after_power_on=*/true);
  r.circuit.enables_with_heartbeat = 1;
  r.run_until_done();
  EXPECT_FALSE(r.seen.warning_e249);
}

// --- FW-S13, E200: steps 3 to 5 only with the enable and unlocked ----------

TEST(MainSwitch, FW_S13_watchdog_that_does_not_enable_skips_steps_3_to_5_without_own_alarm) {
  Rig r;
  r.circuit.enables_with_heartbeat = -1;
  r.run_for(kThreeSeconds + kOneSecond);
  EXPECT_EQ(r.seen.skipped, step_bit(3) | step_bit(4) | step_bit(5));
  EXPECT_EQ(r.seen.incomplete, 1);
  EXPECT_EQ(r.seen.failed, 0);
  EXPECT_EQ(r.seen.passed, step_bit(1) | step_bit(2));
  r.run_for(10 * kOneSecond);
  EXPECT_FALSE(r.circuit.gpio15);
  EXPECT_FALSE(r.main_switch.on());
}

TEST(MainSwitch, FW_S13_enable_within_3_s_runs_steps_3_to_5) {
  // The watchdog enables after approx. 2.5 s of heartbeats.
  Rig r;
  r.circuit.enables_with_heartbeat = 10;
  r.run_until_done();
  EXPECT_EQ(r.seen.passed & (step_bit(3) | step_bit(4) | step_bit(5)),
            step_bit(3) | step_bit(4) | step_bit(5));
}

TEST(MainSwitch, FW_S13_locked_main_switch_skips_steps_3_to_5_and_gpio15_never_goes_on) {
  MainSwitch m(/*after_power_on=*/true);
  logic::main_switch::Inputs in;
  in.voltage_behind = false;
  in.locked = true;
  std::uint8_t skipped = 0;
  for (int i = 0; i < 200; ++i) {
    in.now_us = static_cast<std::uint64_t>(i) * 250'000;
    in.heartbeats_sent = static_cast<std::uint32_t>(i);
    in.first_heartbeat_us = 250'000;
    in.watchdog_enables = i >= 3;
    const auto out = m.update(in);
    skipped |= out.events.skipped;
    EXPECT_FALSE(out.enable) << i;
    EXPECT_EQ(out.events.failed, 0) << i;
  }
  EXPECT_EQ(skipped, step_bit(2) | step_bit(3) | step_bit(4) | step_bit(5));
}

TEST(MainSwitch, FW_S13_after_software_restart_step_3_reports_nothing_while_12v_sw_falls) {
  // Software restart with the loads off: the enable is still on, +12V_SW
  // still falling and off after 8 s.
  Rig r(/*after_power_on=*/false);
  r.circuit.enables_with_heartbeat = 0;
  r.circuit.voltage = true;
  r.circuit.q1_on = true;
  r.circuit.discharge_us = 8'000'000;
  r.run_until_done();
  EXPECT_EQ(r.seen.failed, 0);
  EXPECT_TRUE(r.seen.passed & step_bit(3));
}

TEST(MainSwitch, FW_S13_i2c_error_in_step_2_switches_gpio15_off_and_skips_it) {
  MainSwitch m(/*after_power_on=*/true);
  logic::main_switch::Inputs in;
  in.watchdog_enables = false;
  in.voltage_behind = false;
  auto out = m.update(in);  // step 1 passes, step 2 switches on
  EXPECT_TRUE(out.enable);
  in.now_us = 250'000;
  in.heartbeats_sent = 1;
  in.first_heartbeat_us = 1;
  in.watchdog_enables.reset();
  in.voltage_behind.reset();
  out = m.update(in);
  EXPECT_FALSE(out.enable);
  EXPECT_EQ(out.events.skipped, step_bit(2));
  EXPECT_TRUE(out.events.incomplete);
}

// --- FW-S14: on only after GPIO15 and GPB3 for longer than approx. 1 s ------

TEST(MainSwitch, FW_S14_counts_as_on_only_after_1_s_of_gpio15_and_enable) {
  Rig r;
  r.run_until_done();
  EXPECT_FALSE(r.main_switch.on());
  const std::uint64_t done_at = r.clock.now;
  std::uint64_t on_at = 0;
  while (on_at == 0 && r.clock.now < done_at + 3 * kOneSecond) {
    r.next();
    if (r.main_switch.on()) on_at = r.clock.now;
  }
  ASSERT_NE(on_at, 0u);
  EXPECT_GT(on_at - done_at, kOneSecond);
  EXPECT_LE(on_at - done_at, kOneSecond + 500'000);
}

TEST(MainSwitch, FW_S14_never_on_during_the_self_test) {
  // Step 4 holds GPIO15 and the enable, but loads come only after the test.
  Rig r;
  while (!r.main_switch.self_test_done() && r.clock.now < 30'000'000) {
    r.next();
    EXPECT_FALSE(r.main_switch.on());
  }
}

TEST(MainSwitch, FW_S14_enable_removed_while_gpio15_on_is_off_at_once_while_12v_sw_falls) {
  Rig r;
  r.circuit.discharge_us = 8'000'000;
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.main_switch.on());
  r.circuit.enables_with_heartbeat = -1;  // GPB3 removed, GPIO15 stays on
  const Cycle c = r.next();
  EXPECT_TRUE(r.circuit.gpio15);
  EXPECT_TRUE(r.circuit.voltage);  // still falling
  EXPECT_FALSE(r.main_switch.on());
  EXPECT_TRUE(c.main_switch.turned_off);
}

TEST(MainSwitch, FW_S14_a_break_of_the_enable_starts_the_1_s_again) {
  Rig r;
  r.run_until_done();
  r.run_for(500'000);
  r.circuit.gpb3_wire = false;
  r.circuit.enables_with_heartbeat = -1;
  r.next();
  r.circuit.enables_with_heartbeat = 0;
  r.run_for(750'000);
  EXPECT_FALSE(r.main_switch.on());
  r.run_for(750'000);
  EXPECT_TRUE(r.main_switch.on());
}

// --- FW-S17: off wins (E257 for a case during the self-test) --------------------------------------------------------

TEST(MainSwitch, FW_S17_fw_s25_opens_the_main_switch_in_operation) {
  Rig r;
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.circuit.gpio15);
  r.chip.dead = true;  // FW-S25: an I²C error, confirmed at once
  const Cycle c = r.next();
  EXPECT_TRUE(c.mcp.main_switch_off);
  EXPECT_FALSE(c.enable);
  EXPECT_FALSE(r.circuit.gpio15);
  EXPECT_FALSE(r.main_switch.on());
}

TEST(MainSwitch, FW_S17_main_switch_stays_off_while_fw_s25_keeps_it_off) {
  MainSwitch m(/*after_power_on=*/true);
  logic::main_switch::Inputs in;
  in.watchdog_enables = true;
  in.voltage_behind = true;
  in.heartbeats_sent = 3;
  in.first_heartbeat_us = 1;
  // Run into operation without the circuit.
  for (int i = 0; i < 100 && !m.self_test_done(); ++i) {
    in.now_us = static_cast<std::uint64_t>(i) * 250'000;
    m.update(in);
  }
  ASSERT_TRUE(m.self_test_done());
  in.off_cases = logic::main_switch::kFwS25;
  for (int i = 0; i < 20; ++i) {
    in.now_us += 250'000;
    EXPECT_FALSE(m.update(in).enable);
    EXPECT_FALSE(m.on());
  }
  // The return of FW-S25 with no other case: GPIO15 on again.
  in.off_cases = 0;
  in.now_us += 250'000;
  EXPECT_TRUE(m.update(in).enable);
  // A locked main switch stays off also after the return (FW-S57).
  in.locked = true;
  in.now_us += 250'000;
  EXPECT_FALSE(m.update(in).enable);
}

TEST(MainSwitch, FW_S17_fw_s25_during_the_self_test_ends_it_with_the_log_entry_and_gpio15_off) {
  MainSwitch m(/*after_power_on=*/true);
  logic::main_switch::Inputs in;
  in.watchdog_enables = false;
  in.voltage_behind = false;
  auto out = m.update(in);  // step 2: GPIO15 on
  ASSERT_TRUE(out.enable);
  in.now_us = 250'000;
  in.heartbeats_sent = 1;
  in.first_heartbeat_us = 1;
  in.off_cases = logic::main_switch::kFwS25;
  out = m.update(in);
  EXPECT_FALSE(out.enable);
  EXPECT_TRUE(out.events.incomplete);
  EXPECT_TRUE(out.events.done);
  EXPECT_EQ(out.events.failed, 0);
  EXPECT_EQ(out.events.skipped, step_bit(2) | step_bit(3) | step_bit(4) | step_bit(5));
}

TEST(MainSwitch, FW_S17_never_enabled_while_kept_off_in_any_cycle) {
  // Every state of the test, every input: kept_off always means GPIO15 off.
  for (int start = 0; start < 60; ++start) {
    MainSwitch m(/*after_power_on=*/true);
    logic::main_switch::Inputs in;
    in.watchdog_enables = false;
    in.voltage_behind = false;
    for (int i = 0; i < 80; ++i) {
      in.now_us = static_cast<std::uint64_t>(i) * 250'000;
      in.heartbeats_sent = static_cast<std::uint32_t>(i);
      in.first_heartbeat_us = 1;
      in.watchdog_enables = i >= 3;
      in.voltage_behind = (i % 7) == 4;
      in.off_cases = i == start ? logic::main_switch::kFwS25 : 0;
      const auto out = m.update(in);
      if (in.off_cases != 0) {
        EXPECT_FALSE(out.enable) << start << " " << i;
      }
    }
  }
}

// --- FW-S13: readings that cannot be used, and the end of the enable --------

namespace {

logic::main_switch::Inputs unusable(int heartbeats) {
  logic::main_switch::Inputs in;
  in.now_us = static_cast<std::uint64_t>(heartbeats) * 250'000;
  in.heartbeats_sent = static_cast<std::uint32_t>(heartbeats);
  in.first_heartbeat_us = heartbeats > 0 ? 250'000 : 0;
  return in;
}

logic::main_switch::Inputs reading(int heartbeats, bool enables, bool voltage) {
  logic::main_switch::Inputs in = unusable(heartbeats);
  in.watchdog_enables = enables;
  in.voltage_behind = voltage;
  return in;
}

}  // namespace

TEST(MainSwitch, FW_S13_no_usable_reading_before_the_second_heartbeat_skips_steps_1_and_2) {
  // WD-04: after the second heartbeat step 2 no longer fits before the third.
  MainSwitch m(/*after_power_on=*/true);
  EXPECT_FALSE(m.update(unusable(0)).enable);
  EXPECT_FALSE(m.update(unusable(1)).events.incomplete);
  const auto out = m.update(unusable(2));
  EXPECT_FALSE(out.enable);
  EXPECT_EQ(out.events.skipped, step_bit(1) | step_bit(2));
  EXPECT_TRUE(out.events.incomplete);
  const auto later = m.update(reading(3, false, false));
  EXPECT_EQ(later.events.passed, 0);
  EXPECT_FALSE(later.enable);
}

TEST(MainSwitch, FW_S13_step_2_does_not_switch_on_after_the_second_heartbeat) {
  // Step 1 passes only with the second heartbeat sent: GPIO15 on now would
  // still be on at the third, with which the watchdog enables (WD-04).
  MainSwitch m(/*after_power_on=*/true);
  m.update(unusable(0));
  m.update(unusable(1));
  const auto out = m.update(reading(2, false, false));
  EXPECT_EQ(out.events.passed, step_bit(1));
  EXPECT_EQ(out.events.skipped, step_bit(2));
  EXPECT_FALSE(out.enable);
}

TEST(MainSwitch, FW_S13_step_2_switches_on_with_one_heartbeat_sent) {
  MainSwitch m(/*after_power_on=*/true);
  m.update(unusable(0));
  const auto out = m.update(reading(1, false, false));
  EXPECT_EQ(out.events.passed, step_bit(1));
  EXPECT_TRUE(out.enable);
}

TEST(MainSwitch, FW_S13_E249_enabled_at_the_first_reading_after_a_heartbeat_gives_no_warning) {
  // The first usable reading comes after the first heartbeat (an I²C error
  // in the first cycle): "enabled" then is not before the first heartbeat.
  MainSwitch m(/*after_power_on=*/true);
  m.update(unusable(0));
  const auto out = m.update(reading(1, true, false));
  EXPECT_FALSE(out.events.enables_without_heartbeats);
  EXPECT_EQ(out.events.skipped, step_bit(1) | step_bit(2));
  EXPECT_TRUE(out.events.incomplete);
}

TEST(MainSwitch, FW_S13_step_5_switches_gpio15_off_in_the_cycle_that_judges_step_4) {
  Rig r;
  bool judged = false;
  while (!r.main_switch.self_test_done() && r.clock.now < 30'000'000) {
    const Cycle c = r.next();
    if (c.main_switch.passed & step_bit(4)) {
      judged = true;
      EXPECT_FALSE(c.enable);
    }
  }
  EXPECT_TRUE(judged);
}

TEST(MainSwitch, FW_S13_enable_gone_in_step_4_ends_the_test_without_the_alarm_of_step_4) {
  // The watchdog removes the enable after step 3: step 4 cannot be judged,
  // the main switch does not turn on because of the watchdog (FW-S10, FW-S11).
  MainSwitch m(/*after_power_on=*/true);
  m.update(reading(0, false, false));                // step 1, step 2 on
  m.update(reading(1, false, false));                // step 2 passed
  auto out = m.update(reading(3, true, false));      // step 3 passed, step 4 on
  ASSERT_TRUE(out.events.passed & step_bit(3));
  ASSERT_TRUE(out.enable);
  out = m.update(reading(4, false, false));
  EXPECT_EQ(out.events.failed, 0);
  EXPECT_EQ(out.events.skipped, step_bit(4) | step_bit(5));
  EXPECT_TRUE(out.events.incomplete);
  EXPECT_TRUE(out.events.done);
}

// --- Findings of the review of PR #415 ---------------------------------------

namespace {

// Runs a MainSwitch with a healthy circuit up to the given step: steps 1 and
// 2 in the first cycles, the enable from the third heartbeat on.
struct Driven {
  MainSwitch m{/*after_power_on=*/true};
  int i = 0;
  logic::main_switch::Output step(bool enables, bool voltage, bool locked = false) {
    logic::main_switch::Inputs in = reading(i, enables, voltage);
    in.locked = locked;
    ++i;
    return m.update(in);
  }
};

}  // namespace

TEST(MainSwitch, FW_S13_E257_enable_gone_in_step_3_is_not_reported_as_passed) {
  Driven d;
  d.step(false, false);                       // step 1, step 2 on
  d.step(false, false);                       // step 2 passed
  d.step(false, false);
  auto out = d.step(true, true);              // step 3 starts, +12V_SW still up
  ASSERT_EQ(out.events.passed, 0);
  out = d.step(false, false);                 // the enable is gone
  EXPECT_FALSE(out.events.passed & step_bit(3));
  EXPECT_EQ(out.events.skipped, step_bit(3) | step_bit(4) | step_bit(5));
  EXPECT_EQ(out.events.failed, 0);
  EXPECT_TRUE(out.events.done);
}

TEST(MainSwitch, FW_S13_E257_enable_gone_in_step_5_is_not_reported_as_passed) {
  Driven d;
  d.step(false, false);
  d.step(false, false);
  d.step(false, false);
  auto out = d.step(true, false);             // step 3 passed, step 4 on
  ASSERT_TRUE(out.events.passed & step_bit(3));
  out = d.step(true, true);                   // step 4 passed, step 5: off
  ASSERT_TRUE(out.events.passed & step_bit(4));
  ASSERT_FALSE(out.enable);
  out = d.step(false, false);                 // the enable is gone
  EXPECT_FALSE(out.events.passed & step_bit(5));
  EXPECT_EQ(out.events.skipped, step_bit(5));
  EXPECT_TRUE(out.events.incomplete);
}

TEST(MainSwitch, FW_S57_lock_during_steps_3_to_5_keeps_gpio15_off) {
  for (int locked_at = 3; locked_at <= 5; ++locked_at) {
    Driven d;
    d.step(false, false);
    d.step(false, false);
    d.step(false, false);
    bool voltage = true;  // +12V_SW still up at the start of step 3
    for (int k = 3; k < 12; ++k) {
      const bool locked = k >= locked_at;
      const auto out = d.step(true, voltage, locked);
      if (locked) {
        EXPECT_FALSE(out.enable) << locked_at << " " << k;
        // FW-S13, E257: only the alarm of the cause, no step judged.
        EXPECT_EQ(out.events.failed, 0) << locked_at << " " << k;
        EXPECT_EQ(out.events.passed, 0) << locked_at << " " << k;
        if (k == locked_at) {
          EXPECT_TRUE(out.events.done) << locked_at;
          EXPECT_NE(out.events.skipped, 0) << locked_at;
          EXPECT_TRUE(out.events.incomplete) << locked_at;
        }
      }
      voltage = out.enable;
    }
  }
}

TEST(MainSwitch, FW_S17_every_case_of_the_list_opens_the_main_switch) {
  using namespace logic::main_switch;
  for (std::uint16_t c : {kFwS25, kFwS29, kFwS33, kFwS37, kFwS16, kFwS11, kFwS19}) {
    MainSwitch m(/*after_power_on=*/true);
    logic::main_switch::Inputs in = reading(3, true, true);
    for (int i = 0; i < 100 && !m.self_test_done(); ++i) {
      in.now_us = static_cast<std::uint64_t>(i) * 250'000;
      m.update(in);
    }
    ASSERT_TRUE(m.self_test_done());
    in.now_us += 250'000;
    ASSERT_TRUE(m.update(in).enable);
    in.off_cases = c;
    in.now_us += 250'000;
    EXPECT_FALSE(m.update(in).enable) << c;
  }
}

TEST(MainSwitch, FW_S17_locked_after_fw_s29_return_of_fw_s33_and_fw_s11_leaves_it_off) {
  using namespace logic::main_switch;
  MainSwitch m(/*after_power_on=*/true);
  logic::main_switch::Inputs in = reading(3, true, true);
  for (int i = 0; i < 100 && !m.self_test_done(); ++i) {
    in.now_us = static_cast<std::uint64_t>(i) * 250'000;
    m.update(in);
  }
  in.off_cases = kFwS29 | kFwS33 | kFwS11;
  in.locked = true;  // FW-S29 locks the main switch until "Re-enable"
  in.now_us += 250'000;
  EXPECT_FALSE(m.update(in).enable);
  in.off_cases = 0;  // FW-S33 after one hour, FW-S11 after 60 s
  in.now_us += 3'600'000'000ull;
  EXPECT_FALSE(m.update(in).enable);
  EXPECT_FALSE(m.on());
}

TEST(MainSwitch, FW_S17_fw_s25_confirmed_after_a_failed_write_keeps_gpio15_off) {
  // The reading is fine, both writes of the outputs fail: FW-S25 confirms
  // the error in after_write and switches the main switch off. The main
  // switch must not come back in the same cycle.
  Rig r;
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.circuit.gpio15);
  // Every transfer after the reading of the next cycle fails.
  SimulatedMcp23017 probe;
  Mcp23017 probe_driver(probe);
  ASSERT_TRUE(probe_driver.set_up());
  const int before = probe.transfers;
  probe_driver.read_and_compare();
  const int reading = probe.transfers - before;
  for (int k = 0; k < 200; ++k) r.chip.failing_transfers.insert(r.chip.transfers + reading + k);
  const Cycle c = r.next();
  ASSERT_TRUE(c.write_failed);
  ASSERT_TRUE(c.after_write.main_switch_off);
  EXPECT_FALSE(c.enable);
  EXPECT_FALSE(r.circuit.gpio15);
}

TEST(MainSwitch, FW_S14_unusable_reading_counts_as_a_break) {
  Driven d;
  bool gpio15 = false;
  for (int k = 0; k < 40 && !d.m.self_test_done(); ++k) gpio15 = d.step(k >= 3, k >= 3 && gpio15).enable;
  ASSERT_TRUE(d.m.self_test_done());
  for (int k = 0; k < 6; ++k) d.step(true, true);  // 1.5 s
  ASSERT_TRUE(d.m.on());
  logic::main_switch::Inputs in = unusable(d.i++);
  const auto out = d.m.update(in);
  EXPECT_TRUE(out.events.turned_off);
  EXPECT_FALSE(d.m.on());
}

TEST(MainSwitch, FW_S13_log_entry_self_test_incomplete_at_most_once_per_start) {
  // Steps 1 and 2 skipped (software restart), then no enable: two skips,
  // one log entry.
  MainSwitch m(/*after_power_on=*/false);
  int entries = 0;
  for (int i = 0; i < 40; ++i) {
    logic::main_switch::Inputs in = reading(i, i == 0, false);
    in.first_heartbeat_us = 250'000;
    entries += m.update(in).events.incomplete ? 1 : 0;
  }
  EXPECT_EQ(entries, 1);
}

TEST(MainSwitch, FW_S17_fw_s25_confirmed_and_set_up_again_keeps_gpio15_off_in_that_cycle) {
  // IOCON deviates: the reading and its repeat are not ok, FW-S25 confirms,
  // sets the MCP23017 up again and reads back fine. The write after it fails
  // once and is fine at its repeat. The main switch stays off in this cycle
  // (FW-S25), although the last step of the cycle is fine.
  Rig r;
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.circuit.gpio15);
  SimulatedMcp23017 probe;
  Mcp23017 probe_driver(probe);
  int t = probe.transfers;
  ASSERT_TRUE(probe_driver.set_up());
  const int set_up = probe.transfers - t;
  t = probe.transfers;
  probe_driver.read_and_compare();
  const int reading = probe.transfers - t;
  r.chip.disturb(IOCON, 0x20);
  r.chip.failing_transfers.insert(r.chip.transfers + 3 * reading + set_up);
  const Cycle c = r.next();
  ASSERT_TRUE(c.mcp.main_switch_off);
  ASSERT_TRUE(c.write_failed);
  ASSERT_FALSE(c.after_write.main_switch_off);
  EXPECT_FALSE(c.enable);
  EXPECT_FALSE(r.circuit.gpio15);
}

TEST(MainSwitch, FW_S13_E249_warning_also_when_fw_s25_ends_the_test_in_the_first_cycle) {
  // FW-S25 confirms an I²C error in the first cycle and sets the MCP23017 up
  // again: the reading after it is usable and shows "enabled" before the
  // first heartbeat. The test ends (E257), the warning still comes.
  MainSwitch m(/*after_power_on=*/true);
  logic::main_switch::Inputs in = reading(0, true, false);
  in.off_cases = logic::main_switch::kFwS25;
  const auto out = m.update(in);
  EXPECT_TRUE(out.events.enables_without_heartbeats);
  EXPECT_TRUE(out.events.done);
  EXPECT_FALSE(out.enable);
}

TEST(MainSwitch, FW_S13_E249_no_warning_when_fw_s25_ends_the_test_after_another_reset) {
  MainSwitch m(/*after_power_on=*/false);
  logic::main_switch::Inputs in = reading(0, true, false);
  in.off_cases = logic::main_switch::kFwS25;
  EXPECT_FALSE(m.update(in).events.enables_without_heartbeats);
}

TEST(MainSwitch, FW_S13_E249_enabled_in_step_2_before_any_heartbeat_warns_once) {
  // The first heartbeat did not go out (pulse failed): GPB3 "enabled" in
  // step 2 is still before the first own heartbeat.
  MainSwitch m(/*after_power_on=*/true);
  auto out = m.update(reading(0, false, false));  // step 1, step 2 on
  ASSERT_TRUE(out.enable);
  EXPECT_FALSE(out.events.enables_without_heartbeats);
  out = m.update(reading(0, true, true));
  EXPECT_TRUE(out.events.enables_without_heartbeats);
  int more = 0;
  for (int i = 0; i < 5; ++i) {
    more += m.update(reading(0, true, true)).events.enables_without_heartbeats ? 1 : 0;
  }
  EXPECT_EQ(more, 0);
}

// --- FW-O02, FW-S14: the CO2 valve behind the main switch ------------------

TEST(MainSwitch, FW_S14_FW_O02_co2_valve_opens_only_once_the_main_switch_is_on) {
  Rig r;
  r.co2_plan.until_us = 3'600'000'000;  // within the CO2 time for 1 h
  // FW-S13, FW-S14: no load during the self-test, nor in the 1 s after it
  // until the main switch counts as on.
  bool on_seen = false;
  while (r.clock.now < 30'000'000 && !on_seen) {
    const Cycle c = r.next();
    if (r.main_switch.on()) {
      on_seen = true;
      break;
    }
    EXPECT_FALSE(c.co2_open) << r.clock.now;
    EXPECT_FALSE(r.chip.drives_high(kGpa0Co2)) << r.clock.now;
  }
  ASSERT_TRUE(on_seen);
  EXPECT_EQ(r.seen.passed, kAllSteps);
  const Cycle c = r.next();
  EXPECT_TRUE(c.co2_open);
  EXPECT_TRUE(r.chip.drives_high(kGpa0Co2));
}

TEST(MainSwitch, FW_O02_co2_valve_closes_at_the_end_of_the_co2_time_by_itself) {
  // The plan is not asked again: the end it gave closes the valve.
  Rig r;
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.main_switch.on());
  r.co2_plan.until_us = r.clock.now + 2 * kOneSecond;
  const std::uint64_t end = r.co2_plan.until_us;
  EXPECT_TRUE(r.next().co2_open);
  while (r.clock.now < end + kOneSecond) {
    const Cycle c = r.next();
    // Opened only in a cycle that starts before the end.
    EXPECT_EQ(c.co2_open, c.read_start_us < end) << r.clock.now;
    EXPECT_EQ(r.chip.drives_high(kGpa0Co2), c.read_start_us < end) << r.clock.now;
  }
}

TEST(MainSwitch, FW_O02_outside_the_co2_time_the_valve_stays_closed) {
  Rig r;
  r.co2_plan.until_us = 0;
  r.run_until_done();
  for (int i = 0; i < 20; ++i) {
    EXPECT_FALSE(r.next().co2_open);
    EXPECT_FALSE(r.chip.drives_high(kGpa0Co2));
  }
}

TEST(MainSwitch, FW_S17_lost_enable_closes_the_co2_valve_in_the_same_cycle) {
  Rig r;
  r.co2_plan.until_us = 3'600'000'000;
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.next().co2_open);
  // GPB3 shows "not enabled" (watchdog out of its socket).
  r.circuit.enables_with_heartbeat = -1;
  const Cycle c = r.next();
  EXPECT_FALSE(c.co2_open);
  EXPECT_FALSE(r.chip.drives_high(kGpa0Co2));
  // It stays closed while the main switch is not on.
  for (int i = 0; i < 8; ++i) EXPECT_FALSE(r.next().co2_open);
}

TEST(MainSwitch, FW_S17_FW_S25_unusable_reading_closes_the_co2_valve) {
  Rig r;
  r.co2_plan.until_us = 3'600'000'000;
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.next().co2_open);
  // The bus fails: no reading, no write, the valve is not commanded open.
  r.chip.dead = true;
  for (int i = 0; i < 8; ++i) EXPECT_FALSE(r.next().co2_open);
}

TEST(MainSwitch, FW_O02_without_a_plan_the_co2_valve_stays_closed) {
  // The loop without attach_co2(): the valve is never opened.
  SimulatedMcp23017 chip;
  Mcp23017 driver{chip};
  ASSERT_TRUE(driver.set_up());
  CallLog log;
  TestBusRecovery recovery{log};
  TestShutdown shutdown{log};
  TestNote note{log};
  Supervisor supervisor(driver, recovery, shutdown, note, false);
  TestClock clock;
  struct Pin final : HeartbeatPin {
    bool send_pulse() override { return true; }
  } pin;
  ControlLoop loop{driver, supervisor, clock, pin};
  for (int i = 0; i < 40; ++i) {
    clock.now = loop.next_cycle_us();
    EXPECT_FALSE(loop.run_cycle().co2_open);
    EXPECT_FALSE(chip.drives_high(kGpa0Co2));
  }
}

TEST(MainSwitch, FW_S17_FW_S25_confirmed_deviation_set_up_again_keeps_the_co2_valve_closed) {
  // A deviation that its repeat confirms: FW-S25 switches the main switch
  // off and sets the MCP23017 up again, the reading after it is usable and
  // still shows the enable. The valve must stay closed in this cycle (off
  // wins), although the main switch counted as on in the last one.
  Rig r;
  r.co2_plan.until_us = 3'600'000'000;
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.next().co2_open);
  r.chip.disturb(IODIRA, 0xFF);
  const Cycle c = r.next();
  ASSERT_TRUE(c.mcp.main_switch_off);
  ASSERT_TRUE(c.mcp.usable);
  EXPECT_FALSE(c.co2_open);
  EXPECT_FALSE(r.chip.drives_high(kGpa0Co2));
}

TEST(MainSwitch, FW_S25_co2_target_is_closed_after_a_write_that_fails_twice) {
  // Both writes of the outputs fail: FW-S25 confirms the error and sets every
  // output off. The cycle then reports the valve as closed (the target of
  // FW-S29), as it is.
  Rig r;
  r.co2_plan.until_us = 3'600'000'000;
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.next().co2_open);
  SimulatedMcp23017 probe;
  Mcp23017 probe_driver(probe);
  ASSERT_TRUE(probe_driver.set_up());
  const int t = probe.transfers;
  probe_driver.read_and_compare();
  const int reading = probe.transfers - t;
  const int write_at = r.chip.transfers + reading;
  r.chip.failing_transfers = {write_at, write_at + 2};
  const Cycle c = r.next();
  ASSERT_TRUE(c.write_failed);
  ASSERT_TRUE(c.after_write.main_switch_off);
  EXPECT_FALSE(c.co2_open);
  EXPECT_FALSE(r.chip.drives_high(kGpa0Co2));
}

// --- FW-S29: the feedback of the CO2 switch in the loop --------------------

namespace {

// FW-S29: a mismatch counts after approx. 2 s; 1.5 s gives nothing.
constexpr std::uint64_t kTwoSeconds = 2'000'000;
constexpr std::uint64_t kOneAndAHalfSeconds = 1'500'000;
// FW-S06: one loop cycle every approx. 250 ms.
constexpr std::uint64_t kPeriodUs = 250'000;

// What FW-S29 did over the cycles.
struct Feedback {
  int unpowered = 0;
  int energized = 0;
  int waits = 0;
  // The time of the first alarm or warning, of the first cycle that set
  // GPIO15 off after it, and whether the lock was stored.
  std::optional<std::uint64_t> raised_at;
  std::optional<std::uint64_t> gpio15_off_at;
  std::optional<bool> saved;
};

// Runs `us` and collects what FW-S29 did.
void run_feedback(Rig& r, std::uint64_t us, Feedback& f) {
  const std::uint64_t until = r.clock.now + us;
  while (r.clock.now < until) {
    const Cycle c = r.next();
    const auto& ev = c.co2_feedback;
    f.unpowered += ev.unpowered ? 1 : 0;
    f.energized += ev.energized ? 1 : 0;
    f.waits += ev.waits_for_co2_end ? 1 : 0;
    if ((ev.unpowered || ev.energized) && !f.raised_at) f.raised_at = c.read_start_us;
    if (c.locks_saved && !f.saved) f.saved = c.locks_saved;
    if (f.raised_at && !c.enable && !f.gpio15_off_at) f.gpio15_off_at = c.read_start_us;
  }
}

// The self-test, then the main switch on for 2 s.
void to_operation(Rig& r) {
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.main_switch.on());
}

}  // namespace

TEST(MainSwitch, FW_S29_healthy_valve_gives_nothing_inside_and_outside_the_co2_time) {
  Rig r;
  to_operation(r);
  Feedback f;
  r.co2_plan.until_us = r.clock.now + 30 * kOneSecond;
  run_feedback(r, 60 * kOneSecond, f);
  EXPECT_EQ(f.unpowered + f.energized, 0);
  EXPECT_EQ(r.locks.bits(), 0);
  EXPECT_TRUE(r.main_switch.on());
}

TEST(MainSwitch, FW_S29_valve_cable_pulled_while_closed_opens_the_main_switch_after_2_s) {
  // The breadboard case: outside the CO2 time.
  Rig r;
  r.co2_plan.until_us = 0;
  to_operation(r);
  r.circuit.co2_cable_pulled = true;
  const std::uint64_t pulled = r.clock.now;
  Feedback f;
  run_feedback(r, 10 * kOneSecond, f);
  // The alarm once, after approx. 2 s (within one cycle), not before.
  EXPECT_EQ(f.energized, 1);
  EXPECT_EQ(f.waits, 0);
  ASSERT_TRUE(f.raised_at);
  EXPECT_GE(*f.raised_at - pulled, kTwoSeconds);
  EXPECT_LT(*f.raised_at - pulled, kTwoSeconds + 300'000);
  // GPIO15 off in the same cycle, CO2 and the main switch locked and stored.
  ASSERT_TRUE(f.gpio15_off_at);
  EXPECT_EQ(*f.gpio15_off_at, *f.raised_at);
  EXPECT_TRUE(r.locks.held(logic::locks::kCo2Feedback));
  EXPECT_TRUE(r.locks.held(logic::locks::kMainSwitchAfterCo2));
  EXPECT_EQ(f.saved, std::optional<bool>(true));
  EXPECT_EQ(r.own_store.stored,
            std::optional<std::uint16_t>(logic::locks::kCo2Feedback |
                                         logic::locks::kMainSwitchAfterCo2));
  // FW-S57: it stays off, also with the cable plugged in again.
  r.circuit.co2_cable_pulled = false;
  for (int i = 0; i < 400; ++i) EXPECT_FALSE(r.next().enable);
}

TEST(MainSwitch, FW_S29_valve_cable_pulled_within_the_co2_time_opens_the_main_switch_at_its_end) {
  // Within the CO2 time the valve is open: a pulled cable reads Low as
  // "energized" and matches. At the end the valve should close: from there
  // GPA6 still shows "energized", the main switch goes off.
  Rig r;
  to_operation(r);
  r.co2_plan.until_us = r.clock.now + 20 * kOneSecond;
  const std::uint64_t end = r.co2_plan.until_us;
  ASSERT_TRUE(r.next().co2_open);
  r.circuit.co2_cable_pulled = true;
  Feedback f;
  run_feedback(r, 30 * kOneSecond, f);
  ASSERT_TRUE(f.gpio15_off_at);
  EXPECT_GE(*f.gpio15_off_at, end);
  EXPECT_LT(*f.gpio15_off_at, end + kTwoSeconds + 300'000);
  EXPECT_TRUE(r.locks.held(logic::locks::kMainSwitchAfterCo2));
}

TEST(MainSwitch, FW_S29_shorted_switch_with_co2_locked_within_the_co2_time_waits_for_its_end) {
  // CO2 locked from before (stored): the valve should be closed within the
  // CO2 time too. A shorted switch: the alarm after approx. 2 s, the main
  // switch off only at the end of the CO2 time, in the first cycle after it.
  TestLockStore store;
  store.stored = logic::locks::kCo2Feedback;
  Rig r(true, &store);
  to_operation(r);
  r.co2_plan.until_us = r.clock.now + 20 * kOneSecond;
  const std::uint64_t end = r.co2_plan.until_us;
  EXPECT_FALSE(r.next().co2_open);
  r.circuit.co2_switch_short = true;
  const std::uint64_t shorted = r.clock.now;
  Feedback f;
  run_feedback(r, 30 * kOneSecond, f);
  EXPECT_EQ(f.energized, 1);
  EXPECT_EQ(f.waits, 1);
  ASSERT_TRUE(f.raised_at);
  EXPECT_GE(*f.raised_at - shorted, kTwoSeconds);
  EXPECT_LT(*f.raised_at - shorted, kTwoSeconds + 300'000);
  ASSERT_TRUE(f.gpio15_off_at);
  EXPECT_GE(*f.gpio15_off_at, end);
  EXPECT_LT(*f.gpio15_off_at, end + 300'000);
  EXPECT_TRUE(r.locks.held(logic::locks::kMainSwitchAfterCo2));
}

TEST(MainSwitch, FW_S29_switch_that_does_not_switch_on_gives_the_warning_and_locks_co2) {
  Rig r;
  r.circuit.co2_switch_open = true;
  to_operation(r);
  r.co2_plan.until_us = r.clock.now + 60 * kOneSecond;
  // The cycle that writes GPA0 High; the reading of the next one is the
  // first that compares GPA6 with it.
  ASSERT_TRUE(r.next().co2_open);
  const std::uint64_t opened = r.clock.now + kPeriodUs;
  Feedback f;
  run_feedback(r, 10 * kOneSecond, f);
  EXPECT_EQ(f.unpowered, 1);
  EXPECT_EQ(f.energized, 0);
  ASSERT_TRUE(f.raised_at);
  EXPECT_GE(*f.raised_at - opened, kTwoSeconds);
  EXPECT_LT(*f.raised_at - opened, kTwoSeconds + 300'000);
  // CO2 locked: the valve closed, the main switch stays on (E197).
  EXPECT_TRUE(r.locks.held(logic::locks::kCo2Feedback));
  EXPECT_FALSE(r.locks.held(logic::locks::kMainSwitchAfterCo2));
  EXPECT_FALSE(f.gpio15_off_at);
  EXPECT_FALSE(r.next().co2_open);
  EXPECT_FALSE(r.chip.drives_high(kGpa0Co2));
  EXPECT_TRUE(r.main_switch.on());
}

TEST(MainSwitch, FW_S29_a_mismatch_of_1_5_s_gives_nothing) {
  Rig r;
  r.co2_plan.until_us = 0;
  to_operation(r);
  Feedback f;
  for (int i = 0; i < 10; ++i) {
    r.circuit.co2_cable_pulled = true;
    run_feedback(r, kOneAndAHalfSeconds, f);
    r.circuit.co2_cable_pulled = false;
    run_feedback(r, kOneSecond, f);
  }
  EXPECT_EQ(f.unpowered + f.energized, 0);
  EXPECT_EQ(r.locks.bits(), 0);
  EXPECT_TRUE(r.main_switch.on());
}

TEST(MainSwitch, FW_S29_after_energized_the_main_switch_stays_off_across_a_restart_until_reenable) {
  TestLockStore store;
  {
    Rig r(true, &store);
    r.co2_plan.until_us = 0;
    to_operation(r);
    r.circuit.co2_switch_short = true;
    Feedback f;
    run_feedback(r, 5 * kOneSecond, f);
    ASSERT_TRUE(f.gpio15_off_at);
  }
  // The restart, with the fault repaired: GPIO15 never on, the self-test
  // skips steps 2 to 5, the valve stays closed also within the CO2 time.
  Rig r(true, &store);
  r.co2_plan.until_us = 3'600'000'000;
  for (int i = 0; i < 200; ++i) {
    const Cycle c = r.next();
    EXPECT_FALSE(c.enable) << r.clock.now;
    EXPECT_FALSE(c.co2_open) << r.clock.now;
  }
  EXPECT_FALSE(r.circuit.voltage);
  EXPECT_FALSE(r.main_switch.on());
  // "Re-enable": GPIO15 on, the main switch counts as on after approx. 1 s,
  // and the valve opens within the CO2 time.
  const auto lifted = r.locks.reenable();
  EXPECT_EQ(lifted.lifted, logic::locks::kCo2Feedback | logic::locks::kMainSwitchAfterCo2);
  EXPECT_EQ(store.stored, std::optional<std::uint16_t>(0));
  r.run_for(2 * kOneSecond);
  EXPECT_TRUE(r.main_switch.on());
  EXPECT_TRUE(r.next().co2_open);
}

TEST(MainSwitch, FW_S29_gpb3_removed_while_the_valve_should_be_closed_gives_nothing) {
  // FW-S14: GPB3 shows "not enabled" while GPIO15 stays on, +12V_SW falls
  // slowly and GPA6 goes Low with it: neither "energized" nor a lock.
  Rig r;
  r.co2_plan.until_us = 0;
  r.circuit.discharge_us = 5 * kOneSecond;
  to_operation(r);
  r.circuit.enables_with_heartbeat = -1;
  Feedback f;
  run_feedback(r, 20 * kOneSecond, f);
  ASSERT_FALSE(r.circuit.voltage);
  ASSERT_TRUE(r.circuit.gpio15);
  // The enable comes back: +12V_SW up again, still nothing.
  r.circuit.enables_with_heartbeat = 0;
  run_feedback(r, 20 * kOneSecond, f);
  EXPECT_EQ(f.unpowered + f.energized, 0);
  EXPECT_EQ(r.locks.bits(), 0);
  EXPECT_TRUE(r.main_switch.on());
}

TEST(MainSwitch, FW_S29_lock_that_cannot_be_stored_still_keeps_the_main_switch_off) {
  TestLockStore store;
  store.works = false;
  Rig r(true, &store);
  r.co2_plan.until_us = 0;
  to_operation(r);
  r.circuit.co2_cable_pulled = true;
  Feedback f;
  run_feedback(r, 10 * kOneSecond, f);
  EXPECT_EQ(f.saved, std::optional<bool>(false));
  ASSERT_TRUE(f.gpio15_off_at);
  for (int i = 0; i < 40; ++i) EXPECT_FALSE(r.next().enable);
}
