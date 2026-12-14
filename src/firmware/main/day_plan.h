// The day plan on the hardware (FW-O01 to FW-O04, FW-O07, FW-S03): a task
// that asks the logic (logic/day_plan.h) about once per second with the valid
// time of rtc::now_utc(), keeps the day start and the last reset or "Day
// ends" in the NVS (E261) and gives the control loop the end of the CO2 time.
// What it means is decided in the logic (E225).
#pragma once

#include "logic/control_loop.h"

namespace day_plan {

// The console commands that stand in for the signals of the web app and the
// shortcuts until M7 and M8: "Day starts" (FW-O01), the reset of the day
// start (FW-O03), "Day ends" and switching it off (FW-O04).
inline constexpr const char* kCommand = "day_start";
inline constexpr const char* kResetCommand = "day_reset";
inline constexpr const char* kDayEndsCommand = "day_end";
inline constexpr const char* kResumeCommand = "day_resume";

// Starts the task, after rtc::start() (it needs the time zone and the time).
// Normal firmware only. Without it the CO2 valve stays closed.
void start();

// A line of the console: true if it is one of the commands above. The task
// of the plan takes it at its next run (within approx. 1 s).
bool command(const char* line);

// FW-O02: what the control loop asks. Before start() and without the task
// the CO2 time has ended (0): the valve stays closed.
logic::control_loop::Co2Plan& co2_plan();

}  // namespace day_plan
