// The driver of the USB port (FW-H02), installed in one place for everything
// that reads the console: the display test (keys) and the console command of
// the clock (rtc.cpp).
#pragma once

namespace usb_console {

// Installs the driver and routes the console output through it, once: a
// second call returns the result of the first. Without the driver nothing
// can be read; the output then stays on the path without the driver. Call it
// from app_main only (not thread-safe). From the first call on, a full
// buffer holds an output for at most approx. 50 ms once and then drops it,
// as without the driver (ESP-IDF, usb_serial_jtag_vfs.c).
bool install_driver();

}  // namespace usb_console
