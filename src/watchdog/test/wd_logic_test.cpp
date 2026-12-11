// Unit tests of the watchdog logic with a simulated clock (E225). Each test
// names the requirement in software_design/requirements/watchdog.md whose
// criterion it checks.
#include <gtest/gtest.h>

#include <cstdint>

#include "wd_logic.h"

namespace {

constexpr uint32_t kTickUs = WD_TICK_US;

// The ATtiny around the logic: a pin with its level, the changes counted
// since the last tick, and a clock in microseconds.
class Watchdog {
 public:
  // initial_level: PB2 when the ATtiny starts, without a change before.
  explicit Watchdog(bool initial_level = false) : level_(initial_level) {
    wd_init(&state_);
  }

  // Runs whole ticks for at least the given time.
  void run_us(uint64_t us) {
    for (uint64_t t = 0; t < us; t += kTickUs) tick();
  }
  void run_ms(double ms) { run_us(static_cast<uint64_t>(ms * 1000.0)); }

  // A change at PB2 between two ticks.
  void set(bool level) {
    if (level == level_) return;
    level_ = level;
    if (changes_ < 255) changes_++;
    if (!level) fall_pending_ = true;
  }

  // A High pulse of the given length.
  void pulse_ms(double ms) {
    set(true);
    run_ms(ms);
    set(false);
  }

  // A pulse of 5 ms, then Low until 250 ms are over: the heartbeat of
  // FW-S06.
  void heartbeat() {
    pulse_ms(5);
    run_ms(245);
  }

  // Interference: two changes within one tick (a spike shorter than a tick).
  void spike() {
    set(!level_);
    set(!level_);
  }

  bool enable() const { return state_.outputs.enable; }
  bool reset_esp() const { return state_.outputs.reset_esp; }
  unsigned valid_in_row() const { return state_.valid_in_row; }
  unsigned interventions() const { return state_.interventions; }
  uint64_t now_us() const { return now_us_; }
  // End of the tick that saw the last falling edge.
  uint64_t last_fall_us() const { return last_fall_us_; }
  // Runs until the given time (end of a tick).
  void run_until_us(uint64_t t_us) {
    while (now_us_ < t_us) tick();
  }

  // Runs until PB4 goes High, at most the given time; returns whether it did.
  bool run_until_reset_ms(double max_ms) {
    for (uint64_t t = 0; t < static_cast<uint64_t>(max_ms * 1000.0);
         t += kTickUs) {
      tick();
      if (reset_esp()) return true;
    }
    return false;
  }

  void tick() {
    wd_tick(&state_, level_, changes_);
    changes_ = 0;
    now_us_ += kTickUs;
    if (fall_pending_) {
      fall_pending_ = false;
      last_fall_us_ = now_us_;
    }
  }

 private:
  wd_state_t state_;
  bool level_;
  uint8_t changes_ = 0;
  bool fall_pending_ = false;
  uint64_t now_us_ = 0;
  uint64_t last_fall_us_ = 0;
};

// Three heartbeats: enabled from the third on (WD-04).
void enable_with_heartbeats(Watchdog &wd) {
  for (int i = 0; i < 3; i++) wd.heartbeat();
  ASSERT_TRUE(wd.enable());
}

}  // namespace

// ---------------------------------------------------------------------------
// WD-01: a heartbeat is a pulse of 2-20 ms, at least 100 ms after the start
// of the previous pulse of any kind (E240), and only changes count.

TEST(WdLogic, WD_01_pulse_of_5ms_every_250ms_counts) {
  Watchdog wd;
  for (unsigned i = 1; i <= 3; i++) {
    wd.heartbeat();
    EXPECT_EQ(wd.valid_in_row(), i);
  }
}

TEST(WdLogic, WD_01_pulse_of_1ms_does_not_count) {
  Watchdog wd;
  wd.heartbeat();
  wd.pulse_ms(1);
  wd.run_ms(249);
  EXPECT_EQ(wd.valid_in_row(), 0u);
}

TEST(WdLogic, WD_01_pulse_of_25ms_does_not_count) {
  Watchdog wd;
  wd.heartbeat();
  wd.pulse_ms(25);
  wd.run_ms(225);
  EXPECT_EQ(wd.valid_in_row(), 0u);
}

