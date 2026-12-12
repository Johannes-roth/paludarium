// Wi-Fi and the time from the network (FW-O13) on the hardware.
#pragma once

namespace net {

// Normal firmware only. Starts a task that waits for the first heartbeat
// (FW-S07: the control loop and its heartbeat come before Wi-Fi; without a
// heartbeat no Wi-Fi), then connects to the Wi-Fi of sdkconfig.local and
// takes the time by SNTP at every connection and then every hour (CONFIG_LWIP_SNTP_UPDATE_DELAY, at
// least once per day). Each time from the network goes to rtc::network_time().
// Without a Wi-Fi name it writes "wifi off" and does nothing. Nothing that
// protects the animals waits for it (rule 1).
void start();

}  // namespace net
