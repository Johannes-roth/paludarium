// The control loop on the hardware: a task that runs the loop cycles of
// logic/control_loop.h, the heartbeat output on GPIO16 (FW-S06) and the main
// switch at GPIO15 with its self-test at the start (FW-S13, FW-S14) and the
// full self-test by hand (FW-S15).
#pragma once

#include <optional>

#include "logic/full_self_test.h"
#include "logic/re_enable.h"

namespace control_loop {

// Starts the task of the control loop. Called once, after mcp23017::start():
// from then on only this task uses mcp23017::driver(). The first cycle runs at
// once, so that the first heartbeat comes early (FW-S07). `after_restart`:
// the note of FW-S25 was there at this start (restart_note::take()).
// `after_power_on`: the reset reason is ESP_RST_POWERON (E249, FW-S13).
// `full_test`: the note of the full self-test with its result
// (full_self_test_note::take(), FW-S15), empty without it, and
// `full_test_note_deleted` whether it was deleted again.
void start(bool after_restart, bool after_power_on,
           std::optional<logic::full_self_test::Result> full_test, bool full_test_note_deleted);

// FW-S15: the trigger of the full self-test, until its page in the component
// test: the console command `full_self_test`. Any task may call it; the loop
// starts the test with its next cycle.
void request_full_self_test();

// E269: a short press of the encoder (E59), from the encoder task. The loop
// takes it before its next cycle: on the page with "Re-enable" it starts the
// pattern on GPB7 (FW-S12), elsewhere it does nothing. Turning is not passed
// on: it does nothing on that page.
void encoder_press();

// E269: which cause the page with "Re-enable" names (the alarm of FW-S11 or
// a lock of FW-S57), kNone while it is not shown, as of the last cycle. Any
// task may ask.
logic::re_enable::Page re_enable_page();

// FW-S07: true once the first heartbeat has gone out. Wi-Fi waits for it
// (net.cpp). Any task may ask.
bool first_heartbeat_sent();

}  // namespace control_loop
