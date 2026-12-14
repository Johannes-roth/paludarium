// Unit tests of the failed starts and the locks "until Re-enable" (FW-S19,
// FW-S57, E268) against a simulated NVS. A new Locks on the same store is a
// restart; the power pulled within the approx. 2 s after a switch-on is a
// start that ends while the note is there. The values are written out from
// the rows, not taken from locks.h. The locks in the control loop (GPIO15,
// the CO2 valve, the page and "Re-enable") are in main_switch_test.cpp.
#include <gtest/gtest.h>

#include <cstdint>
#include <optional>

#include "logic/locks.h"
#include "simulated_lock_store.h"

using logic::locks::bit;
using logic::locks::Cycle;
using logic::locks::Element;
using logic::locks::Locks;
using logic::locks::Start;
using logic::locks::Stored;

namespace {

// FW-S19: the note is deleted approx. 2 s after the switch-on.
constexpr std::uint64_t kTwoSeconds = 2'000'000;
// FW-S06: one cycle every approx. 250 ms.
constexpr std::uint64_t kCycle = 250'000;
constexpr Element kMain = Element::kMainSwitch;
constexpr Element kCo2 = Element::kCo2Valve;

// One start of the device as FW-S19 sees it: in every cycle the main switch
// wants to be on, the CO2 valve too once the main switch is.
struct Device {
  explicit Device(SimulatedLockStore& s) : locks(s) { started = locks.start(); }
  Locks locks;
  Start started;
  std::uint64_t now = 0;
  bool main_on = false;
  bool co2_on = false;

  Cycle step(bool main = true, bool co2 = true) {
    Cycle ev;
    locks.begin_cycle(now, ev);
    main_on = main && locks.switch_on(kMain, now, ev);
    co2_on = co2 && main_on && locks.switch_on(kCo2, now, ev);
    now += kCycle;
    return ev;
  }
  void run(std::uint64_t us) {
    const std::uint64_t until = now + us;
    while (now < until) step();
  }
};

// A start that ends with the power pulled while the note of `e` is there.
// Returns what that start found at its beginning.
Start start_and_pull_at(SimulatedLockStore& s, Element e) {
  Device d(s);
  for (int k = 0; k < 80 && d.locks.note() != e; ++k) d.step();
  EXPECT_EQ(s.held_note(), e);
  return d.started;
}

// A start that runs until both notes are gone (both switch-ons successful).
Start start_and_run(SimulatedLockStore& s) {
  Device d(s);
  d.run(10 * 1'000'000);
  EXPECT_FALSE(s.held_note().has_value());
  return d.started;
}

}  // namespace

// --- FW-S19: the note and the failed starts ---------------------------------

TEST(Locks, FW_S19_three_starts_with_the_note_co2_valve_lock_only_the_co2_valve) {
  SimulatedLockStore s;
  EXPECT_FALSE(start_and_pull_at(s, kCo2).failed_start.has_value());
  Start st = start_and_pull_at(s, kCo2);
  EXPECT_EQ(st.failed_start, kCo2);
  EXPECT_EQ(st.failed_count, 1);
  st = start_and_pull_at(s, kCo2);
  EXPECT_EQ(st.failed_count, 2);
  EXPECT_EQ(st.newly_locked, 0);
  Device d(s);  // the start after the third
  EXPECT_EQ(d.started.failed_start, kCo2);
  EXPECT_EQ(d.started.failed_count, 3);
  EXPECT_EQ(d.started.newly_locked, bit(kCo2));
  EXPECT_TRUE(d.locks.locked(kCo2));
  EXPECT_FALSE(d.locks.locked(kMain));
  // The main switch still switches on, the CO2 valve never.
  d.run(10 * 1'000'000);
  EXPECT_TRUE(d.main_on);
  EXPECT_FALSE(d.co2_on);
}

