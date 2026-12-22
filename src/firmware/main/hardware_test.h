// The hardware test (CONFIG_PAL_HARDWARE_TEST, README "Hardware test"): a
// build for the breadboard in which the day plan switches nothing and the
// CO2 valve follows only a console command (#494). Never on the tank.
#pragma once

#include "logic/control_loop.h"

namespace hardware_test {

// A line of the console: "co2_test open" or "co2_test closed". Others are
// ignored.
void command(const char* line);

// What the control loop asks instead of the day plan: closed at every start,
// after "open" open without an end until "closed". Every rule of the loop
// applies as with the day plan (FW-S14, FW-S17, FW-S29, FW-S57).
logic::control_loop::Co2Plan& co2_plan();

}  // namespace hardware_test
