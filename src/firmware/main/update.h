// Updates over Wi-Fi with automatic rollback on the hardware (FW-S23, E253,
// FW-S08). When the firmware marks itself as valid is decided in
// logic/update.h, when the receiver runs in logic/update_receiver.h.
#pragma once

#include <cstdint>

#include "logic/control_loop.h"

namespace update {

// Once at the start, before control_loop::start(): asks the bootloader
// whether this firmware is new and waits for its check (pending), and writes
// "update start". Takes a few milliseconds (it reads the flash). Returns
// whether the firmware was pending, for the notice "Restart" (E255 (3)).
bool check_at_start();

// FW-S23: after every loop cycle, in the task of the loop. Only logic: the
// mark in the flash is written by a task of its own on the first core, so
// that the cycle does not wait for it.
void after_cycle(const logic::control_loop::Cycle& cycle);

// Normal firmware only, after Wi-Fi is set up: starts the receiver of
// updates (README "Updates over Wi-Fi") when the bootloader can roll back,
// sdkconfig.local holds a key and the running firmware is signed. Otherwise
// it writes why not and receives nothing.
void start_receiver();

}  // namespace update
