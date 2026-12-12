// FW-S25: what follows from an I²C error or a deviation (FW-S27) at the
// MCP23017, in every loop cycle. The driver (logic/mcp23017.h) only detects
// and reports, this class reacts:
//
// 1. A reading that fails or deviates is repeated once at once, and so is a
//    write of the outputs that fails, followed by a reading. If the repeat is
//    fine, it was a single error, and the cycle goes on.
// 2. If the error is confirmed: main switch off, ATO and fertilizer disabled,
//    alarm with its cause. Then free the bus (nine clocks on SCL) and set up
//    the MCP23017 again (FW-S05). If it answers and reads back correctly, the
//    cycle goes on and the alarm ends: the main switch may come back after
//    its usual checks (FW-S14), ATO and fertilizer run again.
// 3. If that fails, or the fault comes more often than three times in one
//    hour: note the reason in the flash and stop the heartbeats on purpose, so
//    that the watchdog resets ESP32 and MCP23017.
// 4. At the start after that restart, if the fault is still there: main switch
//    off, alarm, and the MCP23017 is no longer part of the loop cycle (FW-S06):
//    the heartbeats go on without it. Approx. every minute the bus is freed
//    and the MCP23017 set up again. If it then reads back correctly, it is
//    part of the cycle again, as after step 2.
//
// The main switch itself and ATO and fertilizer come with their issues: here
// the cycle only says that they must be off. The alarm is reported as an
// event, the alarm logic (section A) comes with the alarm catalog.
//
// This file is part of the logic: it uses no ESP-IDF header and builds on the
// computer (E225).
#pragma once

#include <array>
#include <cstdint>

#include "logic/mcp23017.h"

namespace logic::mcp23017 {

// FW-S25: more often than three times in one hour (starting values).
inline constexpr int kMaxFaultsPerHour = 3;
inline constexpr std::uint64_t kFaultWindowUs = 3600ull * 1'000'000;
// FW-S25: approx. every minute while the MCP23017 is out of the loop cycle
// (starting value).
inline constexpr std::uint64_t kRetryOutOfLoopUs = 60ull * 1'000'000;

// Frees the first I²C bus: at most nine clocks on SCL until SDA is High, then
// the bus is ready again (FW-S25). False if the bus could not be opened again.
class BusRecovery {
 public:
  virtual bool free_bus() = 0;

 protected:
  ~BusRecovery() = default;
};

// What must go off at once when an error is confirmed, before the bus is
// freed (FW-S25, MA1): the main switch (GPIO15, directly at the ESP32, so it
// does not depend on the MCP23017), and ATO and fertilizer.
class Shutdown {
 public:
  virtual void main_switch_off() = 0;
  // ATO and fertilizer come in M4 (#340): until then there is nothing to do.
  virtual void ato_and_fertilizer_off() = 0;

 protected:
  ~Shutdown() = default;
};

// The note in the flash that the firmware stops the heartbeats on purpose
// because of the MCP23017 (FW-S25, the reason "I²C error" of FW-S21).
class RestartNote {
 public:
  // False if it could not be written.
  virtual bool write() = 0;

 protected:
  ~RestartNote() = default;
};

// What the alarm names (FW-S25, FW-S27, E247).
enum class Cause : std::uint8_t {
  kNone,
  // The connection failed: an I²C error.
  kConnection,
  // An output deviates (GPIO or OLAT). The reading names the output.
  kOutput,
  // The configuration deviates (IODIR, IOCON, GPPU, IPOL) or the MCP23017 is
  // not set up. The reading names the pin or register.
  kConfiguration,
};

// The cause of a reading that is not ok. A failed connection first: then
// nothing else was read.
Cause cause_of(const Reading& reading);

enum class State : std::uint8_t {
  // Part of the loop cycle (normal operation).
  kRunning,
  // The heartbeats are stopped on purpose until the watchdog resets (step 3).
  kAwaitingReset,
  // Not part of the loop cycle, set up again approx. every minute (step 4).
  kOutOfLoop,
};

// What the MCP23017 part of one loop cycle did.
struct Step {
  // The last reading of this cycle: after the repeat or after the set-up.
  // Not read while out of the loop or waiting for the reset.
  Reading reading;
  // The reading is ok: its inputs can be used and the outputs may be set.
  bool usable = false;
  // FW-S06: the MCP23017 part of the cycle is done, its error handled, or the
  // MCP23017 is not part of the cycle. False only while the heartbeats are
  // stopped on purpose.
  bool done = false;

  // FW-S25, FW-S17: in this cycle the main switch must be off, and ATO and
  // fertilizer disabled. At the confirmation Shutdown has switched them off
  // already, these say that they must stay off.
  bool main_switch_off = false;
  bool ato_and_fertilizer_off = false;

  // Events of this cycle, for the console.
  // The first reading was not ok, or the write failed, and was repeated.
  bool repeated = false;
  // The error was confirmed in this cycle: the alarm is raised with this
  // cause (kNone: not in this cycle). `confirmed_reading` names the pins.
  Cause confirmed = Cause::kNone;
  Reading confirmed_reading;
  // The bus was freed and the MCP23017 set up again in this cycle, with the
  // result (true: it reads back correctly).
  bool set_up_again = false;
  bool set_up_again_ok = false;
  // The alarm ended in this cycle: the MCP23017 reads back correctly again.
  bool alarm_ended = false;
  // In this cycle the heartbeats were stopped on purpose (step 3), with or
  // without the note in the flash.
  bool reset_requested = false;
  bool note_written = false;
  // In this cycle the MCP23017 left the loop cycle (step 4).
  bool left_the_loop = false;
};

class Supervisor {
 public:
  // `after_restart`: the note of step 3 was there at this start, the restart
  // came from it.
  Supervisor(Mcp23017& mcp, BusRecovery& bus, Shutdown& shutdown, RestartNote& note,
             bool after_restart)
      : mcp_(mcp), bus_(bus), shutdown_(shutdown), note_(note), after_restart_(after_restart) {}

  // The MCP23017 part of one loop cycle: the reading of FW-S27 and what
  // follows from it.
  Step run(std::uint64_t now_us);

  // The outputs could not be written (an I²C error). Step 1 as for a
  // reading (#340): `levels` are written once more at once, then read back.
  // If the write and the reading are fine, it was a single error. If the
  // write fails again, the error is confirmed with the cause "connection",
  // if the reading is not ok, with its cause (step 2). Called only in a cycle
  // whose step was usable.
  Step after_write_error(std::uint64_t now_us, std::uint16_t levels);

  State state() const { return state_; }
  // The alarm of FW-S25 is raised and its cause is not gone yet.
  bool alarm_active() const { return alarm_active_; }

 private:
  void confirmed(Step& step, std::uint64_t now_us);
  bool too_many_faults(std::uint64_t now_us);
  bool set_up_and_read_back(Step& step);
  void off(Step& step) const;

  Mcp23017& mcp_;
  BusRecovery& bus_;
  Shutdown& shutdown_;
  RestartNote& note_;
  bool after_restart_;
  State state_ = State::kRunning;
  bool alarm_active_ = false;
  std::uint64_t last_try_us_ = 0;
  // The times of the last confirmed faults, for "more often than three times
  // in one hour".
  std::array<std::uint64_t, kMaxFaultsPerHour> faults_us_{};
  int fault_count_ = 0;
};

}  // namespace logic::mcp23017
