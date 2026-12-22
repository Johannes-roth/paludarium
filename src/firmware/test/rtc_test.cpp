// Unit tests of the second I²C bus (FW-S26) and the DS3231 with the valid
// time and the reminder to replace the coin cell (FW-S28), on a simulated
// bus.
#include <gtest/gtest.h>

#include <cstdint>
#include <cstring>

#include "logic/rtc.h"

using namespace logic::rtc;

namespace {

// A second bus with one DS3231 on it. hang makes every transfer fail until
// the bus is freed (free_clears_hang) or for good.
class SimulatedBus final : public Transport {
 public:
  std::uint8_t regs[0x13] = {};
  bool present = true;
  bool hang = false;
  bool free_clears_hang = false;
  int frees = 0;
  // Reads from this one on (counted from 1) fail; 0: none.
  int fail_from_read = 0;
  int reads = 0;

  bool read(std::uint8_t address, std::uint8_t reg, std::uint8_t* data,
            std::size_t n) override {
    ++reads;
    if (fail_from_read != 0 && reads >= fail_from_read) return false;
    if (!ok(address) || reg + n > sizeof(regs)) return false;
    std::memcpy(data, regs + reg, n);
    return true;
  }
  bool write(std::uint8_t address, std::uint8_t reg, const std::uint8_t* data,
             std::size_t n) override {
    if (!ok(address) || reg + n > sizeof(regs)) return false;
    std::memcpy(regs + reg, data, n);
    return true;
  }
  void free_and_set_up() override {
    ++frees;
    if (free_clears_hang) hang = false;
  }

  void set_time(const DateTime& t) {
    std::uint8_t r[kTimeBytes];
    ASSERT_TRUE(encode_time(t, r));
    std::memcpy(regs, r, kTimeBytes);
  }

 private:
  bool ok(std::uint8_t address) const { return present && !hang && address == kDs3231Address; }
};

// The NVS, which survives a "restart" (a new TimeState).
class MemoryStore final : public ReminderStore {
 public:
  bool active = false;
  int saves = 0;
  bool load() override { return active; }
  void save(bool a) override {
    active = a;
    ++saves;
  }
};

DateTime some_time() {
  DateTime t;
  t.year = 2026;
  t.month = 12;
  t.day = 12;
  t.hour = 3;
  t.minute = 4;
  t.second = 5;
  return t;
}

// One start: read the DS3231 and decide (FW-S28).
bool start(SimulatedBus& sim, MemoryStore& /*store*/, TimeState& state) {
  Bus2 bus(sim);
  return state.start(read_ds3231(bus));
}

}  // namespace

// --- Second bus (FW-S26)

TEST(Bus2, FW_S26_an_error_frees_the_bus_counts_and_warns) {
  SimulatedBus sim;
  sim.hang = true;
  Bus2 bus(sim);
  std::uint8_t b = 0;
  EXPECT_FALSE(bus.read(kDs3231Address, kRegStatus, &b, 1));
  EXPECT_EQ(sim.frees, 1);
  EXPECT_EQ(bus.errors(), 1u);
  EXPECT_TRUE(bus.take_warning());
  EXPECT_FALSE(bus.take_warning());
  EXPECT_FALSE(bus.write(kDs3231Address, kRegStatus, &b, 1));
  EXPECT_EQ(sim.frees, 2);
  EXPECT_EQ(bus.errors(), 2u);
  EXPECT_TRUE(bus.take_warning());
}

TEST(Bus2, FW_S26_no_error_no_free_no_warning) {
  SimulatedBus sim;
  Bus2 bus(sim);
  std::uint8_t b = 0;
  EXPECT_TRUE(bus.read(kDs3231Address, kRegStatus, &b, 1));
  EXPECT_EQ(sim.frees, 0);
  EXPECT_EQ(bus.errors(), 0u);
  EXPECT_FALSE(bus.take_warning());
}

TEST(Bus2, FW_S26_after_freeing_the_bus_works_again) {
  SimulatedBus sim;
  sim.hang = true;
  sim.free_clears_hang = true;
  Bus2 bus(sim);
  std::uint8_t b = 0;
  EXPECT_FALSE(bus.read(kDs3231Address, kRegStatus, &b, 1));
  EXPECT_TRUE(bus.read(kDs3231Address, kRegStatus, &b, 1));
  EXPECT_EQ(bus.errors(), 1u);
}

// The interface of Bus2 has no way to reach the MCP23017, the main switch or
// the heartbeat: the loads stay as they are (E147). What is checked here is
// that an error does not repeat the transfer by itself either.
TEST(Bus2, FW_S26_an_error_is_not_repeated_and_nothing_else_is_done) {
  SimulatedBus sim;
  sim.hang = true;
  Bus2 bus(sim);
  std::uint8_t b = 0;
  bus.read(kDs3231Address, kRegStatus, &b, 1);
  EXPECT_EQ(sim.frees, 1);
  EXPECT_EQ(bus.errors(), 1u);
}

