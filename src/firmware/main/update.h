// Updates with automatic rollback on the hardware (FW-S23): the state of
// the running firmware and its mark "valid". When it marks itself is
// decided in logic/update.h. The receiver of updates over Wi-Fi follows with
// issue #347.
#pragma once

#include <cstdint>

#include "logic/control_loop.h"

namespace update {

// Once at the start, before control_loop::start(): asks the bootloader
// whether this firmware is new and waits for its check (pending), and writes
// "update start". Takes a few milliseconds (it reads the flash).
void check_at_start();

// FW-S23: after every loop cycle, in the task of the loop. Only logic: the
// mark in the flash is written by a task of its own on the first core, so
// that the cycle does not wait for it.
void after_cycle(const logic::control_loop::Cycle& cycle, std::uint64_t now_us);

}  // namespace update
