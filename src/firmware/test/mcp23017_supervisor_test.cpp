// Unit tests of FW-S25 (and the reaction to a deviation of FW-S27) against a
// simulated MCP23017: a single error, a confirmed error, four errors in one
// hour, a dead bus after the restart and one that answers again after it.
// The values are written out from the rows FW-S25 and FW-S27, not taken from
// mcp23017_supervisor.h.
#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "fw_s25_doubles.h"
#include "logic/mcp23017.h"
#include "logic/mcp23017_supervisor.h"
#include "simulated_mcp23017.h"

using logic::mcp23017::Cause;
using logic::mcp23017::cause_of;
using logic::mcp23017::Mcp23017;
using logic::mcp23017::Reading;
using logic::mcp23017::State;
using logic::mcp23017::Step;
using logic::mcp23017::Supervisor;

namespace {

constexpr std::uint64_t kSecond = 1'000'000;
constexpr std::uint64_t kMinute = 60 * kSecond;
// FW-S25: approx. every minute while out of the loop cycle.
constexpr std::uint64_t kRetry = kMinute;

// FW-S05: GPA0-GPA5, GPA7, GPB4, GPB5 and GPB7 are outputs.
const std::vector<int> kOutputPins = {0, 1, 2, 3, 4, 5, 7, 12, 13, 15};
constexpr int kGpa0 = 0;
constexpr int kGpb2 = 10, kGpb3 = 11;

// The bus between driver and chip, which writes every transfer into the log.
class LoggingBus final : public logic::mcp23017::RegisterBus {
 public:
  LoggingBus(SimulatedMcp23017& chip, CallLog& log) : chip_(chip), log_(log) {}
  bool write(std::uint8_t reg, std::uint8_t value) override {
    log_.calls.push_back("write");
    return chip_.write(reg, value);
  }
  bool read(std::uint8_t first_reg, std::uint8_t* values, std::size_t count) override {
    log_.calls.push_back("read");
    const bool ok = chip_.read(first_reg, values, count);
    if (after_read) after_read();
    return ok;
  }
  // Called after every read transfer, e.g. to release a pin.
  std::function<void()> after_read;

 private:
  SimulatedMcp23017& chip_;
  CallLog& log_;
};

// A set-up MCP23017 with its supervisor, at time 0.
struct Rig {
  explicit Rig(bool after_restart = false) : supervisor(driver, recovery, shutdown, note, after_restart) {
    EXPECT_TRUE(driver.set_up());
    log.calls.clear();
  }
  CallLog log;
  SimulatedMcp23017 chip;
  LoggingBus bus{chip, log};
  Mcp23017 driver{bus};
  TestBusRecovery recovery{log};
  TestShutdown shutdown{log};
  TestNote note{log};
  Supervisor supervisor;
  std::uint64_t now = 0;

  // One loop cycle every 250 ms.
  Step cycle() {
    now += 250'000;
    return supervisor.run(now);
  }
  int count(const std::string& call) const {
    return static_cast<int>(std::count(log.calls.begin(), log.calls.end(), call));
  }
  bool all_outputs_off() const {
    for (int pin : kOutputPins) {
      if (chip.drives_high(pin)) return false;
    }
    return true;
  }
};

int reading_transfers() {
  SimulatedMcp23017 chip;
  Mcp23017 driver(chip);
  EXPECT_TRUE(driver.set_up());
  const int before = chip.transfers;
  driver.read_and_compare();
  return chip.transfers - before;
}

void expect_nothing_happened(const Step& step, const Rig& r) {
  EXPECT_EQ(step.confirmed, Cause::kNone);
  EXPECT_FALSE(step.main_switch_off);
  EXPECT_FALSE(step.ato_and_fertilizer_off);
  EXPECT_FALSE(step.set_up_again);
  EXPECT_FALSE(step.reset_requested);
  EXPECT_EQ(r.shutdown.main_switch, 0);
  EXPECT_EQ(r.recovery.count, 0);
  EXPECT_EQ(r.note.written, 0);
  EXPECT_EQ(r.supervisor.state(), State::kRunning);
  EXPECT_FALSE(r.supervisor.alarm_active());
}

}  // namespace