TEST(Locks, FW_S19_three_starts_with_the_note_main_switch_lock_only_the_main_switch) {
  SimulatedLockStore s;
  start_and_pull_at(s, kMain);
  start_and_pull_at(s, kMain);
  start_and_pull_at(s, kMain);
  Device d(s);
  EXPECT_EQ(d.started.failed_start, kMain);
  EXPECT_EQ(d.started.failed_count, 3);
  EXPECT_EQ(d.started.newly_locked, bit(kMain));
  EXPECT_TRUE(d.locks.locked(kMain));
  EXPECT_FALSE(d.locks.locked(kCo2));
  d.run(10 * 1'000'000);
  EXPECT_FALSE(d.main_on);
  EXPECT_FALSE(d.co2_on);
  EXPECT_FALSE(s.held_note().has_value());  // no note for a locked element
}

TEST(Locks, FW_S19_a_successful_switch_on_in_between_resets_the_count) {
  SimulatedLockStore s;
  start_and_pull_at(s, kCo2);
  start_and_pull_at(s, kCo2);
  EXPECT_EQ(start_and_run(s).failed_count, 2);  // found the second, then ran
  // The count starts again: two more failed starts do not lock, a third does.
  start_and_pull_at(s, kCo2);
  start_and_pull_at(s, kCo2);
  Device d2(s);
  EXPECT_EQ(d2.started.failed_count, 2);
  EXPECT_FALSE(d2.locks.locked(kCo2));
  for (int k = 0; k < 80 && d2.locks.note() != kCo2; ++k) d2.step();
  Device d3(s);
  EXPECT_EQ(d3.started.failed_count, 3);
  EXPECT_TRUE(d3.locks.locked(kCo2));
}

TEST(Locks, FW_S19_failed_starts_of_another_element_do_not_count_for_this_one) {
  // CO2, CO2, main switch, CO2: the failed start of the main switch is not
  // one of the CO2 valve, and the CO2 valve had no successful switch-on.
  SimulatedLockStore s;
  start_and_pull_at(s, kCo2);
  start_and_pull_at(s, kCo2);
  start_and_pull_at(s, kMain);
  Device d(s);
  EXPECT_EQ(d.started.failed_start, kMain);
  EXPECT_EQ(d.started.failed_count, 1);
  EXPECT_FALSE(d.locks.any());
}

TEST(Locks, FW_S19_E268_brownout_with_the_note_is_a_failed_start_without_it_none) {
  // E268 (1): only the note counts. The reset reason (here: brownout) is no
  // input of the logic at all.
  SimulatedLockStore s;
  start_and_pull_at(s, kCo2);  // brownout within the approx. 2 s
  EXPECT_EQ(start_and_run(s).failed_start, kCo2);
  // A brownout later, without the note, is none.
  Device d(s);
  EXPECT_FALSE(d.started.failed_start.has_value());
  EXPECT_FALSE(d.locks.any());
}

TEST(Locks, FW_S19_the_note_is_written_before_the_switch_on_and_deleted_after_approx_2_s) {
  SimulatedLockStore s;
  Device d(s);
  Cycle ev = d.step(/*main=*/true, /*co2=*/false);
  ASSERT_TRUE(d.main_on);
  EXPECT_EQ(ev.note_written, kMain);
  EXPECT_TRUE(ev.note_written_ok);
  ASSERT_FALSE(s.writes.empty());
  EXPECT_EQ(s.writes.back().note, kMain);  // in the NVS when switch_on() returned
  const std::uint64_t on_at = d.now - kCycle;
  std::uint64_t deleted_at = 0;
  for (int k = 0; k < 20 && deleted_at == 0; ++k) {
    const std::uint64_t t = d.now;
    if (d.step(true, false).note_deleted == kMain) deleted_at = t;
  }
  EXPECT_EQ(deleted_at - on_at, kTwoSeconds);
  EXPECT_FALSE(s.held_note().has_value());
}