// --- DS3231 registers

TEST(Ds3231, FW_S28_time_encodes_and_decodes) {
  std::uint8_t regs[kTimeBytes];
  ASSERT_TRUE(encode_time(some_time(), regs));
  EXPECT_EQ(regs[0], 0x05);
  EXPECT_EQ(regs[1], 0x04);
  EXPECT_EQ(regs[2], 0x03);
  EXPECT_EQ(regs[3], 1);  // day of the week: fixed, not used
  EXPECT_EQ(regs[4], 0x12);
  EXPECT_EQ(regs[5], 0x12);
  EXPECT_EQ(regs[6], 0x26);
  DateTime back;
  ASSERT_TRUE(decode_time(regs, back));
  EXPECT_EQ(back.year, 2026);
  EXPECT_EQ(back.month, 12);
  EXPECT_EQ(back.day, 12);
  EXPECT_EQ(back.hour, 3);
  EXPECT_EQ(back.minute, 4);
  EXPECT_EQ(back.second, 5);
}

TEST(Ds3231, FW_S28_impossible_registers_are_never_a_time) {
  std::uint8_t regs[kTimeBytes];
  ASSERT_TRUE(encode_time(some_time(), regs));
  DateTime t;
  auto with = [&](int i, std::uint8_t v) {
    std::uint8_t r[kTimeBytes];
    std::memcpy(r, regs, kTimeBytes);
    r[i] = v;
    return decode_time(r, t);
  };
  EXPECT_FALSE(with(0, 0x5A));  // BCD digit above 9
  EXPECT_FALSE(with(0, 0x60));  // 60 s
  EXPECT_FALSE(with(2, 0x24));  // 24 h
  EXPECT_FALSE(with(2, 0x43));  // 12 h mode
  EXPECT_TRUE(with(3, 0x00));   // day of the week 0 (RTClib: Sunday)
  EXPECT_TRUE(with(3, 0x7F));   // the day of the week is not checked
  EXPECT_FALSE(with(4, 0x32));  // day 32
  EXPECT_FALSE(with(5, 0x13));  // month 13
  std::uint8_t feb[kTimeBytes];
  std::memcpy(feb, regs, kTimeBytes);
  feb[4] = 0x29;
  feb[5] = 0x02;
  feb[6] = 0x26;
  EXPECT_FALSE(decode_time(feb, t));  // 29.02.2026
  feb[6] = 0x28;
  EXPECT_TRUE(decode_time(feb, t));  // 29.02.2028
}

TEST(Ds3231, FW_S28_century_bit_of_the_month_is_ignored) {
  std::uint8_t regs[kTimeBytes];
  ASSERT_TRUE(encode_time(some_time(), regs));
  regs[5] = 0x81;  // January with the century bit
  DateTime t;
  ASSERT_TRUE(decode_time(regs, t));
  EXPECT_EQ(t.month, 1);
  EXPECT_EQ(t.year, 2026);
}

TEST(Ds3231, FW_S28_31_12_decodes) {
  DateTime t = some_time();
  t.day = 31;
  std::uint8_t regs[kTimeBytes];
  ASSERT_TRUE(encode_time(t, regs));
  DateTime back;
  EXPECT_TRUE(decode_time(regs, back));
  EXPECT_EQ(back.day, 31);
}

TEST(Ds3231, FW_S28_setting_the_time_clears_only_the_flag) {
  SimulatedBus sim;
  sim.regs[kRegStatus] = kStatusOsf | 0x08;  // flag and EN32kHz
  Bus2 bus(sim);
  ASSERT_TRUE(set_ds3231(bus, some_time()));
  EXPECT_EQ(sim.regs[kRegStatus], 0x08);
  const Ds3231Reading r = read_ds3231(bus);
  EXPECT_TRUE(r.answered);
  EXPECT_FALSE(r.osf);
  EXPECT_TRUE(r.time_plausible);
  EXPECT_EQ(r.time.hour, 3);
}

TEST(Ds3231, FW_S28_setting_fails_on_a_hanging_bus_and_keeps_the_flag) {
  SimulatedBus sim;
  sim.regs[kRegStatus] = kStatusOsf;
  sim.hang = true;
  Bus2 bus(sim);
  EXPECT_FALSE(set_ds3231(bus, some_time()));
  EXPECT_EQ(sim.regs[kRegStatus], kStatusOsf);
  EXPECT_GE(bus.errors(), 1u);
}

