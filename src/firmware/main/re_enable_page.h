// The page with "Re-enable" on the LED matrix (E269): shown while the alarm
// "Watchdog does not enable" (FW-S11) or a lock (FW-S57) stands, with its
// cause, dark otherwise (Calm Tech).
// The logic draws it (logic/re_enable.h), the control loop decides when it
// is shown and takes the press (control_loop.h).
#pragma once

namespace re_enable_page {

// Starts the task of the page. After matrix::start(); it is then the only
// task that calls matrix::show(). Not in the display test, which shows its
// own images, and not in the MCP23017 test, which runs no control loop.
void start();

}  // namespace re_enable_page
