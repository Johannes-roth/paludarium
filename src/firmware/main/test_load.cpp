// Load as Matter brings it, for the display test (#261). esp-matter comes
// with the connection to Apple Home (E221); until then this test brings the
// same kinds of load: the radio busy with Wi-Fi and BLE at once, and flash
// writes, during which the cache of the ESP32 is off.

#include "test_load.h"

#include "sdkconfig.h"

#ifdef CONFIG_PAL_DISPLAY_TEST

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "esp_bt.h"
#include "esp_event.h"
#include "esp_heap_caps.h"
#include "esp_netif.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logic/console_line.h"
#include "lwip/sockets.h"
#include "nvs.h"
#include "nvs_flash.h"

namespace test_load {

namespace {

std::atomic<std::uint32_t> udp_sent{0};
std::atomic<std::uint32_t> nvs_writes{0};
std::atomic<std::uint32_t> ble_events{0};
std::atomic<std::uint32_t> gateway{0};  // IPv4 of the gateway, 0 = no IP yet
bool started = false;

std::uint64_t uptime_ms() { return static_cast<std::uint64_t>(esp_timer_get_time() / 1000); }

void print_line(logic::ConsoleLine& line) { std::printf("%s\n", line.c_str()); }

void print_event(const char* event, const char* key, std::int64_t value) {
  logic::ConsoleLine line(uptime_ms(), "load", event);
  line.add(key, value);
  print_line(line);
}

// --- NVS: one write with commit per second --------------------------------

void nvs_task(void*) {
  nvs_handle_t handle;
  if (nvs_open("disptest", NVS_READWRITE, &handle) != ESP_OK) {
    print_event("nvs", "ok", 0);
    vTaskDelete(nullptr);
    return;
  }
  for (;;) {
    const std::uint32_t n = nvs_writes.load() + 1;
    if (nvs_set_u32(handle, "count", n) == ESP_OK && nvs_commit(handle) == ESP_OK) nvs_writes = n;
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

// --- Wi-Fi: connect, then UDP packets to the gateway ----------------------

void on_wifi_event(void*, esp_event_base_t base, int32_t id, void* data) {
  if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
    esp_wifi_connect();
  } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
    gateway = 0;
    print_event("wifi", "connected", 0);
    esp_wifi_connect();
  } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
    const auto* got = static_cast<ip_event_got_ip_t*>(data);
    gateway = got->ip_info.gw.addr;
    print_event("wifi", "connected", 1);
  }
}

// About 1.1 Mbit/s to the discard port of the gateway: much more than
// Matter sends, so that the radio is busy all the time.
void udp_task(void*) {
  static char payload[1400];
  std::memset(payload, 0x55, sizeof(payload));
  int sock = -1;
  for (;;) {
    const std::uint32_t gw = gateway.load();
    if (gw == 0) {
      vTaskDelay(pdMS_TO_TICKS(200));
      continue;
    }
    if (sock < 0) sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock >= 0) {
      sockaddr_in to = {};
      to.sin_family = AF_INET;
      to.sin_port = htons(9);
      to.sin_addr.s_addr = gw;
      if (sendto(sock, payload, sizeof(payload), 0, reinterpret_cast<sockaddr*>(&to), sizeof(to)) > 0)
        ++udp_sent;
    }
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

void start_wifi() {
  if (std::strlen(CONFIG_PAL_TEST_WIFI_SSID) == 0) {
    print_event("wifi", "configured", 0);
    return;
  }
  esp_netif_init();
  esp_event_loop_create_default();
  esp_netif_create_default_wifi_sta();
  wifi_init_config_t init = WIFI_INIT_CONFIG_DEFAULT();
  if (esp_wifi_init(&init) != ESP_OK) {
    print_event("wifi", "ok", 0);
    return;
  }
  esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_wifi_event, nullptr);
  esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, on_wifi_event, nullptr);
  wifi_config_t config = {};
  std::strncpy(reinterpret_cast<char*>(config.sta.ssid), CONFIG_PAL_TEST_WIFI_SSID,
               sizeof(config.sta.ssid) - 1);
  std::strncpy(reinterpret_cast<char*>(config.sta.password), CONFIG_PAL_TEST_WIFI_PASSWORD,
               sizeof(config.sta.password) - 1);
  esp_wifi_set_mode(WIFI_MODE_STA);
  esp_wifi_set_config(WIFI_IF_STA, &config);
  esp_wifi_start();
  xTaskCreate(udp_task, "load_udp", 4096, nullptr, 5, nullptr);
}

// --- BLE: advertising every 20 ms and scanning, over raw HCI --------------

void ble_ready() {}

