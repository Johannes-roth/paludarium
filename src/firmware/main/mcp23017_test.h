// Test of the MCP23017 on the breadboard (#338): switches the CO2 valve output
// on and restarts the ESP32 by software, again and again, so that an LED at
// GPA0 shows when the start switches it off (FW-S05). Only with
// CONFIG_PAL_MCP23017_TEST, README "MCP23017 test".
#pragma once

namespace mcp23017_test {

// Right after the set-up of the MCP23017: waits 2 s, so that the eye can tell
// the set-up from the next step of the start. Nothing when the test is not
// built in.
void pause_after_set_up();

// Runs the test and never returns. Returns at once when the test is not built
// in.
void run();

}  // namespace mcp23017_test