// --- The good case --------------------------------------------------------

TEST(Mcp23017Supervisor, FW_S25_good_reading_is_read_once_and_used) {
  Rig r;
  const Step step = r.cycle();
  EXPECT_TRUE(step.usable);
  EXPECT_TRUE(step.done);
  EXPECT_FALSE(step.repeated);
  EXPECT_TRUE(step.reading.ok());
  EXPECT_EQ(r.count("write"), 0);
  expect_nothing_happened(step, r);
}

// --- A single error -------------------------------------------------------

TEST(Mcp23017Supervisor, FW_S25_single_error_is_repeated_once_and_nothing_else) {
  // At every transfer of the reading.
  const int transfers = reading_transfers();
  for (int failing = 0; failing < transfers; ++failing) {
    SCOPED_TRACE(failing);
    Rig r;
    r.chip.failing_transfers = {r.chip.transfers + failing};
    const Step step = r.cycle();
    EXPECT_TRUE(step.repeated);
    EXPECT_TRUE(step.usable);
    EXPECT_TRUE(step.done);
    EXPECT_TRUE(step.reading.ok());
    expect_nothing_happened(step, r);
  }
}

TEST(Mcp23017Supervisor, FW_S27_single_deviation_is_repeated_once_and_nothing_else) {
  // A pin pulled to the other level for the first reading only.
  Rig r;
  r.chip.force(kGpa0, true);
  const int transfers = reading_transfers();
  int reads = 0;
  r.bus.after_read = [&] {
    if (++reads == transfers) r.chip.release(kGpa0);
  };
  const Step step = r.cycle();
  EXPECT_TRUE(step.repeated);
  EXPECT_TRUE(step.usable);
  EXPECT_TRUE(step.done);
  EXPECT_TRUE(step.reading.ok());
  EXPECT_EQ(reads, 2 * transfers);
  expect_nothing_happened(step, r);
}

// A write of the outputs that fails is handled as a reading that fails
// (#340): once at once, the same levels written again, then read back.

TEST(Mcp23017Supervisor, FW_S25_write_error_is_written_once_more_then_read) {
  Rig r;
  ASSERT_TRUE(r.cycle().usable);
  r.log.calls.clear();
  const std::uint16_t levels = 1u << kGpa0;  // the CO2 valve on
  const Step step = r.supervisor.after_write_error(r.now, levels);
  EXPECT_TRUE(step.repeated);
  EXPECT_TRUE(step.usable);
  EXPECT_TRUE(step.done);
  EXPECT_TRUE(step.reading.ok());
  EXPECT_TRUE(r.chip.drives_high(kGpa0));
  // OLATA and OLATB, then one reading, nothing else.
  std::vector<std::string> expected = {"write", "write"};
  expected.insert(expected.end(), reading_transfers(), "read");
  EXPECT_EQ(r.log.calls, expected);
  expect_nothing_happened(step, r);
}

TEST(Mcp23017Supervisor, FW_S25_write_error_that_comes_again_is_confirmed_as_connection) {
  for (int failing = 0; failing < 2; ++failing) {  // OLATA, OLATB of the second write
    SCOPED_TRACE(failing);
    Rig r;
    ASSERT_TRUE(r.cycle().usable);
    r.log.calls.clear();
    r.chip.failing_transfers = {r.chip.transfers + failing};
    const Step step = r.supervisor.after_write_error(r.now, 0);
    EXPECT_TRUE(step.repeated);
    EXPECT_EQ(step.confirmed, Cause::kConnection);
    EXPECT_FALSE(step.confirmed_reading.bus_ok);
    // Confirmed at once: no reading between the second write and the
    // main switch.
    const std::vector<std::string> expected_start = {"write", "write", "main_switch_off",
                                                     "ato_and_fertilizer_off", "free_bus"};
    ASSERT_GE(r.log.calls.size(), expected_start.size());
    EXPECT_EQ(std::vector<std::string>(r.log.calls.begin(), r.log.calls.begin() + 5),
              expected_start);
    EXPECT_EQ(r.shutdown.main_switch, 1);
    EXPECT_EQ(r.recovery.count, 1);
    EXPECT_TRUE(step.set_up_again_ok);
    EXPECT_TRUE(step.alarm_ended);
    EXPECT_TRUE(step.usable);
    EXPECT_TRUE(step.done);
    EXPECT_TRUE(r.all_outputs_off());
  }
}

