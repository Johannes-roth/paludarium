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
#include <utility>
#include <vector>

#include "fw_s25_doubles.h"
#include "logic/control_loop.h"
#include "logic/full_self_test.h"
#include "logic/main_switch.h"
#include "logic/mcp23017.h"
#include "logic/mcp23017_supervisor.h"
#include "logic/locks.h"
#include "logic/re_enable.h"
#include "simulated_lock_store.h"
#include "simulated_mcp23017.h"

using logic::control_loop::Clock;
using logic::control_loop::ControlLoop;
using logic::control_loop::Cycle;
using logic::control_loop::EnablePin;
using logic::control_loop::HeartbeatPin;
using logic::full_self_test::Result;
using logic::main_switch::MainSwitch;
using logic::mcp23017::Mcp23017;
using logic::mcp23017::Supervisor;

namespace {

// Connection table B09 and B20: GPB3 (bit 11) the enable of the watchdog,
// GPB6 (bit 14) the voltage behind the main switch.
constexpr int kGpb3 = 11;
constexpr int kGpb6 = 14;
// Connection table G48: GPA6 (bit 6), the feedback of the CO2 switch, High =
// valve unpowered.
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
  // FW-S15: the enable as the test sets it in the pause of the heartbeats
  // (WD-02 removes it after approx. 3 s, a faulty program keeps it).
  std::optional<bool> watchdog_forced;
  std::uint64_t discharge_us = 100'000;
  // The CO2 switch M1 and the valve (connection table G03, G48): shorted
  // (always energized), open (never), or the valve cable pulled (R66 reads
  // Low, like energized).
  bool co2_switch_short = false;
  bool co2_switch_open = false;
  bool co2_cable_pulled = false;

  bool gpio15 = false;
  bool q1_on = false;
  bool voltage = false;
  std::uint64_t off_since_us = 0;
  std::size_t heartbeats = 0;

  bool enable() const {
    if (gpb3_wire) return true;
    if (watchdog_forced.has_value()) return *watchdog_forced;
    if (enables_with_heartbeat < 0) return false;
    return heartbeats >= static_cast<std::size_t>(enables_with_heartbeat);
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
  int warnings_e249 = 0;
  int incomplete = 0;
  bool done = false;
};

// FW-S15: the note of the full self-test in the NVS.
class TestFullNote final : public logic::full_self_test::Note {
 public:
  bool write(Result result) override {
    writes.push_back(result);
    if (write_fails) return false;
    stored = result;
    return true;
  }
  bool erase() override {
    ++erases;
    if (erase_fails) return false;
    stored.reset();
    return true;
  }
  std::optional<Result> stored;
  std::vector<Result> writes;
  int erases = 0;
  bool write_fails = false;
  bool erase_fails = false;
};

struct Rig {
  // `full_test`: the start after the reset of the full self-test, with the
  // result of its note (FW-S15).
  // `lock_store`: the NVS of the locks (FW-S19, FW-S57); without it no
  // locks are attached.
  explicit Rig(bool after_power_on = true, std::optional<Result> full_test = std::nullopt,
               SimulatedLockStore* lock_store = nullptr)
      : supervisor(driver, recovery, shutdown, note, false),
        main_switch(after_power_on, full_test) {
    lock_store_ = lock_store;
    EXPECT_TRUE(driver.set_up());
    loop.attach_main_switch(main_switch, enable_pin);
    loop.attach_co2(co2_plan);
    loop.attach_full_self_test(full_test_logic);
    loop.attach_re_enable(re_enable);
    if (lock_store != nullptr) {
      locks.emplace(*lock_store);
      locks_started = locks->start();
      loop.attach_locks(*locks);
    }
  }
  SimulatedLockStore* lock_store_ = nullptr;
  std::optional<logic::locks::Locks> locks;
  logic::locks::Start locks_started;
  // FW-S19: the note in the NVS at every switch-on of GPIO15 with the
  // enable (Q1 can conduct).
  std::vector<std::optional<logic::locks::Element>> note_at_enable;
  // The same at every switch-on of GPIO15 without the enable (step 2: Q1
  // cannot conduct).
  std::vector<std::optional<logic::locks::Element>> note_without_enable;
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
  Circuit circuit;
  TestCo2Plan co2_plan;
  TestFullNote full_note;
  logic::full_self_test::FullSelfTest full_test_logic{full_note};
  // FW-S12: "Re-enable", attached as in the firmware.
  logic::re_enable::ReEnable re_enable;
  // FW-S10: the heartbeat pin takes no pulse while this is set (a gap in the
  // own heartbeats without a restart).
  bool hold_heartbeats = false;
  // WD-08 as the watchdog sees GPB7 (connection table B11): a High of
  // 2.5-5 s, then Low, clears the lockout; with WD-04 it enables with the
  // third heartbeat after it. Off unless a test sets it.
  bool watchdog_reads_gpb7 = false;
  bool gpb7_high = false;
  std::uint64_t gpb7_high_since_us = 0;
  int lockouts_cleared = 0;
  // The events of the way back (FW-S10, FW-S11), collected over the cycles.
  int interventions = 0;
  int no_enable_raised = 0;
  int no_enable_ended = 0;
  // FW-S15: the cycles in which the full self-test read GPB3 or gave up,
  // with their time.
  std::vector<std::pair<std::uint64_t, logic::full_self_test::Step>> full_events;
  std::uint64_t last_heartbeat_us = 0;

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
    // Connection table G48: GPA6 High only while +12V_SW is up and the valve
    // is unpowered (CO2− pulled up through the coil); R66 reads Low without
    // +12V_SW or with the cable pulled.
    const bool energized =
        (chip.drives_high(kGpa0Co2) || circuit.co2_switch_short) && !circuit.co2_switch_open;
    chip.set_outside(kGpa6, circuit.voltage && !energized && !circuit.co2_cable_pulled);
    const Cycle cycle = loop.run_cycle();
    const auto& ev = cycle.main_switch;
    seen.passed |= ev.passed;
    seen.failed |= ev.failed;
    seen.skipped |= ev.skipped;
    seen.warning_e249 |= ev.enables_without_heartbeats;
    seen.warnings_e249 += ev.enables_without_heartbeats ? 1 : 0;
    seen.incomplete += ev.incomplete ? 1 : 0;
    seen.done |= ev.done;
    interventions += ev.intervention ? 1 : 0;
    no_enable_raised += ev.no_enable_raised ? 1 : 0;
    no_enable_ended += ev.no_enable_ended ? 1 : 0;
    // WD-08: the watchdog judges the High on GPB7 when it ends.
    const bool gpb7 = chip.drives_high(15);
    if (watchdog_reads_gpb7) {
      if (gpb7 && !gpb7_high) gpb7_high_since_us = clock.now;
      if (!gpb7 && gpb7_high) {
        const std::uint64_t high_us = clock.now - gpb7_high_since_us;
        if (high_us >= 2'500'000 && high_us <= 5'000'000) {
          circuit.enables_with_heartbeat = static_cast<int>(circuit.heartbeats) + 3;
          ++lockouts_cleared;
        }
      }
    }
    gpb7_high = gpb7;
    const auto& full = cycle.full_self_test;
    if (full.started || full.start_failed || full.read || full.gave_up) {
      full_events.emplace_back(clock.now, full);
    }
    if (cycle.heartbeat) last_heartbeat_us = clock.now;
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
  if (rig.hold_heartbeats) return false;
  rig.gpio15_at_heartbeat.push_back(rig.circuit.gpio15);
  ++rig.circuit.heartbeats;
  rig.circuit.settle(rig.clock.now);
  return true;
}

void TestEnable::set(bool on) {
  if (on != rig.circuit.gpio15) rig.gpio15_changes.push_back({on, rig.circuit.heartbeats});
  if (on && !rig.circuit.gpio15 && rig.lock_store_ != nullptr) {
    (rig.circuit.enable() ? rig.note_at_enable : rig.note_without_enable)
        .push_back(rig.lock_store_->held_note());
  }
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
  // GPIO15 stays on when the watchdog removes the enable after a gap in the
  // own heartbeats (FW-S10, WD-02 after approx. 3 s).
  Rig r;
  r.circuit.discharge_us = 8'000'000;
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.main_switch.on());
  r.hold_heartbeats = true;
  r.run_for(kThreeSeconds);
  ASSERT_TRUE(r.main_switch.on());
  r.circuit.enables_with_heartbeat = -1;  // GPB3 removed (WD-02)
  const Cycle c = r.next();
  EXPECT_TRUE(r.circuit.gpio15);
  EXPECT_TRUE(r.circuit.voltage);  // still falling
  EXPECT_FALSE(r.main_switch.on());
  EXPECT_TRUE(c.main_switch.turned_off);
}

TEST(MainSwitch, FW_S14_FW_S11_enable_removed_while_heartbeats_run_is_off_at_once_while_12v_sw_falls) {
  // FW-S11 switches GPIO15 off too; +12V_SW still falls slowly and the main
  // switch counts as off in the same cycle.
  Rig r;
  r.circuit.discharge_us = 8'000'000;
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.main_switch.on());
  r.circuit.enables_with_heartbeat = -1;
  const Cycle c = r.next();
  EXPECT_FALSE(r.circuit.gpio15);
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

TEST(MainSwitch, FW_S13_E249_E263_enabled_at_the_first_reading_after_a_heartbeat_skips_nothing) {
  // The first usable reading comes after the first heartbeat (an I²C error
  // in the first cycle): "enabled" then is not before the first heartbeat,
  // no warning, and steps 1 and 2 are not skipped (E263).
  MainSwitch m(/*after_power_on=*/true);
  m.update(unusable(0));
  const auto out = m.update(reading(1, true, false));
  EXPECT_FALSE(out.events.enables_without_heartbeats);
  EXPECT_EQ(out.events.skipped, 0);
  EXPECT_FALSE(out.events.incomplete);
  EXPECT_EQ(out.events.passed, step_bit(1));
  EXPECT_TRUE(out.enable);  // step 2
}

