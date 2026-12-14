// The main switch at the start: the self-test of the five steps of MA3
// (FW-S13, E249), the switch-on order and when the main switch counts as on
// (FW-S14), and "off wins" (FW-S17).
//
// The control loop calls update() once in every cycle, after the reading of
// the MCP23017 and before the heartbeat, and sets GPIO15 to what it returns.
// The steps follow the failure analysis (MA3):
//
//   step | GPIO15 | watchdog enable | +12V_SW (GPB6) must be
//   1    | off    | off             | off
//   2    | on     | off             | off
//   3    | off    | on              | off, within approx. 10 s
//   4    | on     | on              | on
//   5    | off    | on              | off, within approx. 10 s
//
// Then GPIO15 stays on (operation). Steps 1 and 2 need a watchdog that does
// not enable yet: it enables only with the third heartbeat (WD-04), so step 1
// is decided before the second heartbeat goes out, step 2 holds GPIO15 on
// while the second goes out, reads GPB6 in the next cycle and switches it
// off there before its heartbeat, the third (E263).
//
// After the reset of the full self-test (FW-S15, E249, E250) the start mode
// "full test" runs step 1 always, also when GPB3 shows "enabled" before the
// first heartbeat: then step 2 is left out and the warning "Watchdog enables
// without heartbeats" comes with every reset reason, in place of the log
// entry. "Enabled" only after the first heartbeat leaves out nothing (E263).
// The result of the note gives the warning ("enabled") or the log entry
// ("not read", no result) in the first call. The pause before the reset is logic/full_self_test.h.
//
// After the self-test (and when the watchdog does not enable within approx.
// 3 s at the start) GPB3 "not enabled" takes one way back (E266): an
// intervention without a restart (FW-S10, after a gap in the own heartbeats)
// gives the notice, keeps GPIO15 on and waits for the new enable; "Watchdog
// does not enable" (FW-S11, GPB3 "not enabled" although the heartbeats ran
// without a gap for approx. 3 s) gives the alarm, switches GPIO15 off and
// waits for approx. 60 s of stable enable, every time, without a count. In
// both cases the main switch no longer counts as on (FW-S14), so every load
// goes off individually in the same cycle and comes back in the order of
// FW-S14. An intervention that does not end within approx. 3 s of heartbeats
// without a gap becomes FW-S11.
//
// Not here yet: the note "enable in progress" and the lock (FW-S19, FW-S57,
// #344): `locked` is an input that is false until then.
//
// This file is part of the logic: it uses no ESP-IDF header and builds on the
// computer (E225).
#pragma once

#include <cstdint>
#include <optional>

#include "logic/full_self_test.h"

namespace logic::main_switch {

// FW-S13, MA3 step 5 (and step 3, E256): how long +12V_SW may take
// to go off after GPIO15 or the enable went off, approx. 10 s. The capacitors
// behind Q1 discharge through the divider (starting value).
inline constexpr std::uint64_t kOffWithinUs = 10'000'000;
// FW-S13: steps 3 to 5 run only if GPB3 shows the enable within approx. 3 s
// of heartbeats without a gap (FW-S11, starting value).
inline constexpr std::uint64_t kEnableWithinUs = 3'000'000;
// FW-S14: GPIO15 and the enable at GPB3 without a break for longer than
// approx. 1 s: the main switch counts as on (starting value).
inline constexpr std::uint64_t kOnAfterUs = 1'000'000;
// FW-S13, E263, WD-04: the watchdog enables with the third heartbeat in a
// row. Step 1 is decided before the second heartbeat goes out: step 2
// switches GPIO15 on only while at most this many have been sent, so that
// the second goes out while it is on.
inline constexpr std::uint32_t kStep1MaxHeartbeatsSent = 1;
// FW-S13, E263: step 2 reads GPB6 only once this many have been sent, in the
// cycle after the second (approx. 250 ms later, time for the watchdog to
// react to it), and switches GPIO15 off in that cycle, before the third.
inline constexpr std::uint32_t kStep2ReadWithHeartbeatsSent = 2;
// FW-S10, FW-S11: a gap in the own heartbeats is more than approx. 1 s
// between two of them, the gap after which the watchdog starts its count of
// three again (WD-04), and the longest the heartbeat may pause in normal
// operation (FW-S08). The control loop gives the start of the run of
// heartbeats without such a gap (Inputs::gapless_since_us).
inline constexpr std::uint64_t kHeartbeatGapUs = 1'000'000;
// FW-S11: the enable at GPB3 without a break for approx. 60 s brings GPIO15
// and the loads back (starting value), every time (E266).
inline constexpr std::uint64_t kStableEnableUs = 60'000'000;

// FW-S17: the cases that open the main switch, as bits of
// Inputs::off_cases. Each comes with its own issue; the control loop sets
// those that exist.
enum OffCase : std::uint16_t {
  kFwS25 = 1u << 0,  // error of the MCP23017 confirmed (FW-S27 included)
  kFwS29 = 1u << 1,  // CO2 energized although it should be closed
  kFwS33 = 1u << 2,
  kFwS37 = 1u << 3,
  kFwS16 = 1u << 4,  // main switch faulty (U13)
  kFwS11 = 1u << 5,  // watchdog does not enable
  kFwS19 = 1u << 6,  // failed starts at the enable of the main switch
};

// What one cycle gives the main switch.
struct Inputs {
  std::uint64_t now_us = 0;
  // GPB3 and GPB6 from a usable reading of the MCP23017 (connection table
  // B09, B20). Empty when the reading cannot be used in this cycle.
  std::optional<bool> watchdog_enables;  // GPB3 High
  std::optional<bool> voltage_behind;    // GPB6 High: +12V_SW is up
  // Heartbeats sent since the start, and the time of the first.
  std::uint32_t heartbeats_sent = 0;
  std::uint64_t first_heartbeat_us = 0;
  // FW-S10, FW-S11: the time of the first heartbeat of the run without a gap
  // (kHeartbeatGapUs) that still goes on. Empty before the first heartbeat
  // and while the last one is longer than kHeartbeatGapUs ago.
  std::optional<std::uint64_t> gapless_since_us;
  // FW-S17: the cases of its list that keep the main switch off in this
  // cycle (bits of OffCase). So far the control loop gives FW-S25.
  std::uint16_t off_cases = 0;
  // FW-S19, FW-S57: the main switch is locked (false until #344).
  bool locked = false;
};

// A step of MA3, as a bit: 1 << (step - 1).
inline constexpr std::uint8_t step_bit(int step) {
  return static_cast<std::uint8_t>(1u << (step - 1));
}

// What happened in one call, for the console.
struct Events {
  // E249: GPB3 showed "enabled" before the first own heartbeat after a start
  // with the reset reason power-on: the warning "Watchdog enables without
  // heartbeats".
  bool enables_without_heartbeats = false;
  // E9, E142, E200: the log entry "Self-test incomplete" (no notice), at
  // most once per start.
  bool incomplete = false;
  // Steps judged in this call (bits of step_bit()).
  std::uint8_t passed = 0;
  // Failed steps: 1, 2, 3 or 5 a warning, 4 an alarm (E110, E197).
  std::uint8_t failed = 0;
  // Steps skipped in this call (bits of step_bit()).
  std::uint8_t skipped = 0;
  // The self-test ended in this call.
  bool done = false;
  // FW-S14: the main switch counts as on from this call on, or no longer.
  bool turned_on = false;
  bool turned_off = false;
  // FW-S10: the notice of an intervention without a restart.
  bool intervention = false;
  // FW-S11: the alarm "Watchdog does not enable" is raised in this call, or
  // ends (approx. 60 s of stable enable, GPIO15 on again).
  bool no_enable_raised = false;
  bool no_enable_ended = false;