TEST(WdLogic, WD_01_pulses_50ms_apart_do_not_count) {
  Watchdog wd;
  for (int i = 0; i < 40; i++) {
    wd.pulse_ms(5);
    wd.run_ms(45);
    EXPECT_LE(wd.valid_in_row(), 1u);  // only the very first has no previous
  }
  EXPECT_FALSE(wd.enable());
}

TEST(WdLogic, WD_01_constant_high_is_no_heartbeat) {
  Watchdog wd;
  enable_with_heartbeats(wd);
  wd.set(true);
  wd.run_ms(5000);
  EXPECT_EQ(wd.valid_in_row(), 0u);
  EXPECT_FALSE(wd.enable());
}

TEST(WdLogic, WD_01_constant_low_is_no_heartbeat) {
  Watchdog wd;
  enable_with_heartbeats(wd);
  wd.run_ms(5000);
  EXPECT_FALSE(wd.enable());
}

TEST(WdLogic, WD_01_limits_of_length) {
  // 2 ms and 20 ms count, a tick less or more does not.
  const double tick_ms = kTickUs / 1000.0;
  struct Case {
    double ms;
    bool counts;
  } cases[] = {{2.0, true},
               {20.0, true},
               {2.0 - tick_ms, false},
               {20.0 + tick_ms, false}};
  for (const Case &c : cases) {
    Watchdog wd;
    wd.pulse_ms(c.ms);
    wd.run_ms(200);
    EXPECT_EQ(wd.valid_in_row(), c.counts ? 1u : 0u) << c.ms << " ms";
  }
}

TEST(WdLogic, WD_01_limit_of_spacing_from_start_to_start) {
  const double tick_ms = kTickUs / 1000.0;
  // Starts exactly 100 ms apart: counts.
  {
    Watchdog wd;
    wd.pulse_ms(5);
    wd.run_ms(95);
    wd.pulse_ms(5);
    wd.run_ms(100);
    EXPECT_EQ(wd.valid_in_row(), 2u);
  }
  // One tick less: the second does not count.
  {
    Watchdog wd;
    wd.pulse_ms(5);
    wd.run_ms(95 - tick_ms);
    wd.pulse_ms(5);
    wd.run_ms(100);
    EXPECT_EQ(wd.valid_in_row(), 0u);
  }
}

TEST(WdLogic, WD_01_E240_pulse_50ms_after_a_1ms_pulse_does_not_count) {
  Watchdog wd;
  wd.heartbeat();
  wd.heartbeat();
  wd.pulse_ms(1);  // interference, 250 ms after the last heartbeat
  wd.run_ms(49);
  wd.pulse_ms(5);  // would be a heartbeat on its own
  wd.run_ms(200);
  EXPECT_EQ(wd.valid_in_row(), 0u);
  EXPECT_FALSE(wd.enable());
}

TEST(WdLogic, WD_01_E240_spike_shorter_than_a_tick_is_a_previous_pulse) {
  Watchdog wd;
  wd.heartbeat();
  wd.run_ms(200);
  wd.spike();  // two changes in one tick
  wd.run_ms(50);
  wd.pulse_ms(5);
  wd.run_ms(100);
  EXPECT_EQ(wd.valid_in_row(), 0u);
}

TEST(WdLogic, WD_01_three_changes_in_one_tick_are_no_rising_edge) {
  // An odd number of changes leaves the level High like a clean rising edge,
  // but it is interference: the pulse that ends 5 ms later does not count.
  Watchdog wd;
  wd.heartbeat();
  wd.heartbeat();
  wd.set(true);
  wd.set(false);
  wd.set(true);
  wd.run_ms(5);
  wd.set(false);
  wd.run_ms(245);
  EXPECT_EQ(wd.valid_in_row(), 0u);
  EXPECT_FALSE(wd.enable());
}

TEST(WdLogic, WD_01_E240_high_at_the_start_is_a_previous_pulse) {
  // A pulse that starts 50 ms after the start of the ATtiny with PB2 High
  // comes too close to that High.
  Watchdog wd(true);
  wd.run_ms(3);
  wd.set(false);
  wd.run_ms(47);
  wd.pulse_ms(5);
  wd.run_ms(200);
  EXPECT_EQ(wd.valid_in_row(), 0u);
}