// --- FW-S13, E263: step 2 reads GPB6 after the second heartbeat -----------

TEST(MainSwitch, FW_S13_E263_a_watchdog_that_enables_with_the_second_heartbeat_fails_step_2) {
  // An off-by-one in WD-04: before E263 the reading came before the second
  // heartbeat and this watchdog passed.
  Rig r(/*after_power_on=*/true);
  r.circuit.enables_with_heartbeat = 2;
  r.run_until_done();
  EXPECT_EQ(r.seen.failed, step_bit(2));  // a warning, not the alarm of step 4
  EXPECT_TRUE(r.seen.passed & step_bit(1));
  EXPECT_FALSE(r.seen.warning_e249);
  EXPECT_TRUE(r.main_switch.self_test_done());
  r.run_for(5 * kOneSecond);
  EXPECT_TRUE(r.main_switch.on());  // operation continues
}

TEST(MainSwitch, FW_S13_E263_a_correct_watchdog_passes_step_2_gpio15_on_at_the_second_off_before_the_third) {
  Rig r(/*after_power_on=*/true);
  r.circuit.enables_with_heartbeat = 3;
  r.run_until_done();
  EXPECT_EQ(r.seen.passed, kAllSteps);
  EXPECT_EQ(r.seen.failed, 0);
  ASSERT_GE(r.gpio15_at_heartbeat.size(), 3u);
  EXPECT_TRUE(r.gpio15_at_heartbeat[1]);   // the second goes out with GPIO15 on
  EXPECT_FALSE(r.gpio15_at_heartbeat[2]);  // off again before the third
  // Off only after the second: GPB6 is read after it.
  ASSERT_GE(r.gpio15_changes.size(), 2u);
  EXPECT_FALSE(r.gpio15_changes[1].on);
  EXPECT_EQ(r.gpio15_changes[1].heartbeats, 2u);
}

TEST(MainSwitch, FW_S13_E263_a_watchdog_that_enables_with_the_first_heartbeat_fails_step_2) {
  Rig r(/*after_power_on=*/true);
  r.circuit.enables_with_heartbeat = 1;
  r.run_until_done();
  EXPECT_EQ(r.seen.failed, step_bit(2));
  EXPECT_FALSE(r.seen.warning_e249);
  // GPIO15 stays on until the second heartbeat has gone out.
  ASSERT_GE(r.gpio15_at_heartbeat.size(), 3u);
  EXPECT_TRUE(r.gpio15_at_heartbeat[1]);
  EXPECT_FALSE(r.gpio15_at_heartbeat[2]);
}

TEST(MainSwitch, FW_S13_E263_q1_shorted_fails_step_1_before_the_second_heartbeat) {
  Rig r(/*after_power_on=*/true);
  r.circuit.q1_short = true;
  std::size_t sent_before = 0;
  bool failed = false;
  while (!failed && r.clock.now < 10 * kOneSecond) {
    sent_before = r.circuit.heartbeats;
    failed = (r.next().main_switch.failed & step_bit(1)) != 0;
  }
  ASSERT_TRUE(failed);
  EXPECT_LE(sent_before, 1u);  // decided before the second goes out
  EXPECT_TRUE(r.seen.skipped & step_bit(2));
  r.run_until_done();
  // Step 2 never switched GPIO15 on: the first change is step 4.
  ASSERT_GE(r.gpio15_at_heartbeat.size(), 3u);
  for (std::size_t i = 0; i < 3; ++i) EXPECT_FALSE(r.gpio15_at_heartbeat[i]) << i;
}

TEST(MainSwitch, FW_S13_E263_step_1_waits_for_the_voltage_only_until_one_heartbeat_is_sent) {
  // +12V_SW still up in the first two cycles: step 1 fails in the cycle
  // with one heartbeat sent, step 2 is left out with the log entry.
  MainSwitch m(/*after_power_on=*/true);
  auto out = m.update(reading(0, false, true));
  EXPECT_EQ(out.events.failed, 0);
  out = m.update(reading(1, false, true));
  EXPECT_EQ(out.events.failed, step_bit(1));
  EXPECT_EQ(out.events.skipped, step_bit(2));
  EXPECT_TRUE(out.events.incomplete);
  EXPECT_FALSE(out.enable);
}

TEST(MainSwitch, FW_S13_E263_step_1_passes_late_with_enabled_gpio15_stays_on_until_the_second_heartbeat) {
  // Step 1 passes only in the second cycle and GPB3 already shows "enabled"
  // (a watchdog that enables with the first heartbeat): steps 1 and 2 are
  // not skipped, GPIO15 is on until the second heartbeat has gone out, then
  // GPB6 is read.
  MainSwitch m(/*after_power_on=*/true);
  m.update(reading(0, false, true));
  auto out = m.update(reading(1, true, false));
  EXPECT_EQ(out.events.passed, step_bit(1));
  EXPECT_EQ(out.events.skipped, 0);
  EXPECT_TRUE(out.enable);
  out = m.update(reading(2, true, true));
  EXPECT_EQ(out.events.failed, step_bit(2));
  EXPECT_FALSE(out.enable);
}

TEST(MainSwitch, FW_S13_E263_gpio15_stays_on_in_step_2_although_gpb6_shows_voltage_after_the_first) {
  // The reading after the first heartbeat does not judge step 2.
  MainSwitch m(/*after_power_on=*/true);
  auto out = m.update(reading(0, false, false));
  ASSERT_TRUE(out.enable);
  out = m.update(reading(1, true, true));
  EXPECT_TRUE(out.enable);
  EXPECT_EQ(out.events.failed, 0);
  EXPECT_EQ(out.events.passed, 0);
  out = m.update(reading(2, true, true));
  EXPECT_EQ(out.events.failed, step_bit(2));
  EXPECT_FALSE(out.enable);
}

