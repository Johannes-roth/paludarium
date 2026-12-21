// Tests of the pulse meter for the breadboard
// (src/breadboard/pulse_meter/pulse_meter_logic.h, issue #446). A meter that
// measures wrongly would let a wrong heartbeat pass.

#include "pulse_meter_logic.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

using namespace pulse_meter;

namespace {

std::vector<std::string> lines;
void collect(const char *line) { lines.push_back(line); }

int count(const std::string &part) {
  int n = 0;
  for (const auto &l : lines) n += l.find(part) != std::string::npos;
  return n;
}

constexpr int64_t kMs = 1000;

class PulseMeter : public ::testing::Test {
 protected:
  void SetUp() override {
    lines.clear();
    m.begin(kEn, true);
  }
  void high(Channel ch, int64_t from_ms, int64_t to_ms) {
    m.edge(ch, true, from_ms * kMs);
    m.edge(ch, false, to_ms * kMs);
  }
  void beat(int64_t at_ms, int64_t length_ms = 5) { high(kHeartbeat, at_ms, at_ms + length_ms); }

  Meter m{collect};
};

TEST_F(PulseMeter, healthy_heartbeats_are_counted_without_a_line) {
  for (int i = 0; i < 10; i++) beat(1000 + i * 250);
  EXPECT_EQ(m.valid(), 10u);
  EXPECT_EQ(m.invalid(), 0u);
  EXPECT_EQ(m.length().min, 5 * kMs);
  EXPECT_EQ(m.length().max, 5 * kMs);
  EXPECT_EQ(m.spacing().min, 250 * kMs);
  EXPECT_EQ(m.spacing().max, 250 * kMs);
  EXPECT_TRUE(lines.empty());
}

TEST_F(PulseMeter, WD_01_length_limits) {
  beat(1000, 2);
  beat(1300, 20);
  EXPECT_EQ(m.valid(), 2u);
  beat(1600, 1);
  beat(1900, 21);
  EXPECT_EQ(m.valid(), 2u);
  EXPECT_EQ(m.invalid(), 2u);
  EXPECT_EQ(count("heartbeat invalid"), 2);
}

TEST_F(PulseMeter, WD_01_spacing_counts_from_an_invalid_pulse_too) {
  beat(1000);
  beat(1100);  // 100 ms: valid
  EXPECT_EQ(m.valid(), 2u);
  beat(1300, 1);  // invalid
  beat(1350);     // 50 ms after it: invalid
  beat(1449);     // 99 ms: invalid
  EXPECT_EQ(m.valid(), 2u);
  EXPECT_EQ(m.invalid(), 3u);
}

TEST_F(PulseMeter, FW_S08_gap_is_measured_between_valid_heartbeats_only) {
  beat(1000);
  beat(1600, 1);  // does not end the gap
  beat(2001);
  EXPECT_EQ(m.gaps(), 1u);
  EXPECT_EQ(m.spacing().max, 1001 * kMs);
  EXPECT_EQ(count("heartbeat gap_ms=1001.0"), 1);
  beat(3001);  // exactly 1 s is no gap
  EXPECT_EQ(m.gaps(), 1u);
}

TEST_F(PulseMeter, FW_S08_a_running_gap_is_reported_once) {
  m.tick(5000 * kMs);  // no heartbeat yet: nothing to report
  beat(6000);
  m.tick(7000 * kMs);
  EXPECT_EQ(count("missing"), 0);
  m.tick(7001 * kMs);
  m.tick(8000 * kMs);
  EXPECT_EQ(count("missing"), 1);
  beat(9000);
  m.tick(9100 * kMs);
  m.tick(10001 * kMs);
  EXPECT_EQ(count("missing"), 2);
}

TEST_F(PulseMeter, FW_S07_start_is_measured_from_the_release_of_EN) {
  beat(1000);
  m.edge(kEn, false, 2000 * kMs);
  m.edge(kEn, true, 2500 * kMs);
  beat(2800);
  beat(3050);
  beat(3300);
  m.edge(kEnable, true, 3310 * kMs);
  beat(3550);
  EXPECT_EQ(m.resets(), 1u);
  EXPECT_EQ(m.gaps(), 0u);  // the time across the reset is no gap
  EXPECT_EQ(m.spacing().max, 250 * kMs);
  EXPECT_EQ(count("start first_ms=300.0"), 1);
  EXPECT_EQ(count("start third_ms=800.0"), 1);
  EXPECT_EQ(count("start enable_ms=810.0"), 1);
  EXPECT_EQ(count("start "), 3);
}

TEST_F(PulseMeter, bounce_at_EN_is_one_reset_and_counts_from_the_last_release) {
  m.edge(kEn, false, 1000 * kMs);
  m.edge(kEn, true, 1200 * kMs);
  m.edge(kEn, false, 1201 * kMs);
  m.edge(kEn, true, 1210 * kMs);
  beat(1510);
  EXPECT_EQ(m.resets(), 1u);
  EXPECT_EQ(count("start first_ms=300.0"), 1);
}

TEST_F(PulseMeter, WD_04_third_in_a_row_starts_again_after_an_invalid_pulse) {
  m.edge(kEn, false, 100 * kMs);
  m.edge(kEn, true, 500 * kMs);
  beat(1000);
  beat(1250);
  beat(1500, 1);
  beat(1750);
  beat(2000);
  EXPECT_EQ(count("third_ms"), 0);
  beat(2250);
  EXPECT_EQ(count("start third_ms=1750.0"), 1);
}

TEST_F(PulseMeter, WD_02_enable_that_stays_on_over_a_short_reset_gives_no_enable_time) {
  m.edge(kEnable, true, 500 * kMs);
  beat(1000);
  m.edge(kEn, false, 1100 * kMs);
  m.edge(kEn, true, 1400 * kMs);
  beat(2700);
  beat(2950);
  beat(3200);
  m.edge(kEnable, false, 60000 * kMs);
  m.edge(kEnable, true, 61000 * kMs);
  EXPECT_EQ(count("enable_ms"), 0);
}

TEST_F(PulseMeter, WD_04_enable_lost_during_the_start_is_timed) {
  m.edge(kEnable, true, 500 * kMs);
  beat(1000);
  m.edge(kEn, false, 1100 * kMs);
  m.edge(kEn, true, 3500 * kMs);
  m.edge(kEnable, false, 4000 * kMs);
  beat(4800);
  beat(5050);
  beat(5300);
  m.edge(kEnable, true, 5310 * kMs);
  EXPECT_EQ(count("start enable_ms=1810.0"), 1);
}

TEST_F(PulseMeter, WD_03_every_reset_names_the_last_heartbeat_and_times_the_start_again) {
  for (int64_t t0 : {0, 50000}) {
    lines.clear();
    beat(t0 + 1000);
    m.edge(kEn, false, (t0 + 31000) * kMs);
    m.tick((t0 + 31050) * kMs);
    m.edge(kEn, true, (t0 + 31100) * kMs);
    beat(t0 + 31400);
    beat(t0 + 31650);
    beat(t0 + 31900);
    m.edge(kEnable, true, (t0 + 31910) * kMs);
    m.edge(kEnable, false, (t0 + 35000) * kMs);
    EXPECT_EQ(count("en low=1 since_heartbeat_ms=30000.0"), 1);
    EXPECT_EQ(count("start enable_ms=810.0"), 1);
  }
  EXPECT_EQ(m.resets(), 2u);
}

TEST_F(PulseMeter, EN_low_for_1_ms_is_a_reset) {
  m.edge(kEn, false, 1000 * kMs);
  m.edge(kEn, true, 1001 * kMs);
  EXPECT_EQ(m.resets(), 1u);
}

TEST_F(PulseMeter, FW_S07_the_first_start_after_power_on_is_measured_and_is_no_reset) {
  m.begin(kEn, false);
  m.edge(kEn, true, 5000 * kMs);
  beat(5300);
  EXPECT_EQ(m.resets(), 0u);
  EXPECT_EQ(count("start first_ms=300.0"), 1);
}

TEST_F(PulseMeter, WD_04_a_gap_of_1500_ms_starts_the_row_again) {
  m.edge(kEn, false, 100 * kMs);
  m.edge(kEn, true, 500 * kMs);
  beat(1000);
  beat(1250);
  beat(2750);
  beat(3000);
  EXPECT_EQ(count("third_ms"), 0);
  beat(3250);
  EXPECT_EQ(count("start third_ms=2750.0"), 1);
}

TEST_F(PulseMeter, FW_S07_a_first_heartbeat_that_never_comes_is_reported) {
  beat(1000);
  m.edge(kEn, false, 1100 * kMs);
  m.tick(3000 * kMs);  // held in reset: nothing to report
  EXPECT_EQ(count("missing"), 0);
  m.edge(kEn, true, 3000 * kMs);
  m.tick(4500 * kMs);
  EXPECT_EQ(count("missing"), 0);
  m.tick(4501 * kMs);
  m.tick(9000 * kMs);
  EXPECT_EQ(count("heartbeat missing since_release_ms=1501.0"), 1);
  EXPECT_EQ(count("missing"), 1);
  EXPECT_EQ(m.resets(), 1u);
}

TEST_F(PulseMeter, WD_03_a_heartbeat_cut_off_by_a_reset_does_not_count) {
  beat(1000);
  m.edge(kHeartbeat, true, 1250 * kMs);
  m.edge(kEn, false, 1253 * kMs);
  m.edge(kHeartbeat, false, 1253 * kMs + 5);
  m.tick(1300 * kMs);
  m.edge(kEn, true, 1400 * kMs);
  beat(2600);
  m.tick(2700 * kMs);
  beat(2850);
  beat(3100);
  EXPECT_EQ(m.valid(), 4u);
  EXPECT_EQ(m.invalid(), 0u);
  EXPECT_EQ(m.gaps(), 0u);
  EXPECT_EQ(count("missing"), 0);
  EXPECT_EQ(count("start third_ms=1700.0"), 1);
}

TEST_F(PulseMeter, a_spike_at_EN_is_no_reset_and_hides_no_gap) {
  beat(1000);
  m.edge(kEn, false, 2000 * kMs);
  m.edge(kEn, true, 2000 * kMs + 10);
  beat(3500);
  EXPECT_EQ(m.resets(), 0u);
  EXPECT_EQ(m.glitches(kEn), 1u);
  EXPECT_EQ(m.gaps(), 1u);
}

TEST_F(PulseMeter, EN_connected_to_GND_does_not_stop_the_measurement) {
  m.begin(kEn, false);
  beat(1000);
  beat(1250);
  EXPECT_EQ(m.valid(), 2u);
}

TEST_F(PulseMeter, FW_S08_a_heartbeat_that_runs_right_now_is_not_missing) {
  beat(1000);
  m.edge(kHeartbeat, true, 1998 * kMs);
  m.tick(2002 * kMs);
  EXPECT_EQ(count("missing"), 0);
  m.edge(kHeartbeat, false, 2003 * kMs);
  EXPECT_EQ(m.gaps(), 0u);
  // Stuck at High is no heartbeat.
  m.edge(kHeartbeat, true, 2250 * kMs);
  m.tick(3500 * kMs);
  EXPECT_EQ(count("missing"), 1);
}

TEST_F(PulseMeter, WD_02_enable_lost_names_the_time_since_the_last_heartbeat) {
  m.edge(kEnable, true, 500 * kMs);
  beat(1000);
  m.edge(kEnable, false, 4010 * kMs);
  EXPECT_EQ(m.enableLosses(), 1u);
  EXPECT_EQ(count("enable on=0 row=1 since_heartbeat_ms=3010.0"), 1);
}

TEST_F(PulseMeter, WD_03_WD_08_and_main_switch_lengths) {
  high(kReset, 1000, 1100);
  EXPECT_EQ(count("reset_pulse length_ms=100.0"), 1);
  high(kClear, 2000, 4499);
  high(kClear, 5000, 7500);
  high(kClear, 10000, 15000);
  high(kClear, 20000, 25001);
  EXPECT_EQ(count("in_window=1"), 2);
  EXPECT_EQ(count("in_window=0"), 2);
  high(kMainSwitch, 30000, 30500);
  EXPECT_EQ(count("main_switch on=0 was_on_ms=500.0"), 1);
}

TEST_F(PulseMeter, a_pulse_running_at_the_start_is_not_measured) {
  m.begin(kHeartbeat, true);
  m.edge(kHeartbeat, false, 3 * kMs);
  EXPECT_EQ(m.valid() + m.invalid(), 0u);
}

TEST_F(PulseMeter, an_edge_without_a_change_is_interference) {
  beat(1000);
  m.edge(kHeartbeat, false, 1100 * kMs);
  beat(1250);
  EXPECT_EQ(m.glitches(kHeartbeat), 1u);
  EXPECT_EQ(m.valid(), 2u);
}

TEST_F(PulseMeter, clear_keeps_a_running_gap) {
  beat(1000);
  m.clear(1500 * kMs);
  EXPECT_EQ(m.valid(), 0u);
  beat(3000);
  EXPECT_EQ(m.gaps(), 1u);
  m.summary(61500 * kMs, 0);
  EXPECT_EQ(count("measured_s=60 valid=1 invalid=0"), 1);
}

}  // namespace
