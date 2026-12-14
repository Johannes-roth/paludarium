// The locks "until Re-enable" on the hardware (FW-S57): kept in the NVS
// (namespace "locks"), and the console command that stands in for
// "Re-enable" on the device and in the web app until they come. What a lock
// means is decided in the logic (logic/locks.h, E225).
#pragma once

#include "logic/locks.h"

namespace locks {

// FW-S57: the console command "Re-enable" (until the device and the web app
// can give it).
inline constexpr const char* kReenableCommand = "reenable";

// The store in the NVS, for logic::locks::Locks in the task of the loop.
logic::locks::Store& store();

// A line of the console: true if it is the command above. The task of the
// loop takes it before its next cycle (within approx. 250 ms).
bool command(const char* line);

// For the task of the loop: true once after each command.
bool take_reenable();

}  // namespace locks