TEST(MainSwitch, FW_S13_E263_E258_unusable_reading_while_step_2_waits_switches_gpio15_off) {
  MainSwitch m(/*after_power_on=*/true);
  m.update(reading(0, false, false));
  const auto out = m.update(unusable(1));
  EXPECT_FALSE(out.enable);
  EXPECT_EQ(out.events.skipped, step_bit(2));
  EXPECT_TRUE(out.events.incomplete);
  const auto later = m.update(reading(2, false, false));
  EXPECT_FALSE(later.enable);
  EXPECT_EQ(later.events.passed & step_bit(2), 0);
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

TEST(MainSwitch, FW_S14_FW_S17_valve_without_an_end_still_opens_and_closes_with_the_main_switch) {
  // The hardware test (#494): "co2_test open" gives no end. The valve opens
  // only once the main switch is on and closes when the enable is gone.
  Rig r;
  r.co2_plan.until_us = UINT64_MAX;
  while (!r.main_switch.on()) {
    ASSERT_LT(r.clock.now, 30'000'000u);
    const Cycle c = r.next();
    if (!r.main_switch.on()) {
      EXPECT_FALSE(c.co2_open) << r.clock.now;
    }
  }
  EXPECT_TRUE(r.next().co2_open);
  r.circuit.enables_with_heartbeat = -1;
  EXPECT_FALSE(r.next().co2_open);
  EXPECT_FALSE(r.chip.drives_high(kGpa0Co2));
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

// --- FW-S15, E250: the pause of the full self-test ---------------------------

namespace {

using logic::full_self_test::FullSelfTest;

// FW-S15, E250: GPB3 is read approx. 5 s after the last heartbeat (WD-02,
// approx. 3 s, plus approx. 2 s).
constexpr std::uint64_t kFiveSeconds = 5'000'000;
// FW-S15: without a reset within approx. 45 s the firmware gives up.
constexpr std::uint64_t kFortyFiveSeconds = 45'000'000;
// FW-S06: one cycle, approx. 250 ms.
constexpr std::uint64_t kCycle = 250'000;

// The device in operation, the main switch on, then the trigger. From the
// trigger on the enable stays there until the test changes it. Returns the
// time of the last heartbeat before the pause.
std::uint64_t start_pause(Rig& r) {
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  EXPECT_TRUE(r.main_switch.on());
  r.circuit.watchdog_forced = true;
  r.full_test_logic.request();
  const Cycle c = r.next();
  EXPECT_TRUE(c.full_self_test.started);
  EXPECT_FALSE(c.heartbeat);
  EXPECT_EQ(c.incomplete, logic::control_loop::Incomplete::kFullSelfTest);
  return r.last_heartbeat_us;
}

int reads(const Rig& r) {
  int n = 0;
  for (const auto& e : r.full_events) n += e.second.read ? 1 : 0;
  return n;
}

const logic::full_self_test::Step* find(const Rig& r, bool gave_up) {
  for (const auto& e : r.full_events) {
    if (gave_up ? e.second.gave_up : e.second.read) return &e.second;
  }
  return nullptr;
}

std::uint64_t time_of(const Rig& r, bool gave_up) {
  for (const auto& e : r.full_events) {
    if (gave_up ? e.second.gave_up : e.second.read) return e.first;
  }
  return 0;
}

}  // namespace

TEST(FullSelfTest, FW_S15_gpb3_is_read_once_approx_5_s_after_the_last_heartbeat_not_earlier) {
  Rig r;
  const std::uint64_t last = start_pause(r);
  const std::size_t sent = r.circuit.heartbeats;
  // The enable is still there up to 4.9 s into the pause: no read, no
  // warning before the time.
  while (r.loop.next_cycle_us() < last + kFiveSeconds - 100'000) {
    const Cycle c = r.next();
    EXPECT_FALSE(c.full_self_test.read) << r.clock.now;
    EXPECT_FALSE(c.heartbeat);
    EXPECT_FALSE(c.main_switch.enables_without_heartbeats);
  }
  r.circuit.watchdog_forced = false;
  r.run_for(10 * kOneSecond);
  EXPECT_EQ(reads(r), 1);
  EXPECT_GE(time_of(r, false), last + kFiveSeconds);
  EXPECT_LE(time_of(r, false), last + kFiveSeconds + kCycle);
  ASSERT_NE(find(r, false), nullptr);
  EXPECT_EQ(find(r, false)->result, Result::kNotEnabled);
  EXPECT_TRUE(find(r, false)->result_written);
  EXPECT_EQ(r.full_note.writes, (std::vector<Result>{Result::kNone, Result::kNotEnabled}));
  EXPECT_EQ(r.circuit.heartbeats, sent);  // the heartbeats stay held back
  EXPECT_EQ(r.seen.warnings_e249, 0);
}

TEST(FullSelfTest, FW_S15_enabled_at_the_read_goes_into_the_note_and_heartbeats_stay_held) {
  Rig r;
  // A program that keeps the enable (E250): start_pause() holds it.
  const std::uint64_t last = start_pause(r);
  const std::size_t sent = r.circuit.heartbeats;
  while (r.clock.now < last + kFortyFiveSeconds - kOneSecond) r.next();
  EXPECT_EQ(reads(r), 1);
  EXPECT_EQ(r.full_note.stored, Result::kEnabled);
  EXPECT_EQ(r.circuit.heartbeats, sent);
  EXPECT_EQ(find(r, true), nullptr);
  // In the pause itself no warning: it comes after the restart.
  EXPECT_EQ(r.seen.warnings_e249, 0);
}

TEST(FullSelfTest, FW_S15_no_reset_within_45_s_with_enabled_gives_both_warnings) {
  Rig r;
  const std::uint64_t last = start_pause(r);
  const std::size_t sent = r.circuit.heartbeats;
  r.run_for(kFortyFiveSeconds + kOneSecond);
  const auto* gave_up = find(r, true);
  ASSERT_NE(gave_up, nullptr);
  EXPECT_GE(time_of(r, true), last + kFortyFiveSeconds);
  EXPECT_LE(time_of(r, true), last + kFortyFiveSeconds + kCycle);
  EXPECT_TRUE(gave_up->enables_without_heartbeats);
  EXPECT_FALSE(gave_up->incomplete);
  EXPECT_TRUE(gave_up->note_deleted);
  EXPECT_FALSE(r.full_note.stored.has_value());
  // Heartbeats again from the cycle that gives up on.
  EXPECT_GT(r.circuit.heartbeats, sent);
  EXPECT_FALSE(r.full_test_logic.running());
}

TEST(FullSelfTest, FW_S15_no_reset_with_not_read_gives_the_warning_and_the_log_entry) {
  // Without the enable before the pause (here: a watchdog that never
  // enables) WD-02 cannot be checked.
  Rig r;
  r.circuit.enables_with_heartbeat = -1;
  r.run_for(4 * kOneSecond);
  r.full_test_logic.request();
  r.run_for(kFortyFiveSeconds + 2 * kOneSecond);
  ASSERT_NE(find(r, false), nullptr);
  EXPECT_EQ(find(r, false)->result, Result::kNotRead);
  const auto* gave_up = find(r, true);
  ASSERT_NE(gave_up, nullptr);
  EXPECT_FALSE(gave_up->enables_without_heartbeats);
  EXPECT_TRUE(gave_up->incomplete);
}

TEST(FullSelfTest, FW_S15_no_reset_with_not_enabled_gives_only_the_warning) {
  Rig r;
  start_pause(r);
  r.run_for(3 * kOneSecond);
  r.circuit.watchdog_forced = false;  // WD-02: off after approx. 3 s
  r.run_for(kFortyFiveSeconds);
  const auto* gave_up = find(r, true);
  ASSERT_NE(gave_up, nullptr);
  EXPECT_EQ(gave_up->result, Result::kNotEnabled);
  EXPECT_FALSE(gave_up->enables_without_heartbeats);
  EXPECT_FALSE(gave_up->incomplete);
}

TEST(FullSelfTest, FW_S15_i2c_error_at_the_read_gives_not_read) {
  TestFullNote note;
  FullSelfTest t(note);
  t.request();
  const std::uint64_t last = 750'000;
  EXPECT_TRUE(t.cycle(1'000'000, last, true).started);
  for (std::uint64_t now = 1'250'000; now < last + kFiveSeconds; now += kCycle) {
    const auto s = t.cycle(now, last, true);
    EXPECT_TRUE(s.hold);
    EXPECT_FALSE(s.read);
  }
  const auto s = t.cycle(last + kFiveSeconds, last, std::nullopt);
  EXPECT_TRUE(s.read);
  EXPECT_EQ(s.result, Result::kNotRead);
  EXPECT_EQ(note.stored, Result::kNotRead);
}

TEST(FullSelfTest, FW_S15_gpb3_not_enabled_before_the_pause_gives_not_read) {
  for (const std::optional<bool> before : {std::optional<bool>(false), std::optional<bool>()}) {
    TestFullNote note;
    FullSelfTest t(note);
    t.request();
    t.cycle(1'000'000, 750'000, before);
    const auto s = t.cycle(750'000 + kFiveSeconds, 750'000, false);
    EXPECT_TRUE(s.read);
    EXPECT_EQ(s.result, Result::kNotRead) << before.has_value();
  }
}

TEST(FullSelfTest, FW_S15_reads_exactly_once) {
  TestFullNote note;
  FullSelfTest t(note);
  t.request();
  t.cycle(1'000'000, 750'000, true);
  int n = 0;
  for (std::uint64_t now = 1'250'000; now < 40'000'000; now += kCycle) {
    n += t.cycle(now, 750'000, (now / kCycle) % 2 == 0).read ? 1 : 0;
  }
  EXPECT_EQ(n, 1);
  EXPECT_EQ(note.writes.size(), 2u);
}

TEST(FullSelfTest, E265_a_note_that_cannot_be_written_starts_no_pause) {
  TestFullNote note;
  note.write_fails = true;
  FullSelfTest t(note);
  t.request();
  const auto s = t.cycle(1'000'000, 750'000, true);
  EXPECT_TRUE(s.start_failed);
  EXPECT_FALSE(s.started);
  EXPECT_FALSE(s.hold);
  EXPECT_FALSE(t.running());
  // Nothing more without a new trigger.
  EXPECT_FALSE(t.cycle(1'250'000, 750'000, true).start_failed);
}

TEST(FullSelfTest, FW_S15_result_that_cannot_be_written_leaves_the_note_without_result) {
  TestFullNote note;
  FullSelfTest t(note);
  t.request();
  t.cycle(1'000'000, 750'000, true);
  note.write_fails = true;
  const auto s = t.cycle(750'000 + kFiveSeconds, 750'000, false);
  EXPECT_TRUE(s.read);
  EXPECT_FALSE(s.result_written);
  EXPECT_EQ(note.stored, Result::kNone);
  EXPECT_TRUE(t.cycle(750'000 + kFiveSeconds + kCycle, 750'000, false).hold);
}

TEST(FullSelfTest, E265_b_trigger_while_running_is_ignored) {
  TestFullNote note;
  FullSelfTest t(note);
  t.request();
  t.cycle(1'000'000, 750'000, true);
  t.request();
  std::uint64_t now = 1'250'000;
  int started = 0;
  bool gave_up = false;
  for (; !gave_up; now += kCycle) {
    const auto s = t.cycle(now, 750'000, false);
    started += s.started ? 1 : 0;
    gave_up = s.gave_up;
  }
  EXPECT_EQ(started, 0);
  EXPECT_FALSE(t.running());
  EXPECT_FALSE(t.cycle(now, now - kCycle, true).started);
  EXPECT_EQ(note.erases, 1);
}

TEST(FullSelfTest, E265_c_note_that_cannot_be_deleted_is_reported) {
  TestFullNote note;
  note.erase_fails = true;
  FullSelfTest t(note);
  t.request();
  t.cycle(1'000'000, 750'000, true);
  t.cycle(750'000 + kFiveSeconds, 750'000, false);
  const auto s = t.cycle(750'000 + kFortyFiveSeconds, 750'000, false);
  EXPECT_TRUE(s.gave_up);
  EXPECT_FALSE(s.note_deleted);
  EXPECT_FALSE(s.hold);
}

TEST(FullSelfTest, FW_S15_without_a_heartbeat_yet_counts_from_the_start) {
  TestFullNote note;
  FullSelfTest t(note);
  t.request();
  t.cycle(2'000'000, std::nullopt, true);
  EXPECT_FALSE(t.cycle(2'000'000 + kFiveSeconds - kCycle, std::nullopt, false).read);
  EXPECT_TRUE(t.cycle(2'000'000 + kFiveSeconds, std::nullopt, false).read);
}

// --- FW-S15, E249, E250: the start after the reset ---------------------------

TEST(FullSelfTest, FW_S15_note_enabled_gives_the_warning_after_the_restart_without_log_entry) {
  Rig r(/*after_power_on=*/true, Result::kEnabled);
  r.run_until_done();
  EXPECT_EQ(r.seen.warnings_e249, 1);
  EXPECT_EQ(r.seen.incomplete, 0);
  EXPECT_EQ(r.seen.passed, kAllSteps);  // all five steps run
}

TEST(FullSelfTest, FW_S15_note_not_enabled_gives_no_warning) {
  Rig r(/*after_power_on=*/true, Result::kNotEnabled);
  r.run_until_done();
  EXPECT_EQ(r.seen.warnings_e249, 0);
  EXPECT_EQ(r.seen.incomplete, 0);
  EXPECT_EQ(r.seen.passed, kAllSteps);
}

TEST(FullSelfTest, FW_S15_note_not_read_or_without_result_gives_the_log_entry) {
  for (const Result result : {Result::kNotRead, Result::kNone}) {
    Rig r(/*after_power_on=*/true, result);
    r.run_until_done();
    EXPECT_EQ(r.seen.warnings_e249, 0);
    EXPECT_EQ(r.seen.incomplete, 1);
    EXPECT_EQ(r.seen.passed, kAllSteps);
  }
}

TEST(FullSelfTest, FW_S15_enabled_in_the_pause_and_before_the_first_heartbeat_warn_once) {
  for (const bool power_on : {true, false}) {
    Rig r(power_on, Result::kEnabled);
    r.circuit.enables_with_heartbeat = 0;
    r.run_until_done();
    EXPECT_EQ(r.seen.warnings_e249, 1) << power_on;
    EXPECT_EQ(r.seen.incomplete, 0) << power_on;
  }
}

TEST(FullSelfTest, FW_S15_enabled_before_the_first_heartbeat_runs_step_1_not_step_2) {
  // The reset reason is not power-on: the warning comes all the same.
  Rig r(/*after_power_on=*/false, Result::kNotEnabled);
  r.circuit.enables_with_heartbeat = 0;
  r.run_until_done();
  EXPECT_EQ(r.seen.warnings_e249, 1);
  EXPECT_EQ(r.seen.incomplete, 0);  // the warning stands in for it
  EXPECT_EQ(r.seen.passed, kAllSteps & ~step_bit(2));
  EXPECT_EQ(r.seen.skipped, step_bit(2));
  // GPIO15 stays off until step 4: on (4), off (5), on.
  ASSERT_EQ(r.gpio15_changes.size(), 3u);
  EXPECT_TRUE(r.gpio15_changes[0].on);
}

TEST(FullSelfTest, FW_S15_enabled_before_the_first_heartbeat_step_1_finds_q2_shorted) {
  // GPIO15 off with the watchdog enabling: +12V_SW up means Q2 (or Q1)
  // shorted. Step 1 fails, step 2 is left out without the log entry.
  Rig r(/*after_power_on=*/false, Result::kNotEnabled);
  r.circuit.enables_with_heartbeat = 0;
  r.circuit.q2_short = true;
  r.run_until_done();
  EXPECT_TRUE(r.seen.failed & step_bit(1));
  EXPECT_EQ(r.seen.skipped, step_bit(2));
  EXPECT_EQ(r.seen.warnings_e249, 1);
  EXPECT_EQ(r.seen.incomplete, 0);
}

TEST(FullSelfTest, FW_S15_without_enable_step_2_runs_as_usual) {
  Rig r(/*after_power_on=*/true, Result::kNotEnabled);
  r.run_until_done();
  ASSERT_EQ(r.gpio15_changes.size(), 5u);
  EXPECT_LE(r.gpio15_changes[0].heartbeats, 1u);
}

TEST(FullSelfTest, FW_S15_enabled_before_the_first_heartbeat_with_a_locked_main_switch_gpio15_stays_off) {
  MainSwitch m(/*after_power_on=*/false, Result::kNotEnabled);
  logic::main_switch::Inputs in;
  in.watchdog_enables = true;
  in.voltage_behind = false;
  in.locked = true;
  int warnings = 0;
  std::uint8_t passed = 0;
  for (int i = 0; i < 200; ++i) {
    in.now_us = static_cast<std::uint64_t>(i) * 250'000;
    in.heartbeats_sent = static_cast<std::uint32_t>(i);
    in.first_heartbeat_us = 250'000;
    const auto out = m.update(in);
    warnings += out.events.enables_without_heartbeats ? 1 : 0;
    passed |= out.events.passed;
    EXPECT_FALSE(out.enable) << i;
  }
  EXPECT_EQ(warnings, 1);
  EXPECT_EQ(passed, step_bit(1));  // step 1 runs
  EXPECT_FALSE(m.on());
}

TEST(FullSelfTest, FW_S15_E263_enabled_after_the_first_heartbeat_runs_steps_1_and_2) {
  // FW-S13 applies in the full test too (E263, answer B on #427): "enabled"
  // only after the first heartbeat leaves out nothing, GPIO15 is on until
  // the second heartbeat has gone out, then GPB6 is read. No warning: not
  // before the first heartbeat.
  MainSwitch m(/*after_power_on=*/true, Result::kNotEnabled);
  m.update(unusable(0));
  auto out = m.update(reading(1, true, false));
  EXPECT_FALSE(out.events.enables_without_heartbeats);
  EXPECT_EQ(out.events.passed, step_bit(1));
  EXPECT_EQ(out.events.skipped, 0);
  EXPECT_FALSE(out.events.incomplete);
  EXPECT_TRUE(out.enable);  // step 2
  // The enabling watchdog lets Q1 conduct: step 2 fails (warning).
  out = m.update(reading(2, true, true));
  EXPECT_EQ(out.events.failed, step_bit(2));
  EXPECT_FALSE(out.events.incomplete);
  EXPECT_FALSE(out.enable);
}

TEST(FullSelfTest, FW_S15_E263_a_watchdog_that_enables_with_the_second_heartbeat_fails_step_2) {
  Rig r(/*after_power_on=*/false, Result::kNotEnabled);
  r.circuit.enables_with_heartbeat = 2;
  r.run_until_done();
  EXPECT_EQ(r.seen.failed, step_bit(2));
  EXPECT_EQ(r.seen.warnings_e249, 0);
  EXPECT_EQ(r.seen.incomplete, 0);
}

// --- FW-S10, FW-S11 (E266): one way back after GPB3 "not enabled" ---------

namespace {

using logic::re_enable::Source;

// FW-O02: a CO2 time longer than every test.
constexpr std::uint64_t kAllDay = 100ULL * 3600 * 1'000'000;
// FW-S11: approx. 60 s of stable enable bring GPIO15 and the loads back.
constexpr std::uint64_t kSixtySeconds = 60'000'000;
// Connection table G15 (GPA2 High = circulation pump off) and B11 (GPB7,
// clear the lockout).
constexpr int kGpa2PumpOff = 2;
constexpr int kGpb7 = 15;

// In operation, the main switch on and the CO2 valve open.
void start_on(Rig& r) {
  r.co2_plan.until_us = kAllDay;
  r.run_until_done();
  r.run_for(2 * kOneSecond);
  ASSERT_TRUE(r.main_switch.on());
  ASSERT_TRUE(r.next().co2_open);
}

// FW-S10: the heartbeats held for `pause_us`. WD-02 removes the enable after
// approx. 3 s of them; WD-04 gives it back with the third heartbeat after
// the pause, or never when the watchdog locks out (WD-06).
void pause_heartbeats(Rig& r, std::uint64_t pause_us, bool locks_out = false) {
  r.hold_heartbeats = true;
  const std::uint64_t until = r.clock.now + pause_us;
  const std::uint64_t removed_at = r.clock.now + kThreeSeconds;
  while (r.clock.now < until) {
    if (r.clock.now >= removed_at) {
      r.circuit.enables_with_heartbeat =
          locks_out ? -1 : static_cast<int>(r.circuit.heartbeats) + 3;
    }
    r.next();
  }
  r.hold_heartbeats = false;
}

// When the enable, the main switch "on" (FW-S14) and the CO2 valve came
// back after a way back, as times of the cycle.
struct Return {
  std::uint64_t enable = 0;
  std::uint64_t gpio15 = 0;
  std::uint64_t on = 0;
  std::uint64_t co2 = 0;
};

Return run_until_co2_open(Rig& r, std::uint64_t at_most_us) {
  Return back;
  const std::uint64_t until = r.clock.now + at_most_us;
  while (back.co2 == 0 && r.clock.now < until) {
    const Cycle c = r.next();
    if (back.enable == 0 && r.circuit.enable()) back.enable = r.clock.now;
    if (back.gpio15 == 0 && c.enable) back.gpio15 = r.clock.now;
    if (back.on == 0 && r.main_switch.on()) back.on = r.clock.now;
    if (c.co2_open) back.co2 = r.clock.now;
  }
  return back;
}

}  // namespace

TEST(WayBack, FW_S10_heartbeats_held_5_s_loads_off_and_back_only_after_the_new_enable_with_one_notice) {
  Rig r;
  start_on(r);
  pause_heartbeats(r, 5 * kOneSecond);
  // The loads are off individually, GPIO15 stays on, the circulation pump
  // runs; one notice, no alarm.
  EXPECT_EQ(r.interventions, 1);
  EXPECT_EQ(r.no_enable_raised, 0);
  EXPECT_TRUE(r.circuit.gpio15);
  EXPECT_FALSE(r.main_switch.on());
  EXPECT_FALSE(r.chip.drives_high(kGpa0Co2));
  EXPECT_FALSE(r.chip.drives_high(kGpa2PumpOff));
  EXPECT_FALSE(r.loop.re_enable_page_shown());
  const std::uint64_t resumed = r.clock.now;
  const Return back = run_until_co2_open(r, 10 * kOneSecond);
  ASSERT_NE(back.co2, 0u);
  ASSERT_NE(back.enable, 0u);
  // FW-S14: the valve only once the main switch counts as on, more than
  // approx. 1 s after the new enable; without the 60 s of FW-S11.
  EXPECT_GT(back.on - back.enable, kOneSecond);
  EXPECT_GE(back.co2, back.on);
  EXPECT_LT(back.co2 - resumed, 5 * kOneSecond);
  EXPECT_EQ(r.interventions, 1);
  EXPECT_EQ(r.no_enable_raised, 0);
  EXPECT_EQ(r.seen.failed, 0);
}

TEST(WayBack, FW_S10_short_gap_without_intervention_gives_no_notice) {
  // WD-02 removes the enable only after approx. 3 s: a gap of 2 s leaves it.
  Rig r;
  start_on(r);
  pause_heartbeats(r, 2 * kOneSecond);
  r.run_for(5 * kOneSecond);
  EXPECT_EQ(r.interventions, 0);
  EXPECT_EQ(r.no_enable_raised, 0);
  EXPECT_TRUE(r.next().co2_open);
}

TEST(WayBack, FW_S10_FW_S11_enable_not_back_within_3_s_of_heartbeats_becomes_the_alarm) {
  // The intervention was the one that locks out (WD-06): the enable does
  // not come back, and after approx. 3 s of heartbeats without a gap FW-S11
  // takes over on the same way back.
  Rig r;
  start_on(r);
  pause_heartbeats(r, 5 * kOneSecond, /*locks_out=*/true);
  EXPECT_EQ(r.interventions, 1);
  EXPECT_TRUE(r.circuit.gpio15);
  r.run_for(2'500'000);
  EXPECT_EQ(r.no_enable_raised, 0);
  EXPECT_TRUE(r.circuit.gpio15);
  r.run_for(kOneSecond);
  EXPECT_EQ(r.no_enable_raised, 1);
  EXPECT_FALSE(r.circuit.gpio15);
  EXPECT_TRUE(r.main_switch.no_enable_alarm());
  EXPECT_TRUE(r.loop.re_enable_page_shown());
  EXPECT_EQ(r.interventions, 1);
}

TEST(WayBack, FW_S11_gpb3_lost_while_heartbeats_run_gpio15_and_loads_off_in_that_cycle_with_the_alarm) {
  Rig r;
  start_on(r);
  r.circuit.enables_with_heartbeat = -1;  // ATtiny out of its socket
  const Cycle c = r.next();
  EXPECT_TRUE(c.main_switch.no_enable_raised);
  EXPECT_FALSE(c.main_switch.intervention);
  EXPECT_FALSE(c.enable);
  EXPECT_FALSE(r.circuit.gpio15);
  EXPECT_FALSE(c.co2_open);
  EXPECT_FALSE(r.chip.drives_high(kGpa0Co2));
  EXPECT_FALSE(r.chip.drives_high(kGpa2PumpOff));  // the pump keeps running
  EXPECT_TRUE(r.loop.re_enable_page_shown());
  r.run_for(30 * kOneSecond);
  EXPECT_EQ(r.no_enable_raised, 1);
  EXPECT_EQ(r.no_enable_ended, 0);
  EXPECT_FALSE(r.circuit.gpio15);
  EXPECT_EQ(r.seen.failed, 0);
}

TEST(WayBack, FW_S11_loads_come_back_after_60_s_of_stable_enable_and_not_after_59_s) {
  Rig r;
  start_on(r);
  r.circuit.enables_with_heartbeat = -1;
  r.run_for(5 * kOneSecond);
  r.circuit.enables_with_heartbeat = 0;  // the enable is back
  r.next();                              // the first reading with it
  const std::uint64_t t0 = r.clock.now;
  while (r.clock.now < t0 + 59 * kOneSecond + 3 * kCycle) {
    const Cycle c = r.next();
    EXPECT_FALSE(c.enable) << r.clock.now - t0;
    EXPECT_FALSE(c.co2_open) << r.clock.now - t0;
  }
  EXPECT_TRUE(r.main_switch.no_enable_alarm());
  EXPECT_EQ(r.no_enable_ended, 0);
  const Cycle at60 = r.next();
  EXPECT_EQ(r.clock.now - t0, kSixtySeconds);
  EXPECT_TRUE(at60.enable);
  EXPECT_TRUE(at60.main_switch.no_enable_ended);
  EXPECT_FALSE(r.main_switch.no_enable_alarm());
  EXPECT_FALSE(r.loop.re_enable_page_shown());
  // FW-S14 as after FW-S10: the valve once GPIO15 and the enable held for
  // more than approx. 1 s.
  const Return back = run_until_co2_open(r, 5 * kOneSecond);
  ASSERT_NE(back.co2, 0u);
  EXPECT_GT(back.on - t0, kSixtySeconds + kOneSecond);
  EXPECT_GE(back.co2, back.on);
  EXPECT_EQ(r.no_enable_raised, 1);
  EXPECT_EQ(r.no_enable_ended, 1);
}

TEST(WayBack, FW_S11_flickering_gpb3_while_heartbeats_run_gives_the_same_reaction) {
  // A loose contact: GPB3 drops for 250 ms every 750 ms for 10 s.
  Rig r;
  start_on(r);
  for (int i = 0; i < 40; ++i) {
    r.circuit.enables_with_heartbeat = (i % 3 == 0) ? -1 : 0;
    const Cycle c = r.next();
    EXPECT_FALSE(c.enable) << i;
    EXPECT_FALSE(c.co2_open) << i;
    EXPECT_FALSE(r.main_switch.on()) << i;
  }
  // The same reaction as without the ATtiny: one alarm for the episode, no
  // notice, no alarm of the self-test (no "Main switch faulty" either: that
  // comes only from U13, FW-S16).
  EXPECT_EQ(r.no_enable_raised, 1);
  EXPECT_EQ(r.interventions, 0);
  EXPECT_EQ(r.seen.failed, 0);
  // Back after approx. 60 s of stable enable from the last dropout.
  r.circuit.enables_with_heartbeat = 0;
  const std::uint64_t stable_from = r.clock.now;
  const Return back = run_until_co2_open(r, 70 * kOneSecond);
  ASSERT_NE(back.co2, 0u);
  EXPECT_GE(back.gpio15 - stable_from, kSixtySeconds);
  EXPECT_LE(back.gpio15 - stable_from, kSixtySeconds + 2 * kCycle);
  EXPECT_EQ(r.no_enable_ended, 1);
}

TEST(WayBack, FW_S11_loads_come_back_every_time_also_the_fourth_time_within_24_h) {
  // E266: no count on the ESP32, the watchdog counts (WD-06).
  Rig r;
  start_on(r);
  for (int k = 1; k <= 4; ++k) {
    r.circuit.enables_with_heartbeat = -1;
    r.run_for(10 * kOneSecond);
    EXPECT_FALSE(r.circuit.gpio15) << k;
    r.circuit.enables_with_heartbeat = 0;
    const Return back = run_until_co2_open(r, 70 * kOneSecond);
    EXPECT_NE(back.co2, 0u) << k;
    EXPECT_TRUE(r.main_switch.on()) << k;
    EXPECT_EQ(r.no_enable_raised, k);
    EXPECT_EQ(r.no_enable_ended, k);
    r.run_for(3600 * kOneSecond);  // an hour later, the next time
  }
  EXPECT_LT(r.clock.now, 24 * 3600 * kOneSecond);
}

TEST(WayBack, FW_S11_without_the_watchdog_the_alarm_comes_approx_3_s_after_the_first_heartbeat) {
  Rig r;
  r.co2_plan.until_us = kAllDay;
  r.circuit.enables_with_heartbeat = -1;  // ATtiny out of its socket
  bool first_seen = false;
  std::uint64_t first = 0;
  std::uint64_t raised_at = 0;
  while (raised_at == 0 && r.clock.now < 10 * kOneSecond) {
    const Cycle c = r.next();
    if (c.heartbeat && !first_seen) {
      first_seen = true;
      first = r.clock.now;
    }
    if (c.main_switch.no_enable_raised) raised_at = r.clock.now;
  }
  ASSERT_NE(raised_at, 0u);
  EXPECT_GE(raised_at - first, kThreeSeconds);
  EXPECT_LE(raised_at - first, kThreeSeconds + kCycle);
  EXPECT_FALSE(r.circuit.gpio15);
  EXPECT_TRUE(r.loop.re_enable_page_shown());
  // The ATtiny back in its socket: it enables with the third heartbeat, the
  // main switch follows after approx. 60 s of stable enable.
  r.circuit.enables_with_heartbeat = static_cast<int>(r.circuit.heartbeats) + 3;
  const Return back = run_until_co2_open(r, 70 * kOneSecond);
  ASSERT_NE(back.co2, 0u);
  EXPECT_GE(back.gpio15 - back.enable, kSixtySeconds);
  EXPECT_EQ(r.no_enable_raised, 1);
  EXPECT_EQ(r.no_enable_ended, 1);
}

namespace {

// The main switch alone, in operation after a software restart with the
// enable (steps 1 and 2 skipped), with the heartbeats running without a gap
// since 0. The voltage behind follows GPIO15 of the call before.
struct Operating {
  MainSwitch m{/*after_power_on=*/false};
  logic::main_switch::Inputs in;
  bool gpio15 = false;
  int i = 0;
  Operating() {
    in.gapless_since_us = 0;
    while (!m.self_test_done() && i < 100) step(true);
    for (int k = 0; k < 20; ++k) step(true);  // 5 s
  }
  logic::main_switch::Output step(std::optional<bool> enables) {
    in.now_us = static_cast<std::uint64_t>(i) * kCycle;
    in.heartbeats_sent = static_cast<std::uint32_t>(i);
    in.watchdog_enables = enables;
    in.voltage_behind = enables.has_value() ? std::optional<bool>(gpio15 && *enables) : std::nullopt;
    ++i;
    const auto out = m.update(in);
    gpio15 = out.enable;
    return out;
  }
};

}  // namespace

TEST(WayBack, FW_S11_E258_unusable_reading_starts_the_60_s_again) {
  Operating o;
  ASSERT_TRUE(o.m.on());
  EXPECT_TRUE(o.step(false).events.no_enable_raised);
  for (int k = 0; k < 120; ++k) EXPECT_FALSE(o.step(true).enable);  // 30 s
  EXPECT_FALSE(o.step(std::nullopt).enable);
  // 60 s from the first usable reading after it, not from the first enable.
  for (int k = 0; k < 240; ++k) EXPECT_FALSE(o.step(true).enable) << k;  // 0-59.75 s
  const auto out = o.step(true);
  EXPECT_TRUE(out.enable);
  EXPECT_TRUE(out.events.no_enable_ended);
}

TEST(WayBack, FW_S10_without_heartbeats_dropout_is_an_intervention_not_the_alarm) {
  // FW-S10: GPB3 "not enabled" while the last heartbeat is more than approx.
  // 1 s ago.
  Operating o;
  o.in.gapless_since_us.reset();
  const auto out = o.step(false);
  EXPECT_TRUE(out.events.intervention);
  EXPECT_FALSE(out.events.no_enable_raised);
  EXPECT_TRUE(out.enable);  // GPIO15 stays on
  EXPECT_FALSE(o.m.on());   // the loads are off
}

// --- FW-S12, E269: "Re-enable" ---------------------------------------------

TEST(ReEnable, FW_S12_press_on_the_page_gives_gpb7_high_in_the_middle_of_the_window_of_wd_08) {
  Rig r;
  start_on(r);
  r.circuit.enables_with_heartbeat = -1;
  r.next();
  ASSERT_TRUE(r.loop.re_enable_page_shown());
  const auto pressed = r.loop.press_re_enable(Source::kDevice).pressed;
  EXPECT_TRUE(pressed.pattern);
  EXPECT_TRUE(pressed.lift_locks);  // FW-S57, the hook for #344
  std::uint64_t high_from = 0;
  std::uint64_t low_at = 0;
  const std::uint64_t until = r.clock.now + 10 * kOneSecond;
  while (low_at == 0 && r.clock.now < until) {
    const Cycle c = r.next();
    EXPECT_EQ(c.gpb7, r.chip.drives_high(kGpb7));
    if (c.gpb7 && high_from == 0) high_from = r.clock.now;
    if (!c.gpb7 && high_from != 0) low_at = r.clock.now;
  }
  ASSERT_NE(low_at, 0u);
  // WD-08: 2.5-5 s; the middle is 3.75 s.
  EXPECT_GE(low_at - high_from, 3'500'000u);
  EXPECT_LE(low_at - high_from, 4'000'000u);
  for (int k = 0; k < 40; ++k) EXPECT_FALSE(r.next().gpb7);
}

TEST(ReEnable, FW_S12_no_command_from_the_web_app_produces_the_pattern) {
  Rig r;
  start_on(r);
  r.circuit.enables_with_heartbeat = -1;
  r.next();
  ASSERT_TRUE(r.loop.re_enable_page_shown());
  EXPECT_FALSE(r.loop.press_re_enable(Source::kWebApp).pressed.pattern);
  for (int k = 0; k < 40; ++k) {
    EXPECT_FALSE(r.next().gpb7);
    EXPECT_FALSE(r.chip.drives_high(kGpb7));
  }
}

TEST(ReEnable, E269_press_without_the_page_does_nothing) {
  Rig r;
  start_on(r);
  // In operation, and during an intervention (a notice, no page).
  EXPECT_FALSE(r.loop.press_re_enable(Source::kDevice).pressed.pattern);
  pause_heartbeats(r, 3 * kOneSecond + kCycle);
  ASSERT_EQ(r.interventions, 1);
  EXPECT_FALSE(r.loop.re_enable_page_shown());
  EXPECT_FALSE(r.loop.press_re_enable(Source::kDevice).pressed.pattern);
  for (int k = 0; k < 40; ++k) EXPECT_FALSE(r.next().gpb7);
}

TEST(ReEnable, FW_S12_without_the_enable_after_the_pattern_the_alarm_stays_and_no_second_alarm) {
  // The watchdog is unpowered: the pattern changes nothing (E266 (3)).
  Rig r;
  start_on(r);
  r.circuit.enables_with_heartbeat = -1;
  r.next();
  ASSERT_TRUE(r.loop.press_re_enable(Source::kDevice).pressed.pattern);
  const auto failed_before = r.seen.failed;
  r.run_for(30 * kOneSecond);
  EXPECT_EQ(r.no_enable_raised, 1);
  EXPECT_EQ(r.no_enable_ended, 0);
  EXPECT_EQ(r.interventions, 0);
  EXPECT_EQ(r.seen.failed, failed_before);
  EXPECT_TRUE(r.main_switch.no_enable_alarm());
  EXPECT_TRUE(r.loop.re_enable_page_shown());
  EXPECT_FALSE(r.circuit.gpio15);
}

TEST(ReEnable, FW_S12_locked_out_watchdog_enables_after_re_enable_and_the_loads_follow) {
  Rig r;
  start_on(r);
  r.watchdog_reads_gpb7 = true;
  r.circuit.enables_with_heartbeat = -1;  // locked out (WD-06)
  r.next();
  ASSERT_TRUE(r.loop.press_re_enable(Source::kDevice).pressed.pattern);
  r.run_for(5 * kOneSecond);
  EXPECT_EQ(r.lockouts_cleared, 1);
  EXPECT_TRUE(r.circuit.enable());
  const Return back = run_until_co2_open(r, 70 * kOneSecond);
  ASSERT_NE(back.co2, 0u);
  EXPECT_EQ(r.no_enable_raised, 1);
  EXPECT_EQ(r.no_enable_ended, 1);
}

// --- FW-S19, FW-S57 (E268): failed starts and locks in the control loop ----

namespace {

using logic::locks::Element;
using logic::re_enable::Page;

// FW-S57: a store that holds the locks of `elements` (bits), as after an
// earlier start.
void store_locks(SimulatedLockStore& s, std::uint8_t elements) {
  logic::locks::Locks l(s);
  l.start();
  if (elements & logic::locks::bit(Element::kMainSwitch)) {
    l.lock(Element::kMainSwitch, logic::locks::kFailedStarts);
  }
  if (elements & logic::locks::bit(Element::kCo2Valve)) {
    l.lock(Element::kCo2Valve, logic::locks::kFailedStarts);
  }
}

// FW-S19, E268 (2): a start of the device that ends with the power pulled
// while the note of `e` is in the NVS (within the approx. 2 s after its
// switch-on).
void start_and_pull_power_at(SimulatedLockStore& s, Element e) {
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  r.co2_plan.until_us = kAllDay;
  while (s.held_note() != e && r.clock.now < 30 * kOneSecond) r.next();
  ASSERT_EQ(s.held_note(), e);
}

}  // namespace

TEST(Locks, FW_S19_the_note_of_the_main_switch_is_in_the_nvs_before_gpio15_goes_on_with_the_enable) {
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  r.co2_plan.until_us = kAllDay;
  r.run_until_done();
  r.run_for(5 * kOneSecond);
  ASSERT_TRUE(r.main_switch.on());
  // Step 4 and the switch-on for the operation after step 5: both with the
  // note, both within the approx. 2 s.
  ASSERT_EQ(r.note_at_enable.size(), 2u);
  for (const auto& note : r.note_at_enable) EXPECT_EQ(note, Element::kMainSwitch);
  EXPECT_NE(s.held_note(), Element::kMainSwitch);  // deleted again
}

TEST(Locks, FW_S19_FW_S13_a_late_enable_still_has_the_note_and_step_2_writes_none) {
  // FW-S13: the enable may come up to approx. 3 s after the first
  // heartbeat, here with the 12th (approx. 2.75 s), more than 2 s after
  // step 2. A note written in step 2 would be deleted as "successful"
  // before Q1 ever conducts, and step 4 would run without it.
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  r.circuit.enables_with_heartbeat = 12;
  r.run_for(10 * kOneSecond);
  ASSERT_TRUE(r.main_switch.on());
  ASSERT_FALSE(r.note_without_enable.empty());  // step 2 ran
  for (const auto& note : r.note_without_enable) EXPECT_FALSE(note.has_value());
  ASSERT_FALSE(r.note_at_enable.empty());
  for (const auto& note : r.note_at_enable) EXPECT_EQ(note, Element::kMainSwitch);
}

TEST(Locks, FW_S19_the_co2_valve_opens_first_after_the_note_of_the_main_switch_with_its_own_note) {
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  r.co2_plan.until_us = kAllDay;
  bool main_deleted = false;
  bool opened = false;
  while (!opened && r.clock.now < 20 * kOneSecond) {
    const Cycle c = r.next();
    if (c.locks.note_deleted == Element::kMainSwitch) main_deleted = true;
    if (c.co2_open) {
      opened = true;
      EXPECT_TRUE(main_deleted);
      EXPECT_EQ(c.locks.note_written, Element::kCo2Valve);
      EXPECT_EQ(s.held_note(), Element::kCo2Valve);
    }
  }
  ASSERT_TRUE(opened);
  r.run_for(3 * kOneSecond);
  EXPECT_FALSE(s.held_note().has_value());
  EXPECT_TRUE(r.next().co2_open);
}

TEST(Locks, FW_S19_three_failed_starts_at_the_co2_valve_lock_only_the_co2_valve) {
  SimulatedLockStore s;
  for (int k = 0; k < 3; ++k) start_and_pull_power_at(s, Element::kCo2Valve);
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  EXPECT_EQ(r.locks_started.failed_start, Element::kCo2Valve);
  EXPECT_EQ(r.locks_started.newly_locked, logic::locks::bit(Element::kCo2Valve));
  r.co2_plan.until_us = kAllDay;
  r.run_until_done();
  r.run_for(10 * kOneSecond);
  EXPECT_TRUE(r.main_switch.on());  // the main switch runs
  EXPECT_FALSE(r.next().co2_open);
  EXPECT_EQ(r.loop.re_enable_page(), Page::kCo2ValveLocked);
}

TEST(Locks, FW_S19_three_failed_starts_at_the_enable_lock_only_the_main_switch) {
  SimulatedLockStore s;
  for (int k = 0; k < 3; ++k) start_and_pull_power_at(s, Element::kMainSwitch);
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  EXPECT_EQ(r.locks_started.failed_start, Element::kMainSwitch);
  EXPECT_EQ(r.locks_started.newly_locked, logic::locks::bit(Element::kMainSwitch));
  EXPECT_FALSE(r.locks->locked(Element::kCo2Valve));
  EXPECT_EQ(r.loop.re_enable_page(), Page::kMainSwitchLocked);
}

TEST(Locks, FW_S57_locked_main_switch_keeps_gpio15_and_the_loads_off_and_shows_the_page) {
  SimulatedLockStore s;
  store_locks(s, logic::locks::bit(Element::kMainSwitch));
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  r.co2_plan.until_us = kAllDay;
  while (r.clock.now < 20 * kOneSecond) {
    const Cycle c = r.next();
    EXPECT_FALSE(c.enable);
    EXPECT_FALSE(c.co2_open);
    EXPECT_FALSE(r.circuit.gpio15);
  }
  EXPECT_FALSE(r.main_switch.on());
  EXPECT_TRUE(r.loop.re_enable_page_shown());
  EXPECT_EQ(r.loop.re_enable_page(), Page::kMainSwitchLocked);
  EXPECT_FALSE(s.held_note().has_value());  // nothing switched on, no note
  EXPECT_EQ(r.seen.failed, 0);              // only the alarm of the cause (E200)
}

TEST(Locks, FW_S57_locked_co2_valve_stays_closed_while_the_main_switch_runs) {
  SimulatedLockStore s;
  store_locks(s, logic::locks::bit(Element::kCo2Valve));
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  r.co2_plan.until_us = kAllDay;
  r.run_until_done();
  for (int k = 0; k < 40; ++k) EXPECT_FALSE(r.next().co2_open);
  EXPECT_TRUE(r.main_switch.on());
  EXPECT_EQ(r.loop.re_enable_page(), Page::kCo2ValveLocked);
}

TEST(Locks, FW_S12_FW_S57_one_re_enable_on_the_device_lifts_every_lock_and_sends_the_pattern) {
  SimulatedLockStore s;
  store_locks(s, logic::locks::bit(Element::kMainSwitch) | logic::locks::bit(Element::kCo2Valve));
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  r.co2_plan.until_us = kAllDay;
  r.run_for(10 * kOneSecond);
  ASSERT_EQ(r.loop.re_enable_page(), Page::kMainSwitchLocked);
  const auto press = r.loop.press_re_enable(Source::kDevice);
  EXPECT_TRUE(press.pressed.pattern);
  EXPECT_EQ(press.lifted,
            logic::locks::bit(Element::kMainSwitch) | logic::locks::bit(Element::kCo2Valve));
  EXPECT_TRUE(press.lifted_stored);
  EXPECT_FALSE(r.locks->any());
  EXPECT_EQ(r.loop.re_enable_page(), Page::kNone);
  EXPECT_TRUE(r.next().gpb7);  // the pattern of FW-S12
  // The main switch comes on with its note, then the CO2 valve with its own.
  const Return back = run_until_co2_open(r, 10 * kOneSecond);
  ASSERT_NE(back.co2, 0u);
  ASSERT_FALSE(r.note_at_enable.empty());
  EXPECT_EQ(r.note_at_enable.front(), Element::kMainSwitch);
  // Lifted in the NVS too: the next start has no lock.
  Rig after(/*after_power_on=*/true, std::nullopt, &s);
  EXPECT_FALSE(after.locks->any());
}

TEST(Locks, FW_S12_FW_S57_a_press_from_the_web_app_lifts_no_lock_of_failed_starts) {
  SimulatedLockStore s;
  store_locks(s, logic::locks::bit(Element::kMainSwitch));
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  r.run_for(5 * kOneSecond);
  const auto press = r.loop.press_re_enable(Source::kWebApp);
  EXPECT_FALSE(press.pressed.pattern);
  EXPECT_EQ(press.lifted, 0);
  EXPECT_TRUE(r.locks->locked(Element::kMainSwitch));
}

TEST(Locks, FW_S57_E268_unreadable_store_the_device_runs_without_a_lock) {
  SimulatedLockStore s;
  store_locks(s, logic::locks::bit(Element::kMainSwitch));
  s.read_fails = true;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  EXPECT_TRUE(r.locks_started.unreadable);
  r.co2_plan.until_us = kAllDay;
  const Return back = run_until_co2_open(r, 20 * kOneSecond);
  EXPECT_NE(back.co2, 0u);
  EXPECT_FALSE(r.loop.re_enable_page_shown());
}

// --- FW-S29 (E267): the feedback of the CO2 switch at GPA6 -----------------

namespace {

constexpr std::uint8_t kBothElements =
    logic::locks::bit(Element::kMainSwitch) | logic::locks::bit(Element::kCo2Valve);

// In operation with the locks attached, the main switch on; the CO2 valve
// open within the CO2 time (`co2_time`) or closed outside it.
void start_with_feedback(Rig& r, bool co2_time) {
  r.co2_plan.until_us = co2_time ? kAllDay : 0;
  r.run_until_done();
  r.run_for(5 * kOneSecond);
  ASSERT_TRUE(r.main_switch.on());
  ASSERT_EQ(r.chip.drives_high(kGpa0Co2), co2_time);
}

// What the check gave over `us`, and when its first event came.
struct Feedback {
  int unpowered = 0;
  int energized = 0;
  std::uint64_t energized_at = 0;
  bool enable_in_that_cycle = true;
  bool co2_open_in_that_cycle = true;
};

Feedback watch(Rig& r, std::uint64_t us) {
  Feedback f;
  const std::uint64_t until = r.clock.now + us;
  while (r.clock.now < until) {
    const Cycle c = r.next();
    f.unpowered += c.co2_feedback.unpowered_raised ? 1 : 0;
    if (c.co2_feedback.energized) {
      ++f.energized;
      f.energized_at = r.clock.now;
      f.enable_in_that_cycle = c.enable;
      f.co2_open_in_that_cycle = c.co2_open;
    }
  }
  return f;
}

}  // namespace

TEST(Co2Feedback, FW_S29_valve_closed_and_unpowered_gives_nothing) {
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  start_with_feedback(r, /*co2_time=*/false);
  const Feedback f = watch(r, 20 * kOneSecond);
  EXPECT_EQ(f.unpowered + f.energized, 0);
  EXPECT_TRUE(r.main_switch.on());
  EXPECT_FALSE(r.locks->any());
}

TEST(Co2Feedback, FW_S29_valve_open_and_energized_gives_nothing) {
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  start_with_feedback(r, /*co2_time=*/true);
  const Feedback f = watch(r, 20 * kOneSecond);
  EXPECT_EQ(f.unpowered + f.energized, 0);
  EXPECT_TRUE(r.chip.drives_high(kGpa0Co2));
}

TEST(Co2Feedback, FW_S29_E267_energized_while_closed_opens_the_main_switch_at_once_and_locks_both) {
  // Outside the CO2 time (the valve should be closed): the switch shorted.
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  start_with_feedback(r, /*co2_time=*/false);
  r.circuit.co2_switch_short = true;
  const std::uint64_t from = r.clock.now;
  const Feedback f = watch(r, 5 * kOneSecond);
  ASSERT_EQ(f.energized, 1);
  // After approx. 2 s without a break (the first reading with the mismatch
  // is the next cycle after `from`).
  EXPECT_GE(f.energized_at - from, 2'000'000u);
  EXPECT_LE(f.energized_at - from, 2'500'000u);
  // The main switch off in that cycle, at once.
  EXPECT_FALSE(f.enable_in_that_cycle);
  EXPECT_FALSE(f.co2_open_in_that_cycle);
  EXPECT_FALSE(r.circuit.gpio15);
  // CO2 and the main switch locked with the cause, the page names it.
  EXPECT_TRUE(r.locks->causes(Element::kCo2Valve) & logic::locks::kCo2Energized);
  EXPECT_TRUE(r.locks->causes(Element::kMainSwitch) & logic::locks::kCo2Energized);
  EXPECT_EQ(r.loop.re_enable_page(), Page::kCo2Energized);
  // GPIO15 stays off.
  r.run_for(20 * kOneSecond);
  EXPECT_FALSE(r.circuit.gpio15);
  EXPECT_FALSE(r.main_switch.on());
}

TEST(Co2Feedback, FW_S29_E267_energized_within_the_co2_time_opens_the_main_switch_at_once) {
  // Within the CO2 time with CO2 locked (failed starts, FW-S19): the valve
  // should be closed, the check runs, a pulled valve cable reads
  // "energized". E267 (1): off at once, not only at the end of the CO2 time.
  SimulatedLockStore s;
  store_locks(s, logic::locks::bit(Element::kCo2Valve));
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  r.co2_plan.until_us = kAllDay;
  r.run_until_done();
  r.run_for(5 * kOneSecond);
  ASSERT_TRUE(r.main_switch.on());
  ASSERT_FALSE(r.chip.drives_high(kGpa0Co2));
  r.circuit.co2_cable_pulled = true;
  const Feedback f = watch(r, 5 * kOneSecond);
  ASSERT_EQ(f.energized, 1);
  EXPECT_FALSE(f.enable_in_that_cycle);
  EXPECT_FALSE(r.circuit.gpio15);
  EXPECT_TRUE(r.locks->causes(Element::kMainSwitch) & logic::locks::kCo2Energized);
}

TEST(Co2Feedback, FW_S29_energized_for_1_5_s_gives_nothing) {
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  start_with_feedback(r, /*co2_time=*/false);
  r.circuit.co2_switch_short = true;
  Feedback f = watch(r, 1'500'000);
  r.circuit.co2_switch_short = false;
  const Feedback after = watch(r, 10 * kOneSecond);
  EXPECT_EQ(f.energized + after.energized, 0);
  EXPECT_TRUE(r.main_switch.on());
  EXPECT_FALSE(r.locks->any());
}

TEST(Co2Feedback, FW_S29_E267_unpowered_while_open_warns_once_and_locks_nothing) {
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  start_with_feedback(r, /*co2_time=*/true);
  r.circuit.co2_switch_open = true;  // M1 does not switch: no CO2 flows
  const Feedback f = watch(r, 30 * kOneSecond);
  EXPECT_EQ(f.unpowered, 1);
  EXPECT_EQ(f.energized, 0);
  EXPECT_FALSE(r.locks->any());
  EXPECT_TRUE(r.main_switch.on());
  EXPECT_TRUE(r.chip.drives_high(kGpa0Co2));  // the valve stays meant open
}

TEST(Co2Feedback, FW_S29_FW_S57_the_main_switch_stays_off_across_a_restart_until_re_enable) {
  SimulatedLockStore s;
  {
    Rig r(/*after_power_on=*/true, std::nullopt, &s);
    start_with_feedback(r, /*co2_time=*/false);
    r.circuit.co2_switch_short = true;
    ASSERT_EQ(watch(r, 5 * kOneSecond).energized, 1);
  }
  // The restart: the fault is gone (the cable plugged in again), the locks
  // are not.
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  r.co2_plan.until_us = kAllDay;
  r.run_for(20 * kOneSecond);
  EXPECT_FALSE(r.circuit.gpio15);
  EXPECT_FALSE(r.main_switch.on());
  EXPECT_FALSE(r.chip.drives_high(kGpa0Co2));
  EXPECT_EQ(r.loop.re_enable_page(), Page::kCo2Energized);
  // A press from the web app is not "Re-enable" on the device.
  EXPECT_EQ(r.loop.press_re_enable(Source::kWebApp).lifted, 0);
  r.run_for(kOneSecond);
  EXPECT_FALSE(r.circuit.gpio15);
  // "Re-enable" on the device lifts both, the main switch and CO2 come back.
  const auto press = r.loop.press_re_enable(Source::kDevice);
  EXPECT_EQ(press.lifted, kBothElements);
  EXPECT_TRUE(press.pressed.pattern);
  // The causes before the lift, for the end of the alarm.
  EXPECT_EQ(press.lifted_causes[0], logic::locks::kCo2Energized);
  EXPECT_EQ(press.lifted_causes[1], logic::locks::kCo2Energized);
  const Return back = run_until_co2_open(r, 10 * kOneSecond);
  EXPECT_NE(back.co2, 0u);
  EXPECT_TRUE(r.main_switch.on());
}

TEST(Co2Feedback, FW_S29_energized_found_again_after_re_enable_locks_again) {
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  start_with_feedback(r, /*co2_time=*/false);
  r.circuit.co2_switch_short = true;
  ASSERT_EQ(watch(r, 5 * kOneSecond).energized, 1);
  ASSERT_EQ(r.loop.press_re_enable(Source::kDevice).lifted, kBothElements);
  // The short is still there: the main switch comes on, the check finds it
  // again after approx. 2 s.
  const Feedback f = watch(r, 10 * kOneSecond);
  EXPECT_EQ(f.energized, 1);
  EXPECT_FALSE(r.circuit.gpio15);
  EXPECT_TRUE(r.locks->locked(Element::kMainSwitch));
}

TEST(Co2Feedback, FW_S29_FW_S10_gpb3_removed_while_gpio15_stays_on_and_12v_falls_slowly_gives_nothing) {
  // FW-S10: the heartbeats held, the watchdog removes the enable, GPIO15
  // stays on; +12V_SW falls slowly, GPA6 then reads Low although the valve
  // should be closed. The main switch is not on: the check pauses.
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  start_with_feedback(r, /*co2_time=*/false);
  r.circuit.discharge_us = 4 * kOneSecond;
  int energized = 0;
  r.hold_heartbeats = true;
  const std::uint64_t removed_at = r.clock.now + kThreeSeconds;
  const std::uint64_t until = r.clock.now + 12 * kOneSecond;
  while (r.clock.now < until) {
    if (r.clock.now >= removed_at) r.circuit.enables_with_heartbeat = -1;
    energized += r.next().co2_feedback.energized ? 1 : 0;
  }
  EXPECT_TRUE(r.circuit.gpio15);  // FW-S10: GPIO15 stayed on
  EXPECT_FALSE(r.circuit.voltage);  // +12V_SW has fallen
  EXPECT_EQ(energized, 0);
  EXPECT_FALSE(r.locks->any());
}

TEST(Co2Feedback, FW_S29_FW_S11_gpb3_removed_while_heartbeats_run_gives_nothing) {
  // FW-S11: GPB3 lost while the heartbeats run: GPIO15 off, +12V_SW falls
  // slowly. No "CO2 energized", only the alarm of FW-S11.
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  start_with_feedback(r, /*co2_time=*/false);
  r.circuit.discharge_us = 4 * kOneSecond;
  r.circuit.enables_with_heartbeat = -1;
  const Feedback f = watch(r, 12 * kOneSecond);
  EXPECT_EQ(f.energized + f.unpowered, 0);
  EXPECT_EQ(r.no_enable_raised, 1);
  EXPECT_FALSE(r.locks->any());
}

TEST(Co2Feedback, FW_S29_the_check_does_not_run_during_the_self_test) {
  // Steps 1 to 5 switch GPIO15 and the enable with the valve closed and
  // +12V_SW off at times: GPA6 Low then is no fault. With the valve cable
  // pulled GPA6 reads Low all the time, also in the steps with GPB3 on.
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  r.circuit.discharge_us = 3 * kOneSecond;
  r.circuit.co2_cable_pulled = true;
  int events = 0;
  while (!r.main_switch.self_test_done() && r.clock.now < 60 * kOneSecond) {
    events += r.next().co2_feedback.any() ? 1 : 0;
  }
  ASSERT_TRUE(r.main_switch.self_test_done());
  EXPECT_EQ(events, 0);
}

TEST(Co2Feedback, FW_S29_FW_S17_the_valve_stays_closed_in_the_cycle_that_finds_energized) {
  // Off wins (FW-S17): the CO2 time starts in exactly the cycle in which
  // "energized" counts. The valve must not open in that cycle. A first run
  // finds that cycle, a second one starts the CO2 time there.
  std::uint64_t event_at = 0;
  {
    SimulatedLockStore s;
    Rig r(/*after_power_on=*/true, std::nullopt, &s);
    start_with_feedback(r, /*co2_time=*/false);
    r.circuit.co2_switch_short = true;
    event_at = watch(r, 5 * kOneSecond).energized_at;
    ASSERT_NE(event_at, 0u);
  }
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  start_with_feedback(r, /*co2_time=*/false);
  r.circuit.co2_switch_short = true;
  bool found = false;
  while (!found && r.clock.now < event_at + kOneSecond) {
    if (r.loop.next_cycle_us() >= event_at) r.co2_plan.until_us = kAllDay;
    const Cycle c = r.next();
    if (c.co2_feedback.energized) {
      found = true;
      EXPECT_FALSE(c.co2_open);
      EXPECT_FALSE(c.enable);
    }
  }
  EXPECT_TRUE(found);
  EXPECT_FALSE(r.chip.drives_high(kGpa0Co2));
}

TEST(Co2Feedback, FW_S29_E267_gpb3_lost_after_1_75_s_of_energized_is_a_break) {
  // A mismatch of approx. 1.75 s, then the reading shows GPB3 "not enabled"
  // (FW-S11, GPIO15 goes off): the main switch is not on in that reading,
  // the check pauses there, and the 2 s are never reached.
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  start_with_feedback(r, /*co2_time=*/false);
  r.circuit.discharge_us = 4 * kOneSecond;
  r.circuit.co2_switch_short = true;
  // The first reading with the mismatch is one cycle in: after these 2 s of
  // cycles it has lasted approx. 1.75 s, one more cycle would reach 2 s.
  Feedback f = watch(r, 2'000'000);
  r.circuit.enables_with_heartbeat = -1;
  const Feedback after = watch(r, 10 * kOneSecond);
  EXPECT_EQ(f.energized + after.energized, 0);
  EXPECT_FALSE(r.locks->any());
}

TEST(Co2Feedback, FW_S29_FW_S57_a_lock_the_nvs_does_not_take_holds_until_the_next_start) {
  SimulatedLockStore s;
  Rig r(/*after_power_on=*/true, std::nullopt, &s);
  start_with_feedback(r, /*co2_time=*/false);
  s.write_fails = true;
  r.circuit.co2_switch_short = true;
  bool stored = true;
  int energized = 0;
  const std::uint64_t until = r.clock.now + 5 * kOneSecond;
  while (r.clock.now < until) {
    const Cycle c = r.next();
    if (c.co2_feedback.energized) {
      ++energized;
      stored = c.co2_energized_stored;
    }
  }
  ASSERT_EQ(energized, 1);
  EXPECT_FALSE(stored);
  // Locked in RAM: the main switch and CO2 stay off, also with the fault gone.
  r.circuit.co2_switch_short = false;
  r.co2_plan.until_us = kAllDay;
  r.run_for(20 * kOneSecond);
  EXPECT_FALSE(r.circuit.gpio15);
  EXPECT_FALSE(r.chip.drives_high(kGpa0Co2));
  EXPECT_TRUE(r.locks->causes(Element::kMainSwitch) & logic::locks::kCo2Energized);
  EXPECT_TRUE(r.locks->causes(Element::kCo2Valve) & logic::locks::kCo2Energized);
}