TEST(Locks, FW_S19_first_switch_ons_run_one_after_the_other) {
  SimulatedLockStore s;
  Device d(s);
  d.step();  // the note of the main switch
  for (int k = 0; k < 7; ++k) {
    d.step();
    EXPECT_TRUE(d.main_on);
    EXPECT_FALSE(d.co2_on) << k;  // not while the note of the main switch is there
  }
  const Cycle ev = d.step();
  EXPECT_EQ(ev.note_deleted, kMain);
  EXPECT_EQ(ev.note_written, kCo2);
  EXPECT_TRUE(d.co2_on);
  // Once both went through, neither writes a note again in this start.
  d.run(5 * 1'000'000);
  const auto writes = s.writes.size();
  d.step(false, false);
  d.step();
  EXPECT_EQ(s.writes.size(), writes);
}

TEST(Locks, FW_S19_a_new_switch_on_while_the_note_is_there_starts_the_2_s_again) {
  // Step 4 of the self-test switches the main switch on, step 5 off, then
  // the operation on again: the note covers the last switch-on too.
  SimulatedLockStore s;
  Device d(s);
  d.step(true, false);                     // on at 0
  d.step(false, false);                    // off
  d.step(false, false);
  d.step(true, false);                     // on again at 0.75 s
  const std::uint64_t again = d.now - kCycle;
  std::uint64_t deleted_at = 0;
  for (int k = 0; k < 20 && deleted_at == 0; ++k) {
    const std::uint64_t t = d.now;
    if (d.step(true, false).note_deleted) deleted_at = t;
  }
  EXPECT_EQ(deleted_at - again, kTwoSeconds);
}

TEST(Locks, FW_S19_E268_a_note_the_nvs_does_not_take_switches_on_all_the_same_with_the_log_entry) {
  SimulatedLockStore s;
  s.write_fails = true;
  Device d(s);
  const Cycle ev = d.step(true, false);
  EXPECT_TRUE(d.main_on);
  EXPECT_EQ(ev.note_written, kMain);
  EXPECT_FALSE(ev.note_written_ok);
}

// --- FW-S57: the locks ------------------------------------------------------

TEST(Locks, FW_S57_a_lock_survives_every_restart_and_goes_only_with_re_enable) {
  SimulatedLockStore s;
  {
    Locks l(s);
    l.start();
    ASSERT_TRUE(l.lock(kCo2, logic::locks::kFailedStarts));
  }
  for (int restart = 0; restart < 5; ++restart) {
    Device d(s);
    EXPECT_TRUE(d.locks.locked(kCo2)) << restart;
    d.run(5 * 1'000'000);  // successful switch-ons do not lift it
    EXPECT_FALSE(d.co2_on);
  }
  {
    Locks l(s);
    l.start();
    bool stored = false;
    EXPECT_EQ(l.lift_all(stored), bit(kCo2));
    EXPECT_TRUE(stored);
    EXPECT_FALSE(l.locked(kCo2));
  }
  Device d(s);
  EXPECT_FALSE(d.locks.any());
  d.run(5 * 1'000'000);
  EXPECT_TRUE(d.co2_on);
}

TEST(Locks, FW_S57_E9_an_unknown_cause_does_not_make_the_stored_locks_unreadable) {
  SimulatedLockStore s;
  {
    Locks l(s);
    l.start();
    ASSERT_TRUE(l.lock(kCo2, logic::locks::kFailedStarts));
    // A cause a later change forgot to add to kKnownCauses.
    l.lock(kMain, 1u << 7);
  }
  Locks l(s);
  const Start st = l.start();
  EXPECT_FALSE(st.unreadable);
  EXPECT_TRUE(l.locked(kCo2));  // the lock stored before is still there
}

TEST(Locks, FW_S57_one_re_enable_lifts_every_lock_at_once) {
  SimulatedLockStore s;
  Locks l(s);
  l.start();
  l.lock(kMain, logic::locks::kFailedStarts);
  l.lock(kCo2, logic::locks::kFailedStarts);
  bool stored = false;
  EXPECT_EQ(l.lift_all(stored), bit(kMain) | bit(kCo2));
  EXPECT_FALSE(l.any());
  Locks after(s);
  after.start();
  EXPECT_FALSE(after.any());
}