  bool any() const {
    return enables_without_heartbeats || incomplete || passed != 0 || failed != 0 ||
           skipped != 0 || done || turned_on || turned_off || intervention ||
           no_enable_raised || no_enable_ended;
  }
};

struct Output {
  // GPIO15, the enable of the ESP32.
  bool enable = false;
  Events events;
};

class MainSwitch {
 public:
  // `after_power_on`: the reset reason of this start is power-on
  // (ESP_RST_POWERON, E152, E249). `full_test`: the note of the full
  // self-test was there at this start, with its result (FW-S15, E250); empty
  // for a start without it.
  explicit MainSwitch(bool after_power_on,
                      std::optional<full_self_test::Result> full_test = std::nullopt)
      : after_power_on_(after_power_on), full_test_(full_test) {}

  Output update(const Inputs& in);

  // FW-S14: GPIO15 on and GPB3 showing the enable, both without a break for
  // longer than kOnAfterUs. Loads switch on only while this is true.
  bool on() const { return on_; }
  // The self-test is over, GPIO15 is on unless a case keeps it off.
  bool self_test_done() const { return state_ == State::kOperation; }
  // FW-S11: the alarm "Watchdog does not enable" stands (from its raise to
  // its end). The page with "Re-enable" is shown while it stands (E269).
  bool no_enable_alarm() const { return wait_ == Wait::kStableEnable; }

 private:
  enum class State : std::uint8_t {
    kStep1,         // also before the first usable reading
    kStep2,         // GPIO15 on, until the reading after the second heartbeat
    kAwaitEnable,   // before step 3
    kStep3,
    kStep4,         // GPIO15 on since the last call
    kStep5,
    kNoEnable,      // no enable within kEnableWithinUs: FW-S11, then operation
    kOperation,
  };

  // E266: the way back after GPB3 "not enabled", the same for FW-S10 and
  // FW-S11; they differ only in what they wait for.
  enum class Wait : std::uint8_t {
    kNone,
    kNewEnable,     // FW-S10: GPIO15 stays on, the loads wait for the enable
    kStableEnable,  // FW-S11: GPIO15 off, the alarm, kStableEnableUs of enable
  };

  void skip_steps_1_and_2(Events& ev);
  void end(Events& ev, std::uint8_t skipped);
  void way_back(const Inputs& in, bool usable, bool enabled, Events& ev);
  void track_on(const Inputs& in, bool enable, Events& ev);

  bool after_power_on_;
  std::optional<full_self_test::Result> full_test_;
  bool first_update_ = true;
  // FW-S15, E249: in the full test GPB3 showed "enabled" in step 1 before the
  // first heartbeat, so step 2 is left out and the warning stands in for the
  // log entry. "Enabled" only after the first heartbeat leaves out nothing
  // (E263).
  bool full_no_step2_ = false;
  State state_ = State::kStep1;
  std::uint64_t since_us_ = 0;  // start of the wait in steps 3 and 5
  bool on_ = false;
  bool incomplete_written_ = false;
  bool e249_warned_ = false;
  bool both_since_valid_ = false;
  std::uint64_t both_since_us_ = 0;
  Wait wait_ = Wait::kNone;
  // FW-S11: since when GPB3 shows the enable without a break.
  bool stable_since_valid_ = false;
  std::uint64_t stable_since_us_ = 0;
};

}  // namespace logic::main_switch
