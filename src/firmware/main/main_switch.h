// The main switch at GPIO15 (connection table B, FW-S09: only ever a simple
// output). The logic decides when it is on (logic/main_switch.h, FW-S13,
// FW-S14, FW-S17), this side only drives the pin.
#pragma once

namespace main_switch {

// Drives GPIO15 Low, at once and without waiting.
void off();

// Drives GPIO15 High for `on`, Low otherwise. Only the task of the control
// loop calls it.
void set(bool on);

}  // namespace main_switch