TEST(WdLogic, WD_01_E240_level_change_without_a_count_is_a_previous_pulse) {
  // The level turns High without a counted change (as after the pin change
  // interrupt switched itself off): interference, and the previous pulse.
  wd_state_t state;
  wd_init(&state);
  wd_tick(&state, true, 0);
  for (int i = 0; i < 12; i++) wd_tick(&state, true, 0);  // 3 ms High
  wd_tick(&state, false, 1);
  for (int i = 0; i < 4 * 47 - 1; i++) wd_tick(&state, false, 0);
  wd_tick(&state, true, 1);  // 50 ms after the silent rise
  for (int i = 0; i < 4 * 5 - 1; i++) wd_tick(&state, true, 0);
  wd_tick(&state, false, 1);
  EXPECT_EQ(state.valid_in_row, 0u);
}

TEST(WdLogic, WD_01_spike_in_a_pulse_makes_it_invalid) {
  Watchdog wd;
  wd.heartbeat();
  wd.set(true);
  wd.run_ms(2);
  wd.spike();  // Low and High again within one tick
  wd.run_ms(3);
  wd.set(false);
  wd.run_ms(245);
  EXPECT_EQ(wd.valid_in_row(), 0u);
}

TEST(WdLogic, WD_01_fast_interference_does_not_count) {
  // A pulse train in the us range: many changes in every tick.
  Watchdog wd;
  for (int i = 0; i < 4 * 3000; i++) {  // 3 s
    for (int k = 0; k < 10; k++) wd.set(k % 2 == 0);
    wd.tick();
  }
  EXPECT_EQ(wd.valid_in_row(), 0u);
  EXPECT_FALSE(wd.enable());
}

TEST(WdLogic, WD_01_high_at_the_start_is_no_rising_edge) {
  // The ATtiny starts in the middle of a pulse: its end is no heartbeat.
  Watchdog wd(true);
  wd.run_ms(3);
  wd.set(false);
  wd.run_ms(247);
  EXPECT_EQ(wd.valid_in_row(), 0u);
  // The next heartbeats count.
  wd.heartbeat();
  EXPECT_EQ(wd.valid_in_row(), 1u);
}

// ---------------------------------------------------------------------------
// WD-02: enable off after approx. 3 s without a valid heartbeat, every outage
// counts once.

TEST(WdLogic, WD_02_enable_off_3s_after_the_last_heartbeat) {
  Watchdog wd;
  enable_with_heartbeats(wd);
  wd.run_until_us(wd.last_fall_us() + 3000000 - kTickUs);
  EXPECT_TRUE(wd.enable());
  EXPECT_EQ(wd.interventions(), 0u);
  wd.tick();
  EXPECT_FALSE(wd.enable());
  EXPECT_EQ(wd.interventions(), 1u);
  EXPECT_FALSE(wd.reset_esp());
}

TEST(WdLogic, WD_02_outage_without_restart_counts_once) {
  Watchdog wd;
  enable_with_heartbeats(wd);
  wd.run_ms(10000);  // a pause of 10 s, less than 30 s
  EXPECT_FALSE(wd.enable());
  EXPECT_EQ(wd.interventions(), 1u);
  for (int i = 0; i < 20; i++) wd.heartbeat();
  EXPECT_TRUE(wd.enable());
  EXPECT_EQ(wd.interventions(), 1u);
}

TEST(WdLogic, WD_02_every_outage_counts) {
  Watchdog wd;
  for (unsigned n = 1; n <= 4; n++) {
    enable_with_heartbeats(wd);
    wd.run_ms(5000);
    EXPECT_FALSE(wd.enable());
    EXPECT_EQ(wd.interventions(), n);
  }
}

TEST(WdLogic, WD_02_invalid_pulses_do_not_keep_the_enable) {
  Watchdog wd;
  enable_with_heartbeats(wd);
  for (int i = 0; i < 16; i++) {  // 4 s of pulses of 1 ms
    wd.pulse_ms(1);
    wd.run_ms(249);
  }
  EXPECT_FALSE(wd.enable());
  EXPECT_EQ(wd.interventions(), 1u);
}

