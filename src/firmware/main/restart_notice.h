// The notice "Restart" on the hardware (FW-S21, FW-S04): reads the reset
// reason, the core dump in the flash and the NVS, writes the notice and keeps
// the time for the next one (E255). What it means is decided in
// logic/restart_notice.h (E225).
#pragma once

namespace restart_notice {

// Once at the start, after rtc::start() (the time). `i2c_note`: the note of
// FW-S25 was there (restart_note::take()). A planned restart (E255 (3)) it
// finds itself: the first start of a new firmware not yet marked as valid
// (FW-S23); the note of the full self-test (FW-S15) comes with it (#342). Writes the notice "Restart" to the console, or
// none for a planned restart, then stores the checksum of a core dump it
// reported and the time while it is valid, and starts the task that stores
// the time approx. every minute (E255). Switches nothing.
void start(bool i2c_note);

}  // namespace restart_notice
