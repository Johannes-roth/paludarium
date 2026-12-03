// Load as Matter brings it, for the display test (#261): Wi-Fi connected
// with steady traffic, BLE advertising and scanning, writes to the NVS.
// Only in the display test (CONFIG_PAL_DISPLAY_TEST), README "Display test".
#pragma once

namespace test_load {

// Starts all three loads once, does nothing on a second call. Wi-Fi only
// with an SSID in sdkconfig.local.
void start();

// Writes one line with the counters to the console.
void report();

}  // namespace test_load