TEST(WdLogic, WD_02_steady_heartbeats_keep_the_enable) {
  Watchdog wd;
  enable_with_heartbeats(wd);
  for (int i = 0; i < 4 * 600; i++) {  // 10 min
    wd.heartbeat();
    ASSERT_TRUE(wd.enable());
  }
  EXPECT_EQ(wd.interventions(), 0u);
  EXPECT_FALSE(wd.reset_esp());
}

// ---------------------------------------------------------------------------
// WD-03: reset of the ESP32 after approx. 30 s without a valid heartbeat,
// PB4 High for approx. 100 ms.

TEST(WdLogic, WD_03_reset_after_30s_for_100ms) {
  Watchdog wd;
  enable_with_heartbeats(wd);
  ASSERT_TRUE(wd.run_until_reset_ms(31000));
  EXPECT_EQ(wd.now_us() - wd.last_fall_us(), 30000000u);
  EXPECT_FALSE(wd.enable());
  wd.run_ms(100 - kTickUs / 1000.0);
  EXPECT_TRUE(wd.reset_esp());
  wd.run_ms(kTickUs / 1000.0);
  EXPECT_FALSE(wd.reset_esp());
  EXPECT_FALSE(wd.enable());
  EXPECT_EQ(wd.interventions(), 1u);  // the outage, not the reset itself
}

TEST(WdLogic, WD_03_heartbeats_back_after_10s_no_reset) {
  Watchdog wd;
  enable_with_heartbeats(wd);
  wd.run_ms(10000);
  EXPECT_FALSE(wd.enable());
  for (int i = 0; i < 4 * 60; i++) {  // 60 s of heartbeats
    wd.heartbeat();
    ASSERT_FALSE(wd.reset_esp());
  }
  EXPECT_TRUE(wd.enable());
}

TEST(WdLogic, WD_03_pulses_during_the_reset_do_not_count) {
  Watchdog wd;
  ASSERT_TRUE(wd.run_until_reset_ms(31000));
  // During the 100 ms: two heartbeat pulses, the second still High at the
  // end of the reset.
  wd.pulse_ms(5);
  wd.run_ms(45);
  wd.set(true);
  wd.run_ms(55);
  ASSERT_FALSE(wd.reset_esp());
  wd.set(false);  // end of the pulse that began during the reset
  wd.run_ms(250);
  EXPECT_EQ(wd.valid_in_row(), 0u);
  wd.heartbeat();
  wd.heartbeat();
  EXPECT_FALSE(wd.enable());
  wd.heartbeat();
  EXPECT_TRUE(wd.enable());
}

TEST(WdLogic, WD_03_E240_pulse_during_the_reset_is_a_previous_pulse) {
  // A pulse 60 ms into the reset, a heartbeat 50 ms after its start: the
  // heartbeat comes after the reset but too close to the previous pulse.
  Watchdog wd;
  ASSERT_TRUE(wd.run_until_reset_ms(31000));
  wd.run_ms(60);
  wd.pulse_ms(5);
  wd.run_ms(45);
  ASSERT_FALSE(wd.reset_esp());
  wd.pulse_ms(5);
  wd.run_ms(200);
  EXPECT_EQ(wd.valid_in_row(), 0u);
}

// ---------------------------------------------------------------------------
// WD-04: enable only after 3 valid heartbeats in a row, at the start, after a
// reset and after a pause. An invalid pulse, a gap of more than approx. 1 s
// and a reset start the count again.

TEST(WdLogic, WD_04_after_power_on_enable_with_the_third_heartbeat) {
  Watchdog wd;
  wd.heartbeat();
  wd.heartbeat();
  EXPECT_FALSE(wd.enable());
  wd.pulse_ms(5);
  wd.tick();
  EXPECT_TRUE(wd.enable());  // at the end of the third pulse
}

