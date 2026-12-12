// The second I²C bus and the clock DS3231 on the hardware (FW-S26, FW-S28).
// The logic is in components/logic (logic/rtc.h).
#pragma once

namespace rtc {

// Sets up the second bus, reads the DS3231 once and decides whether the time
// is valid and whether the reminder to replace the coin cell comes (FW-S28).
// Writes what it found to the console (README, "Output on the serial
// console"). In the normal firmware it then reads the console command
// "coin_cell_replaced", which stands in for the entry of the web app (WA-E02)
// until M7. Switches nothing and does not touch the first bus.
void start();

}  // namespace rtc
