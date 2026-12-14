// The feedback of the CO2 switch (FW-S29, E267): GPA6 against the target of
// the CO2 valve, whenever the main switch is on (FW-S14), also with the CO2
// function off, in maintenance and while CO2 is locked.
//
// Connection table G48: with the main switch on, GPA6 is High while the valve
// is unpowered and Low while it is energized. A Low although the valve should
// be closed is a shorted switch, a pulled valve cable or an open coil, or a
// blown F6: the firmware cannot tell them apart (E102).
//
//   target  | GPA6 | after approx. 2 s without a break
//   open    | Low  | nothing (energized, as it should)
//   closed  | High | nothing (unpowered, as it should)
//   open    | High | warning "unpowered", once while it lasts, no lock
//   closed  | Low  | alarm "energized": CO2 locked, the main switch off at
//           |      | once, also within the CO2 time, and locked (FW-S57)
//
// The control loop calls update() once in every cycle, with the reading of
// the MCP23017 of this cycle and the target the outputs had at that reading.
// A cycle in which the check does not run (main switch not on, a reading
// that cannot be used) is a break: a mismatch counts again from the start
// (E267 (3)). The locks and the switch-off are the control loop's
// (logic/control_loop.h).
//
// Part of the logic: no ESP-IDF header, builds on the computer (E225).
#pragma once

#include <cstdint>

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
  // table G03), the valve should be open. Only with check_runs.
  bool should_be_open = false;
  // GPA6 High (connection table G48): the valve is unpowered. Only with
  // check_runs.
  bool gpa6_high = false;
};

// What happened in one call, for the console and the control loop.
struct Events {
  // FW-S29, E267 (2): "unpowered" although the valve should be open: the
  // warning, once while the mismatch lasts, and its end.
  bool unpowered_raised = false;
  bool unpowered_ended = false;
  // FW-S29, E267 (1): "energized" although the valve should be closed: the
  // alarm, once per mismatch. The control loop locks CO2 and the main switch
  // and switches the main switch off in the same cycle.
  bool energized = false;

  bool any() const { return unpowered_raised || unpowered_ended || energized; }
};

class Co2Feedback {
 public:
  Events update(const Inputs& in);

 private:
  enum class Mismatch : std::uint8_t { kNone, kUnpowered, kEnergized };

  Mismatch mismatch_ = Mismatch::kNone;
  std::uint64_t since_us_ = 0;
  // The warning or the alarm of this mismatch was raised.
  bool raised_ = false;
};

}  // namespace logic::co2_feedback