int ble_received(std::uint8_t*, std::uint16_t) {
  ++ble_events;
  return 0;
}

esp_vhci_host_callback_t ble_callbacks = {ble_ready, ble_received};

void ble_send(const std::uint8_t* packet, std::uint16_t size) {
  for (int i = 0; i < 100 && !esp_vhci_host_check_send_available(); ++i) vTaskDelay(pdMS_TO_TICKS(10));
  esp_vhci_host_send_packet(const_cast<std::uint8_t*>(packet), size);
  vTaskDelay(pdMS_TO_TICKS(50));
}

void start_ble() {
  esp_bt_controller_config_t config = BT_CONTROLLER_INIT_CONFIG_DEFAULT();
  if (esp_bt_controller_init(&config) != ESP_OK || esp_bt_controller_enable(ESP_BT_MODE_BLE) != ESP_OK) {
    print_event("ble", "ok", 0);
    return;
  }
  esp_vhci_host_register_callback(&ble_callbacks);
  // HCI command packets: 0x01, opcode (little endian), length, parameters.
  static const std::uint8_t reset[] = {0x01, 0x03, 0x0C, 0x00};
  // LE Set Advertising Parameters: every 20 ms (the shortest Matter uses
  // while it waits for commissioning), connectable (ADV_IND, the type that
  // allows 20 ms), public address, all three channels.
  static const std::uint8_t adv_params[] = {0x01, 0x06, 0x20, 0x0F, 0x20, 0x00, 0x20, 0x00, 0x00, 0x00,
                                            0x00, 0, 0, 0, 0, 0, 0, 0x07, 0x00};
  // LE Set Advertising Data: flags and the name "PAL-TEST".
  static const std::uint8_t adv_data[] = {0x01, 0x08, 0x20, 0x20, 13,  0x02, 0x01, 0x06, 0x09, 0x09,
                                          'P',  'A',  'L',  '-',  'T', 'E',  'S',  'T',  0,    0,
                                          0,    0,    0,    0,    0,   0,    0,    0,    0,    0,
                                          0,    0,    0,    0,    0,   0};
  static const std::uint8_t adv_enable[] = {0x01, 0x0A, 0x20, 0x01, 0x01};
  // LE Set Scan Parameters: passive, interval 50 ms, window 30 ms.
  static const std::uint8_t scan_params[] = {0x01, 0x0B, 0x20, 0x07, 0x00, 0x50, 0x00, 0x30, 0x00, 0x00, 0x00};
  static const std::uint8_t scan_enable[] = {0x01, 0x0C, 0x20, 0x02, 0x01, 0x00};
  ble_send(reset, sizeof(reset));
  ble_send(adv_params, sizeof(adv_params));
  ble_send(adv_data, sizeof(adv_data));
  ble_send(adv_enable, sizeof(adv_enable));
  ble_send(scan_params, sizeof(scan_params));
  ble_send(scan_enable, sizeof(scan_enable));
  print_event("ble", "ok", 1);
}

}  // namespace

void start() {
  if (started) return;
  started = true;
  // A full or old NVS is not erased: on a device it holds the settings. The
  // test then runs without the NVS load and says so.
  const esp_err_t err = nvs_flash_init();
  if (err == ESP_OK) {
    xTaskCreate(nvs_task, "load_nvs", 3072, nullptr, 5, nullptr);
  } else {
    print_event("nvs", "ok", 0);
  }
  start_wifi();
  start_ble();
}

void report() {
  logic::ConsoleLine line(uptime_ms(), "load", "stats");
  line.add("started", static_cast<std::int64_t>(started))
      .add("wifi", static_cast<std::int64_t>(gateway.load() != 0))
      .add("udp_sent", static_cast<std::int64_t>(udp_sent.load()))
      .add("ble_events", static_cast<std::int64_t>(ble_events.load()))
      .add("nvs_writes", static_cast<std::int64_t>(nvs_writes.load()));
  print_line(line);

  // #309: the margin of the internal RAM next to the DMA buffer of the
  // matrix, for the Matter step (#264). min: the lowest since the start;
  // block: a large request of Matter can fail with enough free in sum.
  logic::ConsoleLine heap(uptime_ms(), "load", "heap");
  heap.add("free_bytes", static_cast<std::int64_t>(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)))
      .add("min_bytes",
           static_cast<std::int64_t>(heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL)))
      .add("block_bytes",
           static_cast<std::int64_t>(heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL)));
  print_line(heap);
}

}  // namespace test_load

#else  // CONFIG_PAL_DISPLAY_TEST

namespace test_load {
void start() {}
void report() {}
}  // namespace test_load

#endif  // CONFIG_PAL_DISPLAY_TEST
