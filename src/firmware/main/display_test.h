// Display test on the breadboard (#261): test images, brightness, white
// balance and the load of Wi-Fi, BLE and NVS by single keys over the serial
// console. Only in the display test (CONFIG_PAL_DISPLAY_TEST), README
// "Display test".
#pragma once

namespace display_test {

// Shows image 6 and then handles keys forever. Returns at once when the
// display test is not built in.
void run();

}  // namespace display_test
