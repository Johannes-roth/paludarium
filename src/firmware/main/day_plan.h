// The day plan on the hardware (FW-O01, FW-O02, FW-O07, FW-S03): a task that
// asks the logic (logic/day_plan.h) about once per second with the valid
// time of rtc::now_utc(), keeps the day start in the NVS and gives the control
// loop the end of the CO2 time. What it means is decided in the logic (E225).
#pragma once

#include "logic/control_loop.h"

namespace day_plan {

// The console command that stands in for the signal "Day starts" (web app
// and shortcut) until M7 and M8 (FW-O01).
inline constexpr const char* kCommand = "day_start";

// Starts the task, after rtc::start() (it needs the time zone and the time).
// Normal firmware only. Without it the CO2 valve stays closed.
void start();

// FW-O01: the signal "Day starts", from the console task. The task of the
// plan takes it at its next run (within approx. 1 s).
void signal();

// FW-O02: what the control loop asks. Before start() and without the task
// the CO2 time has ended (0): the valve stays closed.
logic::control_loop::Co2Plan& co2_plan();

}  // namespace day_plan
