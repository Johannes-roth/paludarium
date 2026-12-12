// The MCP23017 at the first I²C bus: the hardware side of
// logic/mcp23017.h. It opens the bus, sets the MCP23017 up at the start
// (FW-S05), frees the bus for FW-S25 and writes what a reading found to the
// console.
#pragma once

#include "logic/mcp23017.h"
#include "logic/mcp23017_supervisor.h"

namespace mcp23017 {

// Opens the first I²C bus and sets up the MCP23017 (FW-S05). Must be the
// first step of every start, and is called only there: a later set-up (FW-S25)
// is driver().set_up(). False on an I²C error, e.g. without an MCP23017.
bool start();

// The driver, for one task only: the control loop.
logic::mcp23017::Mcp23017& driver();

// FW-S25: frees the bus (nine clocks on SCL) and opens it again. For the task
// of the control loop only, like driver().
logic::mcp23017::BusRecovery& bus_recovery();

// Writes the result of start() to the console, and with `again` that of a
// set-up of FW-S25.
void print_set_up(bool ok, bool again = false);

// Writes one line with the result of a reading to the console and one for
// every deviation, which names the pin (FW-S27).
void print_reading(const logic::mcp23017::Reading& reading);

}  // namespace mcp23017