TEST(Mcp23017Supervisor, FW_S25_write_error_with_a_failed_reading_after_the_second_write_is_confirmed) {
  // The second write arrives, the reading after it fails: that was the
  // repeat, the error is confirmed without a further reading.
  Rig r;
  ASSERT_TRUE(r.cycle().usable);
  r.log.calls.clear();
  r.chip.failing_transfers = {r.chip.transfers + 2};  // the first transfer of the reading
  const Step step = r.supervisor.after_write_error(r.now, 0);
  EXPECT_EQ(step.confirmed, Cause::kConnection);
  const std::vector<std::string> expected_start = {"write", "write", "read", "main_switch_off"};
  ASSERT_GE(r.log.calls.size(), expected_start.size());
  EXPECT_EQ(std::vector<std::string>(r.log.calls.begin(), r.log.calls.begin() + 4),
            expected_start);
  EXPECT_EQ(r.shutdown.main_switch, 1);
  EXPECT_EQ(r.recovery.count, 1);
  EXPECT_TRUE(step.set_up_again_ok);
  EXPECT_TRUE(step.alarm_ended);
  EXPECT_TRUE(step.usable);
  EXPECT_TRUE(step.done);
}

TEST(Mcp23017Supervisor, FW_S25_wrong_level_after_the_second_write_is_confirmed_as_output) {
  // The second write arrives, but the pin does not follow it: the reading
  // after it finds the deviation and confirms it (FW-S27). The set-up then
  // switches the valve off, which the pin shows: the alarm ends.
  Rig r;
  ASSERT_TRUE(r.cycle().usable);
  r.log.calls.clear();
  r.chip.force(kGpa0, false);
  const Step step = r.supervisor.after_write_error(r.now, 1u << kGpa0);
  EXPECT_EQ(step.confirmed, Cause::kOutput);
  EXPECT_NE(step.confirmed_reading.level_deviates & (1u << kGpa0), 0u);
  EXPECT_EQ(r.count("read"), 2 * reading_transfers());  // after the write, after the set-up
  EXPECT_EQ(r.shutdown.main_switch, 1);
  EXPECT_EQ(r.recovery.count, 1);
  EXPECT_TRUE(step.set_up_again_ok);
  EXPECT_TRUE(step.alarm_ended);
  EXPECT_TRUE(step.usable);
}

// --- A confirmed error ----------------------------------------------------