TEST(WdLogic, WD_04_after_a_reset_enable_with_the_third_heartbeat) {
  Watchdog wd;
  enable_with_heartbeats(wd);
  ASSERT_TRUE(wd.run_until_reset_ms(31000));
  wd.run_ms(100);
  ASSERT_FALSE(wd.reset_esp());
  wd.run_ms(1000);  // the ESP32 boots
  wd.heartbeat();
  wd.heartbeat();
  EXPECT_FALSE(wd.enable());
  wd.heartbeat();
  EXPECT_TRUE(wd.enable());
}

TEST(WdLogic, WD_04_reset_breaks_the_count) {
  // A heartbeat before the reset does not carry over. The count is already
  // 0 from the outage after 3 s (WD-02), so this checks the result, not
  // which of the two sets it to 0.
  Watchdog wd;
  wd.run_ms(29500);
  wd.heartbeat();  // resets the 30 s, so wait again
  ASSERT_TRUE(wd.run_until_reset_ms(31000));
  wd.run_ms(100);
  wd.heartbeat();
  wd.heartbeat();
  EXPECT_FALSE(wd.enable());
}

TEST(WdLogic, WD_04_after_a_pause_of_5s_enable_with_the_third_heartbeat) {
  Watchdog wd;
  enable_with_heartbeats(wd);
  wd.run_ms(5000);
  ASSERT_FALSE(wd.enable());
  wd.heartbeat();
  wd.heartbeat();
  EXPECT_FALSE(wd.enable());
  wd.heartbeat();
  EXPECT_TRUE(wd.enable());
}

TEST(WdLogic, WD_04_invalid_pulse_starts_the_count_again) {
  Watchdog wd;
  wd.heartbeat();
  wd.heartbeat();
  wd.pulse_ms(1);
  wd.run_ms(249);
  wd.heartbeat();
  wd.heartbeat();
  EXPECT_FALSE(wd.enable());
  wd.heartbeat();
  EXPECT_TRUE(wd.enable());
}

TEST(WdLogic, WD_04_spike_starts_the_count_again) {
  // The spike is far enough from the next heartbeat (230 ms), so only the
  // broken row keeps the enable off.
  Watchdog wd;
  wd.heartbeat();
  wd.pulse_ms(5);
  wd.run_ms(15);
  wd.spike();
  wd.run_ms(230);
  wd.heartbeat();
  EXPECT_EQ(wd.valid_in_row(), 1u);
  EXPECT_FALSE(wd.enable());
}

TEST(WdLogic, WD_04_gap_of_1_5s_starts_the_count_again) {
  Watchdog wd;
  wd.heartbeat();
  wd.heartbeat();
  wd.run_ms(1500);
  wd.heartbeat();
  wd.heartbeat();
  EXPECT_FALSE(wd.enable());
  wd.heartbeat();
  EXPECT_TRUE(wd.enable());
}

TEST(WdLogic, WD_04_gap_below_1s_keeps_the_count) {
  Watchdog wd;
  wd.heartbeat();
  wd.heartbeat();
  wd.run_ms(700);  // 950 ms from the end of one pulse to the end of the next
  wd.heartbeat();
  EXPECT_TRUE(wd.enable());
}

TEST(WdLogic, WD_04_limit_of_the_gap) {
  // From the end of one heartbeat to the end of the next: 1 s keeps the
  // count, one tick more starts it again.
  for (uint32_t extra_ticks : {0u, 1u}) {
    Watchdog wd;
    wd.heartbeat();
    wd.pulse_ms(5);
    wd.tick();  // the end of the second heartbeat
    const uint64_t fall_us = wd.last_fall_us();
    // The third pulse is 5 ms long and its end is seen one tick after it.
    wd.run_until_us(fall_us + 1000000 + extra_ticks * kTickUs - 5000 -
                    kTickUs);
    wd.pulse_ms(5);
    wd.tick();
    ASSERT_EQ(wd.last_fall_us() - fall_us,
              1000000u + extra_ticks * kTickUs);
    EXPECT_EQ(wd.enable(), extra_ticks == 0) << extra_ticks;
  }
}

TEST(WdLogic, WD_04_invalid_pulse_while_enabled_keeps_the_enable) {
  // Only an outage of approx. 3 s removes the enable (WD-02).
  Watchdog wd;
  enable_with_heartbeats(wd);
  wd.pulse_ms(1);
  wd.run_ms(249);
  EXPECT_TRUE(wd.enable());
  wd.heartbeat();
  EXPECT_TRUE(wd.enable());
}

