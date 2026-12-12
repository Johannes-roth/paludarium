// Updates over Wi-Fi with automatic rollback (FW-S23): when a new firmware
// marks itself as valid.
//
// After an update the bootloader starts the new firmware as "pending". It
// stays pending until the firmware marks itself as valid. If it is reset
// before that (the watchdog resets a firmware that hangs or whose heartbeats
// are not valid, WD-03), the bootloader starts the old firmware again.
//
// FW-S23: the new firmware marks itself as valid only when a complete loop
// cycle has run (its first own heartbeat, FW-S06) and GPB3 has then shown the
// enable without a break for approx. 10 s. The enable of the old firmware
// lasts at most the approx. 3 s of WD-02 after the restart of the update, so
// an enable of 10 s comes from the new heartbeats. A reading of GPB3 before
// the first own heartbeat does not count, and every cycle without a
// trustworthy "enabled" (GPB3 Low, an I²C error, also one that FW-S25
// repaired in the same cycle, a reading that cannot be trusted) starts the
// 10 s again (E252): a firmware with a break can still
// become valid later, until then it stays pending and the next reset starts
// the old one.
//
// Part of the logic: no ESP-IDF header, builds on the computer (E225). The
// hardware side (main/update.cpp) asks the bootloader whether the firmware
// is pending and marks it as valid.
#pragma once

#include <cstdint>

#include "logic/control_loop.h"

namespace logic::update {

// FW-S23: how long GPB3 must show the enable without a break (starting
// value).
inline constexpr std::uint64_t kValidAfterEnableUs = 10'000'000;

// FW-S23: decides, cycle by cycle, when the firmware may mark itself as
// valid.
class Validation {
 public:
  // pending: the bootloader started this firmware as pending (after an
  // update). Otherwise nothing is ever marked.
  explicit Validation(bool pending) : pending_(pending) {}

  // After every loop cycle, with what it did. It counts by the window of the
  // reading (cycle.read_start_us to cycle.read_end_us), not by the end of the
  // cycle: a cycle that hangs after its reading must not stretch an enable
  // it saw (the watchdog may have removed it meanwhile; the next reading
  // shows it). An enable starts at the end of the window of its first
  // reading and lasts until the start of the window of the latest one, so
  // the uncertainty of the window only ever shortens the 10 s. True exactly
  // once: when the firmware is to be marked as valid now.
  bool after_cycle(const logic::control_loop::Cycle& cycle);

  // The firmware still waits for its check.
  bool pending() const { return pending_ && !marked_; }

 private:
  bool pending_;
  bool marked_ = false;
  bool own_heartbeat_ = false;
  bool enabled_ = false;
  std::uint64_t enabled_since_us_ = 0;
};

// GPB3 shows "enabled" in this reading (High, connection table B09), and the
// reading can be trusted.
bool enabled(const logic::mcp23017::Reading& reading);

// E252: the cycle had an I²C error (FW-S25: a repeat, a failed write, a
// confirmed error or a new set-up), even if FW-S25 repaired it in the same
// cycle. Such a cycle is a break of the enable whatever its last reading
// shows.
bool i2c_error_in(const logic::control_loop::Cycle& cycle);

}  // namespace logic::update