TEST(Mcp23017Supervisor, FW_S25_confirmed_error_switches_off_then_frees_the_bus_and_sets_up) {
  Rig r;
  ASSERT_TRUE(r.driver.write_outputs(0xFFFF));  // every load on
  r.log.calls.clear();
  // The first transfer of the reading and of its repeat fail.
  const int transfers = reading_transfers();
  r.chip.failing_transfers = {r.chip.transfers, r.chip.transfers + 1};
  (void)transfers;
  const Step step = r.cycle();

  EXPECT_TRUE(step.repeated);
  EXPECT_EQ(step.confirmed, Cause::kConnection);
  EXPECT_TRUE(step.main_switch_off);
  EXPECT_TRUE(step.ato_and_fertilizer_off);
  EXPECT_EQ(r.shutdown.main_switch, 1);
  EXPECT_EQ(r.shutdown.ato_and_fertilizer, 1);
  EXPECT_EQ(r.recovery.count, 1);
  EXPECT_TRUE(step.set_up_again);
  EXPECT_TRUE(step.set_up_again_ok);
  // It reads back correctly: the alarm ends, the cycle goes on.
  EXPECT_TRUE(step.alarm_ended);
  EXPECT_FALSE(r.supervisor.alarm_active());
  EXPECT_TRUE(step.usable);
  EXPECT_TRUE(step.done);
  EXPECT_TRUE(r.all_outputs_off());
  EXPECT_FALSE(step.reset_requested);
  EXPECT_EQ(r.note.written, 0);
  EXPECT_EQ(r.supervisor.state(), State::kRunning);

  // The order: two readings, then main switch off at once, then ATO and
  // fertilizer, then the bus, then the set-up, then the reading back.
  const std::vector<std::string> expected_start = {"read", "read", "main_switch_off",
                                                   "ato_and_fertilizer_off", "free_bus", "write"};
  ASSERT_GE(r.log.calls.size(), expected_start.size());
  EXPECT_EQ(std::vector<std::string>(r.log.calls.begin(), r.log.calls.begin() + 6), expected_start);
  EXPECT_EQ(r.log.calls.back(), "read");

  // The next cycle is normal again: the main switch may come back.
  const Step next = r.cycle();
  EXPECT_TRUE(next.usable);
  EXPECT_FALSE(next.main_switch_off);
  EXPECT_FALSE(next.ato_and_fertilizer_off);
}

TEST(Mcp23017Supervisor, FW_S27_every_deviation_opens_the_main_switch_and_sets_up_again) {
  // A deviating GPIO/OLAT, IODIR, IOCON, GPPU (a pull-up on GPB3) and IPOL
  // (the leak sensor at GPB2 inverted). A set-up makes each right.
  struct Fault {
    const char* name;
    std::function<void(SimulatedMcp23017&)> make;
    Cause cause;
  };
  const std::vector<Fault> faults = {
      {"OLAT", [](SimulatedMcp23017& c) { c.disturb(OLATA, 0x01); }, Cause::kOutput},
      {"IODIR", [](SimulatedMcp23017& c) { c.disturb(IODIRB, 0xCF); }, Cause::kConfiguration},
      {"IOCON", [](SimulatedMcp23017& c) { c.disturb(IOCON, 0x80); }, Cause::kConfiguration},
      {"IOCON SEQOP", [](SimulatedMcp23017& c) { c.disturb(IOCON, 0x20); }, Cause::kConfiguration},
      {"GPPU", [](SimulatedMcp23017& c) { c.disturb(GPPUB, 0x0F); }, Cause::kConfiguration},
      {"IPOL", [](SimulatedMcp23017& c) { c.disturb(IPOLB, 1u << (kGpb2 - 8)); },
       Cause::kConfiguration},
  };
  for (const Fault& f : faults) {
    SCOPED_TRACE(f.name);
    Rig r;
    f.make(r.chip);
    const Step step = r.cycle();
    EXPECT_TRUE(step.repeated);
    EXPECT_EQ(step.confirmed, f.cause);
    EXPECT_FALSE(step.confirmed_reading.ok());
    EXPECT_TRUE(step.main_switch_off);
    EXPECT_EQ(r.shutdown.main_switch, 1);
    EXPECT_EQ(r.recovery.count, 1);
    EXPECT_TRUE(step.set_up_again_ok);
    EXPECT_TRUE(step.alarm_ended);
    EXPECT_TRUE(step.usable);
    EXPECT_TRUE(r.all_outputs_off());
    EXPECT_EQ(r.supervisor.state(), State::kRunning);
  }
}

TEST(Mcp23017Supervisor, FW_S27_alarm_names_the_output_or_the_pin) {
  Rig r;
  r.chip.disturb(GPPUB, 0x0F);  // pull-up on GPB3
  const Step step = r.cycle();
  EXPECT_EQ(step.confirmed, Cause::kConfiguration);
  EXPECT_EQ(step.confirmed_reading.pull_up_deviates, 1u << kGpb3);
  Rig o;
  o.chip.disturb(OLATA, 0x01);  // CO2 valve
  const Step out = o.cycle();
  EXPECT_EQ(out.confirmed, Cause::kOutput);
  EXPECT_EQ(out.confirmed_reading.level_deviates, 1u << kGpa0);
}