TEST(Ds3231, FW_O13_a_ds3231_30_s_ahead_is_right_after_the_next_connection) {
  SimulatedBus sim;
  DateTime ahead = some_time();
  ahead.second += 30;  // 03:04:35 instead of 03:04:05
  sim.set_time(ahead);
  sim.regs[kRegStatus] = kStatusOsf;
  Bus2 bus(sim);
  MemoryStore store;
  TimeState state(store);
  state.start(read_ds3231(bus));
  ASSERT_FALSE(state.valid());
  // The connection: SNTP gives the time.
  EXPECT_TRUE(take_network_time(bus, state, some_time()));
  EXPECT_TRUE(state.valid());
  const Ds3231Reading r = read_ds3231(bus);
  EXPECT_TRUE(r.answered);
  EXPECT_FALSE(r.osf);
  ASSERT_TRUE(r.time_plausible);
  EXPECT_EQ(r.time.minute, 4);
  EXPECT_EQ(r.time.second, 5);
}

TEST(Ds3231, FW_O13_a_network_time_the_ds3231_cannot_keep_is_not_taken) {
  SimulatedBus sim;
  sim.regs[kRegStatus] = kStatusOsf;
  Bus2 bus(sim);
  MemoryStore store;
  TimeState state(store);
  state.start(read_ds3231(bus));
  DateTime late = some_time();
  late.year = 2100;
  EXPECT_FALSE(take_network_time(bus, state, late));
  EXPECT_FALSE(state.valid());
  EXPECT_EQ(sim.regs[kRegStatus], kStatusOsf);
  EXPECT_FALSE(bus.take_warning());
}

TEST(Ds3231, FW_O13_network_time_is_valid_even_if_the_ds3231_cannot_be_set) {
  SimulatedBus sim;
  sim.regs[kRegStatus] = kStatusOsf;
  Bus2 bus(sim);
  MemoryStore store;
  TimeState state(store);
  state.start(read_ds3231(bus));
  sim.hang = true;
  EXPECT_FALSE(take_network_time(bus, state, some_time()));
  EXPECT_TRUE(state.valid());
  EXPECT_EQ(sim.regs[kRegStatus], kStatusOsf);
  EXPECT_TRUE(bus.take_warning());
}

// --- Valid time and reminder (FW-S28)

TEST(TimeState, FW_S28_answer_and_flag_clear_is_valid) {
  SimulatedBus sim;
  sim.set_time(some_time());
  MemoryStore store;
  TimeState state(store);
  EXPECT_FALSE(start(sim, store, state));
  EXPECT_TRUE(state.valid());
  EXPECT_FALSE(state.reminder_active());
}

TEST(TimeState, FW_S28_ds3231_that_stops_answering_after_a_valid_start_keeps_the_time_valid) {
  SimulatedBus sim;
  sim.set_time(some_time());
  MemoryStore store;
  TimeState state(store);
  start(sim, store, state);
  ASSERT_TRUE(state.valid());
  // It cannot be set with the next time from the network.
  sim.present = false;
  Bus2 bus(sim);
  EXPECT_FALSE(take_network_time(bus, state, some_time()));
  EXPECT_TRUE(state.valid());
  EXPECT_FALSE(state.reminder_active());
}

