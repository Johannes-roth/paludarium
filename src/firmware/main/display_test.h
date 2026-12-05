// Display test on the breadboard (#261): test images, brightness, white
// balance and the load of Wi-Fi, BLE and NVS by single keys over the serial
// console. Only in the display test (CONFIG_PAL_DISPLAY_TEST), README
// "Display test".
#pragma once

namespace display_test {

// Shows image 6 and then handles keys forever. Returns at once when the
// display test is not built in.
void run();

// The color depth for matrix::start(): the one chosen with the key `d`
// before the last software restart, else E228's 4 bits. Always 4 bits when
// the display test is not built in.
int depth_bits();

// The latch blanking for matrix::start(): the one chosen with the key `k`
// before the last software restart (#263), else kLatchBlanking (1 clock,
// E232). Always 1 when the display test is not built in.
int latch_blanking();

}  // namespace display_test
