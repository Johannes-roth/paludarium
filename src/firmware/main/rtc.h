// The second I²C bus and the clock DS3231 on the hardware (FW-S26, FW-S28).
// The logic is in components/logic (logic/rtc.h).
#pragma once

#include <cstdint>

#include "logic/local_time.h"

namespace rtc {

// Sets up the second bus, reads the DS3231 once and decides whether the time
// is valid and whether the reminder to replace the coin cell comes (FW-S28).
// Writes what it found to the console (README, "Output on the serial
// console"). In the normal firmware it then reads the console command
// "coin_cell_replaced", which stands in for the entry of the web app (WA-E02)
// until M7. Switches nothing and does not touch the first bus.
void start();

// FW-O13: called by net.cpp after every time from the network (SNTP), which
// has set the system time. Waits for the next full second, sets the DS3231
// with it in UTC, clears its oscillator-stop flag and makes the time valid
// (logic::rtc::take_network_time). Writes "rtc network_time". Not from an
// interrupt or the task of lwIP: it waits up to 1 s and uses the bus.
void network_time();

// FW-S04, E255: the time now in UTC, whole seconds, only while it is valid
// (FW-S28): from the DS3231 at the start or from the last time from the
// network, carried on with the time since the start. False otherwise, and
// before start(). Any task may ask.
bool now_utc(std::int64_t& seconds);

// E255 (1): reads the DS3231 and carries the valid time on from it, so that
// the crystal of the ESP32 does not drift away from it without a network.
// Keeps the last anchor when the DS3231 gives no usable time. Not before
// start(), not from an interrupt: it uses the bus (up to approx. 20 ms per
// transfer).
void refresh_from_ds3231();

// FW-O13: the time zone of the plan, from CONFIG_PAL_TIME_ZONE. False when it
// cannot be read (no local time then, E9), and before start().
bool zone(logic::local_time::TimeZone& out);

}  // namespace rtc