TEST(Mcp23017Supervisor, FW_S25_failed_set_up_at_the_start_is_set_up_again) {
  // The set-up of FW-S05 at the start failed, the chip answers now. The
  // reading alone never makes it fine: it is confirmed and set up again.
  CallLog log;
  SimulatedMcp23017 chip;
  LoggingBus bus(chip, log);
  Mcp23017 driver(bus);
  chip.dead = true;
  ASSERT_FALSE(driver.set_up());
  chip.dead = false;
  TestBusRecovery recovery(log);
  TestShutdown shutdown(log);
  TestNote note(log);
  Supervisor supervisor(driver, recovery, shutdown, note, false);
  const Step step = supervisor.run(250'000);
  EXPECT_TRUE(step.repeated);
  EXPECT_EQ(step.confirmed, Cause::kConfiguration);
  EXPECT_FALSE(step.confirmed_reading.set_up);
  EXPECT_TRUE(step.set_up_again_ok);
  EXPECT_TRUE(step.usable);
  EXPECT_TRUE(step.done);
}

// --- Set-up fails: the reset via the watchdog -------------------------------

TEST(Mcp23017Supervisor, FW_S25_dead_bus_writes_the_note_and_stops_the_heartbeats) {
  Rig r;
  r.chip.dead = true;
  const Step step = r.cycle();
  EXPECT_EQ(step.confirmed, Cause::kConnection);
  EXPECT_EQ(r.shutdown.main_switch, 1);
  EXPECT_EQ(r.recovery.count, 1);
  EXPECT_TRUE(step.set_up_again);
  EXPECT_FALSE(step.set_up_again_ok);
  EXPECT_TRUE(step.reset_requested);
  EXPECT_TRUE(step.note_written);
  EXPECT_EQ(r.note.written, 1);
  EXPECT_FALSE(step.done);
  EXPECT_FALSE(step.usable);
  EXPECT_EQ(r.supervisor.state(), State::kAwaitingReset);
  EXPECT_TRUE(r.supervisor.alarm_active());
  // The note comes after the set-up was tried.
  EXPECT_EQ(r.log.calls.back(), "note");

  // From then on: no heartbeat, no transfer, the main switch stays off, also
  // when the bus answers again. Only the watchdog ends it.
  r.chip.dead = false;
  r.log.calls.clear();
  for (int i = 0; i < 200; ++i) {
    const Step later = r.cycle();
    EXPECT_FALSE(later.done);
    EXPECT_TRUE(later.main_switch_off);
    EXPECT_TRUE(later.ato_and_fertilizer_off);
  }
  EXPECT_TRUE(r.log.calls.empty());
  EXPECT_EQ(r.note.written, 1);
}

TEST(Mcp23017Supervisor, FW_S25_freeing_the_bus_that_fails_is_a_failed_set_up) {
  Rig r;
  r.chip.failing_transfers = {r.chip.transfers, r.chip.transfers + 1};
  r.recovery.works = false;
  const Step step = r.cycle();
  EXPECT_FALSE(step.set_up_again_ok);
  EXPECT_TRUE(step.reset_requested);
}

TEST(Mcp23017Supervisor, FW_S25_note_that_cannot_be_written_still_stops_the_heartbeats) {
  Rig r;
  r.chip.dead = true;
  r.note.works = false;
  const Step step = r.cycle();
  EXPECT_FALSE(step.note_written);
  EXPECT_TRUE(step.reset_requested);
  EXPECT_FALSE(step.done);
}

TEST(Mcp23017Supervisor, FW_S27_deviation_that_stays_leads_to_the_reset) {
  // An output held at the other level: the set-up does not help.
  Rig r;
  r.chip.force(kGpa0, true);
  const Step step = r.cycle();
  EXPECT_EQ(step.confirmed, Cause::kOutput);
  EXPECT_TRUE(step.set_up_again);
  EXPECT_FALSE(step.set_up_again_ok);
  EXPECT_TRUE(step.reset_requested);
  EXPECT_EQ(r.note.written, 1);
  EXPECT_EQ(r.supervisor.state(), State::kAwaitingReset);
}

// --- More often than three times in one hour ---------------------------------

namespace {

// Confirms an error at `at`: two readings in a row fail, the set-up works.
Step confirm_at(Rig& r, std::uint64_t at) {
  r.now = at;
  r.chip.failing_transfers = {r.chip.transfers, r.chip.transfers + 1};
  return r.supervisor.run(at);
}

}  // namespace

TEST(Mcp23017Supervisor, FW_S25_three_errors_in_one_hour_are_set_up_again) {
  Rig r;
  for (std::uint64_t at : {1 * kMinute, 20 * kMinute, 40 * kMinute}) {
    const Step step = confirm_at(r, at);
    EXPECT_TRUE(step.set_up_again_ok);
    EXPECT_FALSE(step.reset_requested);
    EXPECT_TRUE(step.done);
  }
  EXPECT_EQ(r.note.written, 0);
}

TEST(Mcp23017Supervisor, FW_S25_fourth_error_in_one_hour_resets_via_the_watchdog) {
  Rig r;
  for (std::uint64_t at : {1 * kMinute, 20 * kMinute, 40 * kMinute}) confirm_at(r, at);
  ASSERT_TRUE(r.driver.write_outputs(0xFFFF));  // every load on
  const int recoveries = r.recovery.count;
  const Step fourth = confirm_at(r, 60 * kMinute);  // 59 min after the first
  // Set up again all the same, every output off, but then the reset.
  EXPECT_TRUE(fourth.set_up_again);
  EXPECT_EQ(r.recovery.count, recoveries + 1);
  EXPECT_TRUE(r.all_outputs_off());
  EXPECT_TRUE(fourth.reset_requested);
  EXPECT_EQ(r.note.written, 1);
  EXPECT_FALSE(fourth.done);
  EXPECT_EQ(r.supervisor.state(), State::kAwaitingReset);
}

TEST(Mcp23017Supervisor, FW_S25_four_errors_over_more_than_one_hour_do_not_reset) {
  Rig r;
  for (std::uint64_t at : {1 * kMinute, 20 * kMinute, 40 * kMinute}) confirm_at(r, at);
  const Step fourth = confirm_at(r, 62 * kMinute);  // 61 min after the first
  EXPECT_FALSE(fourth.reset_requested);
  EXPECT_TRUE(fourth.done);
  // The window slides: the fifth 1 min later has three in the hour before it
  // (20, 40, 62) and resets.
  const Step fifth = confirm_at(r, 63 * kMinute);
  EXPECT_TRUE(fifth.reset_requested);
}

TEST(Mcp23017Supervisor, FW_S25_window_slides_over_more_than_three_errors) {
  // Errors at 0, 10, 20, 61, 72 and 75 min: at 75 min the three before it in
  // the last hour are 20, 61 and 72, so the sixth resets. Each error before it
  // has at most two in the hour before it.
  Rig r;
  for (std::uint64_t at : {1u, 10u, 20u, 61u, 72u}) {
    SCOPED_TRACE(at);
    EXPECT_FALSE(confirm_at(r, at * kMinute + kSecond).reset_requested);
  }
  EXPECT_TRUE(confirm_at(r, 75 * kMinute + kSecond).reset_requested);
}

TEST(Mcp23017Supervisor, FW_S25_single_errors_do_not_count) {
  Rig r;
  for (int i = 0; i < 20; ++i) {
    r.now += kMinute;
    r.chip.failing_transfers = {r.chip.transfers};
    const Step step = r.supervisor.run(r.now);
    EXPECT_TRUE(step.repeated);
    EXPECT_FALSE(step.reset_requested);
  }
  EXPECT_EQ(r.recovery.count, 0);
}

// --- After the restart: out of the loop cycle --------------------------------

TEST(Mcp23017Supervisor, FW_S25_dead_bus_after_the_restart_leaves_the_loop_cycle) {
  Rig r(/*after_restart=*/true);
  r.chip.dead = true;
  const Step step = r.cycle();
  EXPECT_EQ(step.confirmed, Cause::kConnection);
  EXPECT_EQ(r.shutdown.main_switch, 1);
  EXPECT_TRUE(step.set_up_again);
  EXPECT_FALSE(step.set_up_again_ok);
  EXPECT_TRUE(step.left_the_loop);
  // No second reset: no note, and the cycle counts as done without it.
  EXPECT_FALSE(step.reset_requested);
  EXPECT_EQ(r.note.written, 0);
  EXPECT_TRUE(step.done);
  EXPECT_FALSE(step.usable);
  EXPECT_EQ(r.supervisor.state(), State::kOutOfLoop);
  EXPECT_TRUE(r.supervisor.alarm_active());

  // Then: done in every cycle, main switch off, no transfer, until a minute
  // has passed since the last try.
  r.log.calls.clear();
  const std::uint64_t tried_at = r.now;
  while (r.now + 250'000 < tried_at + kRetry) {
    const Step later = r.cycle();
    EXPECT_TRUE(later.done);
    EXPECT_TRUE(later.main_switch_off);
    EXPECT_TRUE(later.ato_and_fertilizer_off);
    EXPECT_FALSE(later.set_up_again);
  }
  EXPECT_TRUE(r.log.calls.empty());
  // After a minute: free the bus and set up again. Still dead: it stays out.
  const Step retry = r.cycle();
  EXPECT_TRUE(retry.set_up_again);
  EXPECT_FALSE(retry.set_up_again_ok);
  EXPECT_EQ(r.recovery.count, 2);
  EXPECT_TRUE(retry.done);
  EXPECT_EQ(r.supervisor.state(), State::kOutOfLoop);
  EXPECT_EQ(r.note.written, 0);
}

TEST(Mcp23017Supervisor, FW_S25_answers_again_after_the_restart_main_switch_back_within_a_minute) {
  for (std::uint64_t revive_after : {1 * kSecond, 30 * kSecond, 59 * kSecond, 61 * kSecond,
                                     10 * kMinute}) {
    SCOPED_TRACE(revive_after);
    Rig r(/*after_restart=*/true);
    r.chip.dead = true;
    r.cycle();
    ASSERT_EQ(r.supervisor.state(), State::kOutOfLoop);
    const std::uint64_t revived_at = r.now + revive_after;
    std::uint64_t back_at = 0;
    for (int i = 0; i < 20'000 && back_at == 0; ++i) {
      if (r.now + 250'000 >= revived_at) r.chip.dead = false;
      const Step step = r.cycle();
      if (step.alarm_ended) {
        EXPECT_TRUE(step.set_up_again_ok);
        EXPECT_TRUE(step.usable);
        EXPECT_TRUE(step.done);
        EXPECT_TRUE(step.main_switch_off);  // in this cycle still off
        EXPECT_TRUE(r.all_outputs_off());
        back_at = r.now;
      }
    }
    ASSERT_NE(back_at, 0u);
    // Within approx. one minute after it answers again.
    EXPECT_LE(back_at - revived_at, kRetry + 250'000);
    EXPECT_EQ(r.supervisor.state(), State::kRunning);
    EXPECT_FALSE(r.supervisor.alarm_active());
    const Step next = r.cycle();
    EXPECT_TRUE(next.usable);
    EXPECT_FALSE(next.main_switch_off);
    EXPECT_FALSE(next.ato_and_fertilizer_off);
  }
}

TEST(Mcp23017Supervisor, FW_S27_deviation_that_stays_after_the_restart_keeps_the_main_switch_off) {
  Rig r(/*after_restart=*/true);
  r.chip.force(kGpa0, true);
  const Step step = r.cycle();
  EXPECT_EQ(step.confirmed, Cause::kOutput);
  EXPECT_TRUE(step.left_the_loop);
  for (int i = 0; i < 1000; ++i) {
    const Step later = r.cycle();
    EXPECT_TRUE(later.main_switch_off);
    EXPECT_TRUE(later.done);
  }
  EXPECT_EQ(r.supervisor.state(), State::kOutOfLoop);
  EXPECT_EQ(r.note.written, 0);
}

TEST(Mcp23017Supervisor, FW_S25_good_start_after_the_restart_then_a_new_fault_resets_again) {
  // The restart helped: the next fault is a new one, with the normal
  // procedure and a new reset.
  Rig r(/*after_restart=*/true);
  EXPECT_TRUE(r.cycle().usable);
  r.chip.dead = true;
  const Step step = r.cycle();
  EXPECT_TRUE(step.reset_requested);
  EXPECT_FALSE(step.left_the_loop);
  EXPECT_EQ(r.supervisor.state(), State::kAwaitingReset);
}

TEST(Mcp23017Supervisor, FW_S25_fault_after_the_restart_fixed_by_a_set_up_then_a_new_one_resets) {
  // After the restart the first reading confirms an error, and setting up
  // again fixes it: the restart is over. A new fault later is a new one, with
  // the normal procedure and a reset via the watchdog, not out of the loop.
  Rig r(/*after_restart=*/true);
  r.chip.failing_transfers = {r.chip.transfers, r.chip.transfers + 1};
  const Step first = r.cycle();
  ASSERT_EQ(first.confirmed, Cause::kConnection);
  ASSERT_TRUE(first.set_up_again_ok);
  // Directly in the next cycle.
  r.chip.dead = true;
  const Step step = r.cycle();
  EXPECT_TRUE(step.reset_requested);
  EXPECT_FALSE(step.left_the_loop);
  EXPECT_EQ(r.note.written, 1);
  EXPECT_EQ(r.supervisor.state(), State::kAwaitingReset);
}

TEST(Mcp23017Supervisor, FW_S25_after_coming_back_every_new_error_counts_toward_three) {
  Rig r(/*after_restart=*/true);
  r.chip.dead = true;
  r.cycle();
  r.chip.dead = false;
  for (int i = 0; i < 1000 && r.supervisor.state() == State::kOutOfLoop; ++i) r.cycle();
  ASSERT_EQ(r.supervisor.state(), State::kRunning);
  const std::uint64_t back = r.now;
  // Three new errors in the hour after it are set up again, the fourth resets.
  for (std::uint64_t at : {back + kMinute, back + 2 * kMinute, back + 3 * kMinute}) {
    EXPECT_FALSE(confirm_at(r, at).reset_requested);
  }
  EXPECT_TRUE(confirm_at(r, back + 4 * kMinute).reset_requested);
}

// --- The cause --------------------------------------------------------------

TEST(Mcp23017Supervisor, FW_S25_cause_names_connection_output_or_configuration) {
  Reading r;
  EXPECT_EQ(cause_of(r), Cause::kConnection);  // bus_ok false
  r.bus_ok = true;
  r.set_up = true;
  EXPECT_EQ(cause_of(r), Cause::kNone);
  r.level_deviates = 1;
  EXPECT_EQ(cause_of(r), Cause::kOutput);
  for (int field = 0; field < 5; ++field) {
    Reading c;
    c.bus_ok = true;
    c.set_up = field != 0;
    c.iocon_deviates = field == 1;
    c.direction_deviates = field == 2 ? 1 : 0;
    c.pull_up_deviates = field == 3 ? 1 : 0;
    c.polarity_deviates = field == 4 ? 1 : 0;
    EXPECT_EQ(cause_of(c), Cause::kConfiguration) << field;
  }
}