// ---------------------------------------------------------------------------
// WD-05: the times run from the last valid heartbeat that is at least the
// third in a row (E241), or from the own start or the reset as long as no such
// row has come yet.

TEST(WdLogic, WD_05_no_heartbeat_after_power_on) {
  // The ESP32 is held in reset after power-on.
  Watchdog wd;
  wd.run_until_us(3000000 - kTickUs);
  EXPECT_EQ(wd.interventions(), 0u);
  wd.tick();
  EXPECT_EQ(wd.interventions(), 1u);
  ASSERT_TRUE(wd.run_until_reset_ms(28000));
  EXPECT_EQ(wd.now_us(), 30000000u);
  EXPECT_FALSE(wd.enable());
}

TEST(WdLogic, WD_05_third_heartbeat_within_3s_is_no_intervention) {
  // FW-S07: the first heartbeat within approx. 1.5 s, here even at 2 s: the
  // third ends at 2.505 s.
  Watchdog wd;
  wd.run_ms(2000);  // the ESP32 boots
  for (int i = 0; i < 4 * 60; i++) wd.heartbeat();
  EXPECT_TRUE(wd.enable());
  EXPECT_EQ(wd.interventions(), 0u);
}

TEST(WdLogic, WD_05_E241_third_heartbeat_after_3s_is_an_intervention) {
  // The first heartbeat at 2.6 s, the third ends at 3.105 s: the first two
  // do not restart the times, the outage is counted at 3 s.
  Watchdog wd;
  wd.run_ms(2600);
  wd.heartbeat();
  wd.heartbeat();
  EXPECT_EQ(wd.interventions(), 1u);
  EXPECT_FALSE(wd.enable());
  // The row begun before the outage starts again with it (WD-04).
  wd.heartbeat();
  EXPECT_FALSE(wd.enable());
  wd.heartbeat();
  wd.heartbeat();
  EXPECT_TRUE(wd.enable());
  EXPECT_EQ(wd.interventions(), 1u);
}

TEST(WdLogic, WD_05_times_run_from_the_reset) {
  Watchdog wd;
  ASSERT_TRUE(wd.run_until_reset_ms(31000));
  EXPECT_EQ(wd.interventions(), 1u);
  wd.run_ms(100);
  ASSERT_FALSE(wd.reset_esp());
  const uint64_t reset_end_us = wd.now_us();
  // The ESP32 does not come back: a new intervention after 3 s ...
  wd.run_until_us(reset_end_us + 3000000 - kTickUs);
  EXPECT_EQ(wd.interventions(), 1u);
  wd.tick();
  EXPECT_EQ(wd.interventions(), 2u);
  // ... and the next reset 30 s after the end of the first.
  ASSERT_TRUE(wd.run_until_reset_ms(28000));
  EXPECT_EQ(wd.now_us() - reset_end_us, 30000000u);
}

TEST(WdLogic, WD_05_heartbeats_within_3s_after_the_reset) {
  Watchdog wd;
  ASSERT_TRUE(wd.run_until_reset_ms(31000));
  wd.run_ms(100);
  wd.run_ms(2000);  // the ESP32 boots
  for (int i = 0; i < 4 * 60; i++) wd.heartbeat();
  EXPECT_TRUE(wd.enable());
  EXPECT_EQ(wd.interventions(), 1u);  // only the outage before the reset
}

TEST(WdLogic, WD_05_E241_row_of_three_restarts_the_times) {
  // A row at 29 s holds the reset off, even without enable before.
  Watchdog wd;
  wd.run_ms(29000);
  for (int i = 0; i < 3; i++) wd.heartbeat();
  const uint64_t row_us = wd.last_fall_us();
  EXPECT_TRUE(wd.enable());
  wd.run_until_us(row_us + 3000000 - kTickUs);
  EXPECT_TRUE(wd.enable());
  wd.tick();
  EXPECT_FALSE(wd.enable());
  ASSERT_TRUE(wd.run_until_reset_ms(28000));
  EXPECT_EQ(wd.now_us() - row_us, 30000000u);
}

