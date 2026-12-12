// Wi-Fi and SNTP on the hardware (FW-O13, FW-S07). What a time from the
// network does to the DS3231 is in rtc.cpp and logic/rtc.h.
#include "net.h"

#include <cstdint>
#include <cstdio>
#include <cstring>

#include "control_loop.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_netif_sntp.h"
#include "esp_sntp.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logic/console_line.h"
#include "rtc.h"
#include "sdkconfig.h"

// FW-O13: the time from the network at least once per day. ESP-IDF asks the
// server again after this interval (starting value 1 h).
static_assert(CONFIG_LWIP_SNTP_UPDATE_DELAY <= 24ULL * 3600 * 1000,
              "FW-O13: SNTP must update the time at least once per day");

namespace net {

namespace {

#if !defined(CONFIG_PAL_DISPLAY_TEST) && !defined(CONFIG_PAL_MCP23017_TEST)

// FW-S07: how long the task waits for the first heartbeat. It comes within
// approx. 1.5 s or not at all (no MCP23017, no output on GPIO16): Wi-Fi then
// starts all the same, it does not stand in the way of the loop.
constexpr std::uint64_t kHeartbeatWaitMs = 3000;
constexpr std::uint32_t kPollMs = 10;

TaskHandle_t g_task = nullptr;
bool g_connected = false;  // only in the event task

std::uint64_t uptime_ms() {
  return static_cast<std::uint64_t>(esp_timer_get_time() / 1000);
}

void print_line(logic::ConsoleLine& line) { std::printf("%s\n", line.c_str()); }

// Runs in the task of the SNTP client (lwIP): the system time is already set.
// The DS3231 is set in the task of this file, not here.
void on_time(struct timeval*) {
  if (g_task != nullptr) xTaskNotifyGive(g_task);
}

void on_event(void*, esp_event_base_t base, int32_t id, void* data) {
  if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
    esp_wifi_connect();
  } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
    // One line per lost connection, not one per failed attempt.
    if (g_connected) {
      const auto* event = static_cast<wifi_event_sta_disconnected_t*>(data);
      logic::ConsoleLine line(uptime_ms(), "wifi", "disconnected");
      line.add("reason", static_cast<std::int64_t>(event->reason));
      print_line(line);
    }
    g_connected = false;
    esp_wifi_connect();
  } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
    g_connected = true;
    logic::ConsoleLine line(uptime_ms(), "wifi", "connected");
    print_line(line);
    // FW-O13: the time at every connection. Starting the client anew asks
    // the server at once (after the start delay of lwIP, at most 5 s).
    esp_netif_sntp_start();
  }
}

bool start_wifi() {
  if (esp_netif_init() != ESP_OK) return false;
  if (esp_event_loop_create_default() != ESP_OK) return false;
  if (esp_netif_create_default_wifi_sta() == nullptr) return false;
  wifi_init_config_t init = WIFI_INIT_CONFIG_DEFAULT();
  if (esp_wifi_init(&init) != ESP_OK) return false;
  if (esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_event, nullptr) != ESP_OK ||
      esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, on_event, nullptr) != ESP_OK) {
    return false;
  }
  // FW-O13: the client starts only with a connection (on_event).
  esp_sntp_config_t sntp = ESP_NETIF_SNTP_DEFAULT_CONFIG(CONFIG_PAL_NTP_SERVER);
  sntp.start = false;
  sntp.wait_for_sync = false;
  sntp.sync_cb = on_time;
  if (esp_netif_sntp_init(&sntp) != ESP_OK) return false;
  wifi_config_t config = {};
  std::strncpy(reinterpret_cast<char*>(config.sta.ssid), CONFIG_PAL_WIFI_SSID,
               sizeof(config.sta.ssid));
  std::strncpy(reinterpret_cast<char*>(config.sta.password), CONFIG_PAL_WIFI_PASSWORD,
               sizeof(config.sta.password));
  return esp_wifi_set_mode(WIFI_MODE_STA) == ESP_OK &&
         esp_wifi_set_config(WIFI_IF_STA, &config) == ESP_OK && esp_wifi_start() == ESP_OK;
}

void net_task(void*) {
  const std::uint64_t since = uptime_ms();
  while (!control_loop::first_heartbeat_sent() && uptime_ms() - since < kHeartbeatWaitMs) {
    vTaskDelay(pdMS_TO_TICKS(kPollMs));
  }
  const bool heartbeat = control_loop::first_heartbeat_sent();
  const bool ok = start_wifi();
  logic::ConsoleLine line(uptime_ms(), "wifi", "start");
  line.add("ok", static_cast<std::int64_t>(ok)).add("heartbeat", static_cast<std::int64_t>(heartbeat));
  print_line(line);
  for (;;) {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    rtc::network_time();
  }
}

#endif

}  // namespace

void start() {
#if !defined(CONFIG_PAL_DISPLAY_TEST) && !defined(CONFIG_PAL_MCP23017_TEST)
  if (std::strlen(CONFIG_PAL_WIFI_SSID) == 0) {
    logic::ConsoleLine line(uptime_ms(), "wifi", "off");
    print_line(line);
    return;
  }
  // Low priority on the first core: the loop runs on the second (FW-S08).
  // The stack holds the line, the set-up of Wi-Fi and rtc::network_time().
  if (xTaskCreatePinnedToCore(net_task, "net", 4096, nullptr, 2, &g_task, 0) != pdPASS) {
    logic::ConsoleLine line(uptime_ms(), "wifi", "start");
    line.add("ok", std::int64_t{0}).add("heartbeat", std::int64_t{0});
    print_line(line);
  }
#endif
}

}  // namespace net
