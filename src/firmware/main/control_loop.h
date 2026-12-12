// The control loop on the hardware: a task that runs the loop cycles of
// logic/control_loop.h, and the heartbeat output on GPIO16 (FW-S06).
#pragma once

namespace control_loop {

// Starts the task of the control loop. Called once, after mcp23017::start():
// from then on only this task uses mcp23017::driver(). The first cycle runs at
// once, so that the first heartbeat comes early (FW-S07). `after_restart`:
// the note of FW-S25 was there at this start (restart_note::take()).
void start(bool after_restart);

// FW-S07: true once the first heartbeat has gone out. Wi-Fi waits for it
// (net.cpp). Any task may ask.
bool first_heartbeat_sent();

}  // namespace control_loop
