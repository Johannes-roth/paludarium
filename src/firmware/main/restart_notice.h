// The notice "Restart" on the hardware (FW-S21, FW-S04): reads the reset
// reason, the core dump in the flash and the NVS, writes the notice and keeps
// the time for the next one (E255). What it means is decided in
// logic/restart_notice.h (E225).
#pragma once

namespace restart_notice {

// Once at the start, after rtc::start() (the time). `i2c_note`: the note of
// FW-S25 was there (restart_note::take()). `full_test_note`: the note of the
// full self-test was there (full_self_test_note::take(), FW-S15), a planned
// restart (E255 (3)). `update_pending`: the other planned restart, the first
// start of a new firmware not yet marked as valid (FW-S23), as
// update::check_at_start() read it: by now it can already be marked. Writes the
// notice "Restart" to the console, or none for a planned restart, then
// stores the checksum of a core dump it reported and the time while it is
// valid, and starts the task that stores the time approx. every minute
// (E255). Switches nothing.
void start(bool i2c_note, bool full_test_note, bool update_pending);

}  // namespace restart_notice
