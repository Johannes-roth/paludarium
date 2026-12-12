// Updates over Wi-Fi with automatic rollback on the hardware (FW-S23,
// FW-S08): the state of the running firmware, the mark "valid" and the
// receiver of a new firmware. What counts for the mark is in logic/update.h.
#include "update.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "esp_http_server.h"
#include "esp_ota_ops.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logic/console_line.h"
#include "logic/update.h"
#include "sdkconfig.h"

namespace update {

namespace {

std::uint64_t uptime_ms() {
  return static_cast<std::uint64_t>(esp_timer_get_time() / 1000);
}

void print_line(logic::ConsoleLine& line) { std::printf("%s\n", line.c_str()); }

// FW-S23: used only by the task of the loop after check_at_start().
logic::update::Validation g_validation(false);
// The firmware still waits for its check: no new update until it is marked
// (the bootloader would refuse it too).
std::atomic<bool> g_pending{false};
TaskHandle_t g_mark_task = nullptr;

// Writes the mark into the flash (otadata), on the first core: the loop on
// the second only stalls for the write itself (FW-S08).
void mark_task(void*) {
  ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
  const bool ok = esp_ota_mark_app_valid_cancel_rollback() == ESP_OK;
  if (ok) g_pending = false;
  logic::ConsoleLine line(uptime_ms(), "update", "valid");
  line.add("ok", static_cast<std::int64_t>(ok));
  print_line(line);
  vTaskDelete(nullptr);
}

// The receiver only in the normal firmware and only with a bootloader that
// can roll back (FW-S23: never an update without the way back).
#if !defined(CONFIG_PAL_DISPLAY_TEST) && !defined(CONFIG_PAL_MCP23017_TEST) && \
    defined(CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE)
#define PAL_UPDATE_RECEIVER 1

// The key of the receiver, from sdkconfig.local. A shorter one is refused:
// anyone in the Wi-Fi could try keys.
constexpr std::size_t kMinKeyLength = 16;
constexpr std::size_t kMaxKeyLength = 64;
// FW-S08: the firmware is written in pieces of one flash sector, each erased
// just before it (OTA_WITH_SEQUENTIAL_WRITES): the loop stalls only for one
// sector at a time, never for the whole partition.
constexpr std::size_t kPieceBytes = 4096;
// How often a piece that times out on the network is tried again.
constexpr int kReceiveRetries = 5;
// Time for the answer to reach the computer before the restart.
constexpr std::uint32_t kRestartDelayMs = 500;

// Compares the whole length, so that the time does not tell how much of a
// wrong key was right.
bool same_key(const char* given, const char* expected) {
  const std::size_t given_length = std::strlen(given);
  const std::size_t expected_length = std::strlen(expected);
  unsigned char difference = given_length == expected_length ? 0 : 1;
  for (std::size_t i = 0; i < expected_length; ++i) {
    const char g = i < given_length ? given[i] : 0;
    difference |= static_cast<unsigned char>(g ^ expected[i]);
  }
  return difference == 0;
}

void print_refused(const char* reason) {
  logic::ConsoleLine line(uptime_ms(), "update", "refused");
  line.add("reason", reason);
  print_line(line);
}

esp_err_t answer(httpd_req_t* req, const char* status, const char* text) {
  httpd_resp_set_status(req, status);
  httpd_resp_set_type(req, "text/plain");
  return httpd_resp_sendstr(req, text);
}

esp_err_t refuse(httpd_req_t* req, const char* status, const char* reason) {
  print_refused(reason);
  char text[48];
  std::snprintf(text, sizeof text, "refused: %s\n", reason);
  return answer(req, status, text);
}

// One piece in RAM, not on the stack of the server task.
char g_piece[kPieceBytes];

esp_err_t on_update(httpd_req_t* req) {
  char key[kMaxKeyLength + 1] = {};
  if (httpd_req_get_hdr_value_str(req, "X-Update-Key", key, sizeof key) != ESP_OK ||
      !same_key(key, CONFIG_PAL_UPDATE_KEY)) {
    return refuse(req, "403 Forbidden", "key");
  }
  if (g_pending.load()) return refuse(req, "409 Conflict", "pending");
  const esp_partition_t* target = esp_ota_get_next_update_partition(nullptr);
  if (target == nullptr) return refuse(req, "500 Internal Server Error", "partition");
  const std::size_t size = req->content_len;
  if (size == 0 || size > target->size) return refuse(req, "400 Bad Request", "size");

  esp_ota_handle_t handle = 0;
  if (esp_ota_begin(target, OTA_WITH_SEQUENTIAL_WRITES, &handle) != ESP_OK) {
    return refuse(req, "500 Internal Server Error", "begin");
  }
  {
    logic::ConsoleLine line(uptime_ms(), "update", "begin");
    line.add("partition", target->label).add("bytes", static_cast<std::int64_t>(size));
    print_line(line);
  }
  std::size_t remaining = size;
  int retries = 0;
  while (remaining > 0) {
    const int n = httpd_req_recv(req, g_piece, remaining < kPieceBytes ? remaining : kPieceBytes);
    if (n == HTTPD_SOCK_ERR_TIMEOUT && ++retries <= kReceiveRetries) continue;
    if (n <= 0) {
      esp_ota_abort(handle);
      return refuse(req, "400 Bad Request", "receive");
    }
    retries = 0;
    if (esp_ota_write(handle, g_piece, static_cast<std::size_t>(n)) != ESP_OK) {
      esp_ota_abort(handle);
      return refuse(req, "500 Internal Server Error", "write");
    }
    remaining -= static_cast<std::size_t>(n);
  }
  // esp_ota_end checks the image (its form and its SHA-256): a file that is
  // no firmware of this chip is not started.
  if (esp_ota_end(handle) != ESP_OK) return refuse(req, "400 Bad Request", "image");
  if (esp_ota_set_boot_partition(target) != ESP_OK) {
    return refuse(req, "500 Internal Server Error", "boot_partition");
  }
  {
    logic::ConsoleLine line(uptime_ms(), "update", "written");
    line.add("partition", target->label);
    print_line(line);
  }
  answer(req, "200 OK", "ok, restarting\n");
  // FW-S23: the new firmware starts as pending and marks itself only after
  // its check. The heartbeat pauses for the restart; the enable holds for
  // the approx. 3 s of WD-02, the first new heartbeat comes within
  // approx. 1.5 s (FW-S07).
  vTaskDelay(pdMS_TO_TICKS(kRestartDelayMs));
  esp_restart();
  return ESP_OK;
}

#endif

}  // namespace

void check_at_start() {
  const esp_partition_t* running = esp_ota_get_running_partition();
  esp_ota_img_states_t state = ESP_OTA_IMG_UNDEFINED;
  // Not found: flashed over USB, no entry in otadata: not pending.
  const bool pending = running != nullptr &&
                       esp_ota_get_state_partition(running, &state) == ESP_OK &&
                       state == ESP_OTA_IMG_PENDING_VERIFY;
  g_validation = logic::update::Validation(pending);
  g_pending = pending;
  bool mark_ok = true;
  if (pending) {
    // Low priority on the first core: the mark can wait for anything.
    mark_ok = xTaskCreatePinnedToCore(mark_task, "update_mark", 3072, nullptr, 2, &g_mark_task,
                                      0) == pdPASS;
  }
  logic::ConsoleLine line(uptime_ms(), "update", "start");
  line.add("partition", running != nullptr ? running->label : "-")
      .add("pending", static_cast<std::int64_t>(pending));
#ifdef CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE
  line.add("rollback", std::int64_t{1});
#else
  line.add("rollback", std::int64_t{0});
#endif
  // Without the task the firmware is never marked: at the next reset the
  // bootloader starts the old one again, the safe side.
  if (!mark_ok) line.add("mark_task", std::int64_t{0});
  print_line(line);
}

void after_cycle(const logic::control_loop::Cycle& cycle, std::uint64_t now_us) {
  if (g_validation.after_cycle(cycle, now_us) && g_mark_task != nullptr) {
    xTaskNotifyGive(g_mark_task);
  }
}

void start_receiver() {
#if !defined(CONFIG_PAL_DISPLAY_TEST) && !defined(CONFIG_PAL_MCP23017_TEST)
  logic::ConsoleLine line(uptime_ms(), "update", "receiver");
#ifndef PAL_UPDATE_RECEIVER
  // FW-S23: never an update without the way back.
  line.add("ok", std::int64_t{0}).add("reason", "no_rollback");
  print_line(line);
#else
  const std::size_t key_length = std::strlen(CONFIG_PAL_UPDATE_KEY);
  if (key_length == 0) {
    line.add("ok", std::int64_t{0}).add("reason", "no_key");
    print_line(line);
    return;
  }
  if (key_length < kMinKeyLength || key_length > kMaxKeyLength) {
    line.add("ok", std::int64_t{0}).add("reason", "key_length");
    print_line(line);
    return;
  }
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  // On the first core, below the loop on the second (FW-S08).
  config.core_id = 0;
  config.stack_size = 6144;
  httpd_handle_t server = nullptr;
  bool ok = httpd_start(&server, &config) == ESP_OK;
  if (ok) {
    httpd_uri_t uri = {};
    uri.uri = "/update";
    uri.method = HTTP_POST;
    uri.handler = on_update;
    ok = httpd_register_uri_handler(server, &uri) == ESP_OK;
  }
  line.add("ok", static_cast<std::int64_t>(ok));
  print_line(line);
#endif
#endif
}

}  // namespace update
