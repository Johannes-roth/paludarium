// FW-S21, FW-S04: the notice "Restart" after every unplanned restart, with
// its reason and the downtime, decided once at the start from what the
// hardware side found: the reset reason, the note of FW-S25, whether the
// restart was planned (E255 (3)), the core dump in the flash (FW-S18) and the
// times of the clock.
//
// The hardware side (main/restart_notice.cpp) reads them, writes the notice
// and then does what it says: it stores the checksum of the core dump it
// reported, and stores the time approx. every minute or deletes it (E255).
//
// This file is part of the logic: it uses no ESP-IDF header and builds on the
// computer (E225).
#pragma once

#include <cstdint>

namespace logic::restart_notice {

// E255 (1): approx. every 60 s the hardware side stores the time while it is
// valid (starting value).
inline constexpr std::uint32_t kStoreIntervalS = 60;

// The reset reason of the ESP32, sorted for FW-S21.
enum class ResetKind : std::uint8_t {
  // Power-on, the reset via EN (which the watchdog uses, E152) and every
  // other reason without a meaning of its own here.
  kOther,
  // A panic or a watchdog of the ESP32 itself (FW-S21).
  kCrash,
  // FW-S21: brownout (ESP_RST_BROWNOUT).
  kBrownout,
};

// The reason the notice names (FW-S21).
enum class Reason : std::uint8_t {
  kCrash,
  kI2cError,
  kBrownout,
  kPowerOutageOrWatchdog,
};

// What the start found. A value the hardware side could not read is given as
// not there (E9: nothing is made up).
struct Start {
  ResetKind reset = ResetKind::kOther;
  // FW-S25: its note was there, it stopped the heartbeats on purpose.
  bool i2c_note = false;
  // E255 (3): a planned restart, the first start of a new firmware not yet
  // marked as valid (FW-S23) or the note of the full self-test (FW-S15).
  bool planned = false;

  // FW-S18: a core dump in the flash whose image checks out, and its
  // checksum.
  bool core_dump = false;
  std::uint32_t core_dump_checksum = 0;
  // FW-S21: the checksum of the last core dump that was reported, from the
  // NVS.
  bool reported = false;
  std::uint32_t reported_checksum = 0;

  // FW-S04, FW-S28: the time now (UTC, seconds), only if it is valid.
  bool time_valid = false;
  std::int64_t now_utc_s = 0;
  // E255 (1): the last time stored before this start.
  bool stored = false;
  std::int64_t stored_utc_s = 0;
};

// What the start does with it.
struct Notice {
  // FW-S21: exactly one notice "Restart", none for a planned restart.
  bool give = false;
  Reason reason = Reason::kPowerOutageOrWatchdog;
  // FW-S21: the core dump in the flash belongs to this crash: the notice
  // names the reason from it.
  bool from_core_dump = false;
  // FW-S04: the downtime, only from a valid time and a stored time not later
  // than it.
  bool has_downtime = false;
  std::int64_t downtime_s = 0;
  // FW-S21: after the notice is given, the hardware side stores this
  // checksum as reported. The core dump itself stays in the flash.
  bool mark_reported = false;
  std::uint32_t checksum_to_mark = 0;
  // E255 (1): the start has no valid time: the hardware side deletes the
  // stored one. A run without a valid time stores none, and the next downtime
  // would otherwise count that run too. Also after a planned restart.
  bool delete_stored = false;
};

// Decides the notice of this start. If several reasons apply, the first one
// counts (E255 (2)): crash, a planned restart (no notice), I²C error,
// brownout, power outage or watchdog. What it says about the stored time
// holds with or without a notice.
Notice decide(const Start& start);

}  // namespace logic::restart_notice
