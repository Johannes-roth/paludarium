// The feedback of the CO2 switch (FW-S29): GPA6 against the target of the
// CO2 valve, whenever the main switch is on (FW-S14), also while CO2 is
// locked.
//
// Connection table G48: with the main switch on, GPA6 is High while the valve
// is unpowered and Low while it is energized. A Low although the valve should
// be closed is a shorted switch, a pulled valve cable or an open coil, or a
// blown F6: the firmware cannot tell them apart (E102).
//
//   target  | GPA6 | after approx. 2 s without a break
//   open    | Low  | nothing (energized, as it should)
//   closed  | High | nothing (unpowered, as it should)
//   open    | High | warning "unpowered", CO2 locked (E197)
//   closed  | Low  | alarm "energized", CO2 locked, the main switch off at
//           |      | once and locked; within the CO2 time of the day plan
//           |      | only at its end, if GPA6 still shows "energized" (E110)
//
// The control loop calls update() once in every cycle, with the reading of
// the MCP23017 of this cycle and the target the outputs had at that reading.
// A cycle in which the check does not run (main switch not on, a reading
// that cannot be used) is a break: a mismatch counts again from the start.
//
// Part of the logic: no ESP-IDF header, builds on the computer (E225).
#pragma once

#include <cstdint>

#include "logic/locks.h"

namespace logic::co2_feedback {

// FW-S29, E168: a mismatch counts only after approx. 2 s without a break
// (starting value).
inline constexpr std::uint64_t kMismatchUs = 2'000'000;

struct Inputs {
  std::uint64_t now_us = 0;
  // FW-S14, FW-S29: the main switch is on, also in this reading (GPIO15 and
  // GPB3), and the reading can be used. False pauses the check.
  bool check_runs = false;
  // The target of the CO2 valve at this reading: GPA0 High (connection
  // table G03), the valve should be open.
  bool should_be_open = false;
  // GPA6 High (connection table G48): the valve is unpowered. Only with
  // check_runs.
  bool gpa6_high = false;
  // FW-S29, E110: within the time in which CO2 should run anyway, the CO2
  // time of the day plan (FW-O02), whether the valve is locked or not.
  bool within_co2_time = false;
};

// What happened in one call, for the console.
struct Events {
  // FW-S29, E197: "unpowered" although the valve should be open: the warning,
  // CO2 locked.
  bool unpowered = false;
  // FW-S29: "energized" although the valve should be closed: the alarm, CO2
  // locked. With `waits_for_co2_end` within the CO2 time: the main switch
  // goes off only at its end, if GPA6 still shows "energized" then.
  bool energized = false;
  bool waits_for_co2_end = false;
  // FW-S29, FW-S17: the main switch opened and locked in this call.
  bool main_switch_locked = false;

  bool any() const { return unpowered || energized || main_switch_locked; }
};

struct Output {
  // FW-S17: the case FW-S29 keeps the main switch off in this cycle.
  bool main_switch_off = false;
  Events events;
};

class Co2Feedback {
 public:
  // FW-S57: the locks of FW-S29 are set in `locks`.
  explicit Co2Feedback(logic::locks::Locks& locks) : locks_(locks) {}

  Output update(const Inputs& in);

 private:
  enum class Mismatch : std::uint8_t { kNone, kUnpowered, kEnergized };

  logic::locks::Locks& locks_;
  Mismatch mismatch_ = Mismatch::kNone;
  std::uint64_t since_us_ = 0;
  // The warning or the alarm of this mismatch was raised.
  bool raised_ = false;
};

}  // namespace logic::co2_feedback
