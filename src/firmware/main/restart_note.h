// The note in the NVS before FW-S25 stops the heartbeats on purpose, so that
// the start after the reset by the watchdog knows why it came: then a fault
// still there takes the MCP23017 out of the loop cycle instead of a second
// reset. Its reason is "I²C error" (FW-S21: the notice "Restart" itself comes
// with its issue).
#pragma once

#include "logic/mcp23017_supervisor.h"

namespace restart_note {

// Reads the note and deletes it, once at the start before the first loop
// cycle. True if it was there. A NVS that cannot be opened counts as no note:
// the NVS is never erased here, on a device it holds the settings.
bool take();

// Writes the note (FW-S25).
logic::mcp23017::RestartNote& note();

}  // namespace restart_note
