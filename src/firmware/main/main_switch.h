// The main switch at GPIO15 (connection table B, FW-S09: only ever a simple
// output). So far the firmware only switches it off: switching it on comes
// with FW-S14.
#pragma once

namespace main_switch {

// Drives GPIO15 Low, at once and without waiting.
void off();

}  // namespace main_switch