TEST(Locks, FW_S57_E268_an_unreadable_store_counts_as_no_lock_with_the_log_entry) {
  SimulatedLockStore s;
  {
    Locks l(s);
    l.start();
    l.lock(kMain, logic::locks::kFailedStarts);
  }
  s.read_fails = true;
  Device d(s);
  EXPECT_TRUE(d.started.unreadable);
  EXPECT_FALSE(d.locks.any());
  EXPECT_FALSE(d.started.failed_start.has_value());
  d.run(5 * 1'000'000);
  EXPECT_TRUE(d.co2_on);
}

TEST(Locks, FW_S57_E9_a_block_this_firmware_did_not_write_counts_as_unreadable) {
  SimulatedLockStore s;
  s.block = logic::locks::Encoded{};  // version 0
  Device d(s);
  EXPECT_TRUE(d.started.unreadable);
  EXPECT_FALSE(d.locks.any());
}

TEST(Locks, FW_S57_nothing_stored_yet_is_no_lock_and_no_log_entry) {
  SimulatedLockStore s;
  Device d(s);
  EXPECT_FALSE(d.started.unreadable);
  EXPECT_FALSE(d.locks.any());
}

TEST(Locks, FW_S57_E141_a_lock_of_failed_starts_may_be_lifted_only_on_the_device) {
  SimulatedLockStore s;
  start_and_pull_at(s, kMain);
  start_and_pull_at(s, kMain);
  start_and_pull_at(s, kMain);
  Device d(s);
  ASSERT_TRUE(d.locks.locked(kMain));
  EXPECT_TRUE(d.locks.only_on_device(kMain));
  EXPECT_EQ(d.locks.causes(kMain), logic::locks::kFailedStarts);
}

TEST(Locks, FW_S19_FW_S57_re_enable_keeps_the_count_the_next_failed_start_locks_again) {
  // Only a successful switch-on resets the count (FW-S19), "Re-enable" only
  // lifts the lock (FW-S57).
  SimulatedLockStore s;
  start_and_pull_at(s, kCo2);
  start_and_pull_at(s, kCo2);
  start_and_pull_at(s, kCo2);
  {
    Device d(s);
    ASSERT_TRUE(d.locks.locked(kCo2));
    bool stored = false;
    d.locks.lift_all(stored);
    for (int k = 0; k < 80 && d.locks.note() != kCo2; ++k) d.step();  // fails again
  }
  Device d(s);
  EXPECT_EQ(d.started.failed_count, 4);
  EXPECT_EQ(d.started.newly_locked, bit(kCo2));
  EXPECT_TRUE(d.locks.locked(kCo2));
}

TEST(Locks, FW_S57_a_lift_the_nvs_does_not_take_lifts_until_the_next_start) {
  SimulatedLockStore s;
  Locks l(s);
  l.start();
  l.lock(kCo2, logic::locks::kFailedStarts);
  s.write_fails = true;
  bool stored = true;
  EXPECT_EQ(l.lift_all(stored), bit(kCo2));
  EXPECT_FALSE(stored);
  EXPECT_FALSE(l.locked(kCo2));
  s.write_fails = false;
  Locks after(s);
  after.start();
  EXPECT_TRUE(after.locked(kCo2));
}

TEST(Locks, FW_S57_the_block_in_the_nvs_reads_back_as_written) {
  Stored st;
  st.note = kCo2;
  st.failed = {2, 255};
  st.locks = {logic::locks::kFailedStarts, 0};
  const auto block = logic::locks::encode(st);
  const auto back = logic::locks::decode(block.data(), block.size());
  ASSERT_TRUE(back.has_value());
  EXPECT_EQ(back->note, kCo2);
  EXPECT_EQ(back->failed, st.failed);
  EXPECT_EQ(back->locks, st.locks);
  // Another size, an unknown element or cause: not read (E9).
  EXPECT_FALSE(logic::locks::decode(block.data(), block.size() - 1).has_value());
  auto bad = block;
  bad[1] = 9;
  EXPECT_FALSE(logic::locks::decode(bad.data(), bad.size()).has_value());
  bad = block;
  bad[4] = 0x80;
  EXPECT_FALSE(logic::locks::decode(bad.data(), bad.size()).has_value());
}
