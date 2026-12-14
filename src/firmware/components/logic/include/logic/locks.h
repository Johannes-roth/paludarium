// The locks "until Re-enable" (FW-S57): kept in a Store (the NVS on the
// hardware side), they survive every restart and only "Re-enable" lifts
// them.
//
// So far the two locks of FW-S29: the CO2 valve after its feedback, and the
// main switch after "CO2 energized". The others of FW-S57 (failed starts of
// FW-S19, the leak, the ATO, the fogger) get their bit with their issue
// (#344 and the issues of their loads); the lock of a failed start is lifted
// only on the device, not from the web app.
//
// Part of the logic: no ESP-IDF header, builds on the computer (E225).
#pragma once

#include <cstdint>
#include <optional>

namespace logic::locks {

// FW-S57: one bit per lock, as stored.
enum Lock : std::uint16_t {
  // FW-S29: CO2 locked after "unpowered" or "energized".
  kCo2Feedback = 1u << 0,
  // FW-S29: the main switch locked after "CO2 energized" although the valve
  // should be closed.
  kMainSwitchAfterCo2 = 1u << 1,
};

// FW-S57: the locks that "Re-enable" lifts on the device or in the web app
// (so far every lock there is).
inline constexpr std::uint16_t kReenableOnDeviceOrWebApp = kCo2Feedback | kMainSwitchAfterCo2;

// FW-S57: where the locks are kept across a restart.
class Store {
 public:
  // False if none is stored or it cannot be read.
  virtual bool load(std::uint16_t& bits) = 0;
  // False if it could not be stored.
  virtual bool save(std::uint16_t bits) = 0;

 protected:
  ~Store() = default;
};

// What "Re-enable" did.
struct Reenabled {
  // The locks it lifted (bits of Lock), 0 when none was set.
  std::uint16_t lifted = 0;
  // Only with `lifted`: storing worked. If not, the lifted locks hold again
  // after a restart (the safe side).
  bool save_ok = true;
};

class Locks {
 public:
  explicit Locks(Store& store) : store_(store) {}

  // Once at the start: the stored locks hold from the first loop cycle on.
  // Returns the bits found (0 when none).
  std::uint16_t start();

  bool held(std::uint16_t lock) const { return (bits_ & lock) != 0; }
  std::uint16_t bits() const { return bits_; }

  // Sets locks at once; save_pending() stores them. Kept apart so that the
  // control loop switches off first and writes the flash after it.
  void lock(std::uint16_t bits);

  // Stores the locks set since the last call. Empty when nothing was set,
  // otherwise whether storing worked. A failed store is not repeated: the
  // lock holds in this run all the same, only a restart loses it.
  std::optional<bool> save_pending();

  // FW-S57: "Re-enable" on the device or in the web app (until then a
  // console command): lifts the locks of kReenableOnDeviceOrWebApp.
  Reenabled reenable();

 private:
  Store& store_;
  std::uint16_t bits_ = 0;
  bool pending_ = false;
};

}  // namespace logic::locks