TEST(RunningTime, FW_S28_the_time_runs_on_by_itself_after_the_start) {
  constexpr std::int64_t kSecond = 1'000'000;
  constexpr std::int64_t kUtc = 1'797'000'000;
  constexpr std::int64_t kUptimeUs = 700'000;  // read 0.7 s after the start
  RunningTime time;
  time.set(kUtc * kSecond, kUptimeUs);
  // The DS3231 is not asked again: 1 s, 1 min, 5 h and 30 days later.
  for (const std::int64_t later : {0, 1, 60, 5 * 3600, 30 * 86'400}) {
    std::int64_t now = 0;
    ASSERT_TRUE(time.now(kUptimeUs + later * kSecond, now));
    EXPECT_EQ(now, kUtc + later);
  }
}

TEST(RunningTime, FW_S28_a_time_from_the_network_sets_it_again) {
  constexpr std::int64_t kSecond = 1'000'000;
  RunningTime time;
  time.set(1000 * kSecond, 0);
  time.set(5000 * kSecond, 60 * kSecond);
  std::int64_t now = 0;
  ASSERT_TRUE(time.now(70 * kSecond, now));
  EXPECT_EQ(now, 5010);
}

TEST(RunningTime, FW_S28_no_time_before_one_was_set) {
  RunningTime time;
  std::int64_t now = 0;
  EXPECT_FALSE(time.now(60'000'000, now));
}

TEST(TimeState, FW_S28_flag_set_no_network_is_not_valid) {
  SimulatedBus sim;
  sim.set_time(some_time());
  sim.regs[kRegStatus] = kStatusOsf;
  MemoryStore store;
  TimeState state(store);
  start(sim, store, state);
  EXPECT_FALSE(state.valid());
}

TEST(TimeState, FW_S28_ds3231_not_answering_is_like_a_set_flag_without_reminder) {
  SimulatedBus sim;
  sim.present = false;
  MemoryStore store;
  TimeState state(store);
  EXPECT_FALSE(start(sim, store, state));
  EXPECT_FALSE(state.valid());
  EXPECT_FALSE(state.reminder_active());
  EXPECT_EQ(store.saves, 0);
}

TEST(TimeState, FW_S28_hanging_second_bus_at_the_start_is_like_not_answering) {
  SimulatedBus sim;
  sim.set_time(some_time());
  sim.hang = true;
  MemoryStore store;
  TimeState state(store);
  Bus2 bus(sim);
  EXPECT_FALSE(state.start(read_ds3231(bus)));
  EXPECT_FALSE(state.valid());
  EXPECT_FALSE(state.reminder_active());
  EXPECT_EQ(bus.errors(), 1u);  // FW-S26
  EXPECT_TRUE(bus.take_warning());
}

TEST(TimeState, FW_S28_status_only_is_not_answering_no_reminder) {
  SimulatedBus sim;
  sim.set_time(some_time());
  sim.regs[kRegStatus] = kStatusOsf;
  sim.fail_from_read = 2;  // the status is read, the time is not
  MemoryStore store;
  TimeState state(store);
  Bus2 bus(sim);
  const Ds3231Reading r = read_ds3231(bus);
  EXPECT_FALSE(r.answered);
  EXPECT_FALSE(state.start(r));
  EXPECT_FALSE(state.valid());
  EXPECT_FALSE(state.reminder_active());
  EXPECT_EQ(store.saves, 0);
  EXPECT_EQ(bus.errors(), 1u);
}

TEST(TimeState, FW_S28_impossible_time_is_not_valid) {
  SimulatedBus sim;
  sim.set_time(some_time());
  sim.regs[5] = 0x13;  // month 13
  MemoryStore store;
  TimeState state(store);
  start(sim, store, state);
  EXPECT_FALSE(state.valid());
}

TEST(TimeState, FW_S28_set_flag_raises_the_reminder_it_survives_a_restart_and_ends_with_the_entry) {
  SimulatedBus sim;
  sim.set_time(some_time());
  sim.regs[kRegStatus] = kStatusOsf;
  MemoryStore store;
  {
    TimeState state(store);
    EXPECT_TRUE(start(sim, store, state));
    EXPECT_TRUE(state.reminder_active());
    EXPECT_TRUE(store.active);
  }
  // Restart, the flag is still set: the reminder is still active, it is not
  // raised a second time.
  {
    TimeState state(store);
    EXPECT_FALSE(start(sim, store, state));
    EXPECT_TRUE(state.reminder_active());
    state.coin_cell_replaced();
    EXPECT_FALSE(state.reminder_active());
    EXPECT_FALSE(store.active);
  }
  // Restart after the entry with the flag cleared (new cell, time set).
  sim.regs[kRegStatus] = 0;
  {
    TimeState state(store);
    EXPECT_FALSE(start(sim, store, state));
    EXPECT_FALSE(state.reminder_active());
    EXPECT_TRUE(state.valid());
  }
}

TEST(TimeState, FW_S28_reminder_kept_also_when_the_ds3231_does_not_answer_after_a_restart) {
  MemoryStore store;
  store.active = true;
  SimulatedBus sim;
  sim.present = false;
  TimeState state(store);
  EXPECT_FALSE(start(sim, store, state));
  EXPECT_TRUE(state.reminder_active());
}

TEST(TimeState, FW_S28_flag_set_time_from_network_restart_without_network_is_valid) {
  SimulatedBus sim;
  sim.set_time(some_time());
  sim.regs[kRegStatus] = kStatusOsf;
  MemoryStore store;
  {
    TimeState state(store);
    Bus2 bus(sim);
    EXPECT_TRUE(state.start(read_ds3231(bus)));
    EXPECT_FALSE(state.valid());
    // The time comes from the network: valid, and the DS3231 is set.
    state.network_time();
    EXPECT_TRUE(state.valid());
    ASSERT_TRUE(set_ds3231(bus, some_time()));
  }
  // Restart without network: the time is valid and no reminder comes.
  {
    TimeState state(store);
    EXPECT_FALSE(start(sim, store, state));
    EXPECT_TRUE(state.valid());
  }
}

TEST(TimeState, FW_S28_entry_when_no_reminder_is_active_changes_nothing_else) {
  SimulatedBus sim;
  sim.set_time(some_time());
  MemoryStore store;
  TimeState state(store);
  start(sim, store, state);
  state.coin_cell_replaced();
  EXPECT_FALSE(state.reminder_active());
  EXPECT_TRUE(state.valid());
}