TEST(WdLogic, WD_05_E241_single_heartbeat_does_not_hold_off_the_reset) {
  // Before: a single valid heartbeat at 29 s held the reset off.
  Watchdog wd;
  wd.run_ms(29000);
  wd.heartbeat();
  ASSERT_TRUE(wd.run_until_reset_ms(1000));
  EXPECT_EQ(wd.now_us(), 30000000u);
}

// Enable on, then pulses that each are valid on their own (WD-01) but never
// form a row: every 2 s a group of `group` pulses of 5 ms, 250 ms apart. PB3
// must go Low 3 s after the last row, the intervention must be counted once,
// and the reset must come 30 s after the last row.
static void single_pulses_do_not_keep_the_enable(int group) {
  Watchdog wd;
  enable_with_heartbeats(wd);
  const uint64_t row_us = wd.last_fall_us();
  // One tick, checked against WD-02 and WD-03; true once PB4 is High.
  auto step = [&]() {
    wd.tick();
    if (wd.reset_esp()) return true;
    EXPECT_EQ(wd.enable(), wd.now_us() < row_us + 3000000) << wd.now_us();
    EXPECT_EQ(wd.interventions(), wd.now_us() < row_us + 3000000 ? 0u : 1u)
        << wd.now_us();
    return false;
  };
  // The pause comes first: a pulse 250 ms after the row would continue it.
  // Between the groups the gap is more than 1 s, so each group starts a new
  // row (WD-04) that never reaches three.
  bool reset = false;
  for (int i = 0; i < 20 && !reset; i++) {  // up to 40 s
    for (int n = 0; n < 4 * (2000 - 250 * group) && !reset; n++) {
      reset = step();
    }
    for (int k = 0; k < group && !reset; k++) {
      wd.set(true);
      for (int n = 0; n < 20 && !reset; n++) reset = step();  // 5 ms
      wd.set(false);
      for (int n = 0; n < 980 && !reset; n++) reset = step();  // 245 ms
    }
  }
  ASSERT_TRUE(reset);
  EXPECT_EQ(wd.now_us() - row_us, 30000000u);
  EXPECT_FALSE(wd.enable());
  EXPECT_EQ(wd.interventions(), 1u);
}

TEST(WdLogic, WD_05_E241_single_valid_pulses_every_2s_do_not_keep_the_enable) {
  single_pulses_do_not_keep_the_enable(1);
}

TEST(WdLogic, WD_05_E241_pairs_of_valid_pulses_every_2s_do_not_keep_the_enable) {
  single_pulses_do_not_keep_the_enable(2);
}

TEST(WdLogic, WD_05_E241_interference_that_keeps_breaking_the_row) {
  // Heartbeats every 250 ms, but a pulse of 1 ms after every second one:
  // never three valid in a row, so the enable goes off 3 s after the last
  // row although valid heartbeats keep coming (E240, E241: in doubt too
  // often, never too seldom).
  Watchdog wd;
  enable_with_heartbeats(wd);
  const uint64_t row_us = wd.last_fall_us();
  for (int i = 0; i < 6; i++) {  // 4.5 s
    wd.heartbeat();
    wd.heartbeat();
    wd.pulse_ms(1);
    wd.run_ms(249);
  }
  EXPECT_GE(wd.now_us(), row_us + 3000000);
  EXPECT_FALSE(wd.enable());
  EXPECT_EQ(wd.interventions(), 1u);
}

// ---------------------------------------------------------------------------
// WD-10: both outputs Low from the start.

TEST(WdLogic, WD_10_no_enable_and_no_reset_at_start) {
  wd_state_t state;
  state.outputs.enable = true;  // whatever was in memory before
  state.outputs.reset_esp = true;
  wd_init(&state);
  EXPECT_FALSE(state.outputs.enable);
  EXPECT_FALSE(state.outputs.reset_esp);
}

TEST(WdLogic, WD_10_outputs_low_after_power_on_without_heartbeats) {
  Watchdog wd;
  for (int i = 0; i < 4 * 29900; i++) {  // until shortly before the reset
    wd.tick();
    ASSERT_FALSE(wd.enable());
    ASSERT_FALSE(wd.reset_esp());
  }
}
