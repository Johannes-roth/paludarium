// Updates over Wi-Fi with automatic rollback on the hardware (FW-S23, E253,
// FW-S08): the state of the running firmware, the mark "valid" and the
// receiver of a new firmware. What counts for the mark is in logic/update.h,
// when the receiver runs and which file it takes in logic/update_receiver.h.
#include "update.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "esp_app_desc.h"
#include "esp_app_format.h"
#include "esp_bootloader_desc.h"
#include "esp_http_server.h"
#include "esp_ota_ops.h"
#include "esp_secure_boot.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logic/console_line.h"
#include "logic/update.h"
#include "logic/update_receiver.h"
#include "sdkconfig.h"

namespace update {

namespace {

// The firmware that runs, for logic::update::may_mark_valid.
constexpr logic::update::FirmwareMode kMode =
#if defined(CONFIG_PAL_DISPLAY_TEST)
    logic::update::FirmwareMode::kDisplayTest;
#elif defined(CONFIG_PAL_MCP23017_TEST)
    logic::update::FirmwareMode::kMcp23017Test;
#elif defined(CONFIG_PAL_UPDATE_TEST_HANG) || defined(CONFIG_PAL_UPDATE_TEST_PULSE_1MS)
    logic::update::FirmwareMode::kUpdateTest;
#else
    logic::update::FirmwareMode::kNormal;
#endif

std::uint64_t uptime_ms() {
  return static_cast<std::uint64_t>(esp_timer_get_time() / 1000);
}

void print_line(logic::ConsoleLine& line) { std::printf("%s\n", line.c_str()); }

// FW-S23: used only by the task of the loop after check_at_start().
logic::update::Validation g_validation(false);
// The firmware still waits for its check: no new update until it is marked
// (the bootloader would refuse it too).
std::atomic<bool> g_pending{false};
// The bootloader left this firmware "new" after an update: it cannot roll
// back (FW-S23).
bool g_started_as_new = false;
TaskHandle_t g_mark_task = nullptr;

// Writes the mark into the flash (otadata), on the first core: the loop on
// the second only stalls for the write itself (FW-S08).
void mark_task(void*) {
  ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
  const bool ok = esp_ota_mark_app_valid_cancel_rollback() == ESP_OK;
  if (ok) g_pending = false;
  logic::ConsoleLine line(uptime_ms(), "update", "valid");
  line.add("ok", static_cast<std::int64_t>(ok))
      // The stack of this task (3072 bytes) is not measured otherwise.
      .add("stack_free", static_cast<std::int64_t>(uxTaskGetStackHighWaterMark(nullptr)));
  print_line(line);
  vTaskDelete(nullptr);
}

#if !defined(CONFIG_PAL_DISPLAY_TEST) && !defined(CONFIG_PAL_MCP23017_TEST)
#define PAL_UPDATE_RECEIVER 1

// The offsets of logic/update_receiver.h, against the headers of ESP-IDF.
static_assert(sizeof(esp_image_header_t) == logic::update::kImageHeaderBytes);
static_assert(sizeof(esp_image_segment_header_t) == logic::update::kSegmentHeaderBytes);
static_assert(offsetof(esp_app_desc_t, project_name) + logic::update::kAppDescOffset ==
              logic::update::kProjectNameOffset);
static_assert(sizeof(esp_app_desc_t::project_name) == logic::update::kProjectNameBytes);
static_assert(ESP_IMAGE_HEADER_MAGIC == logic::update::kImageMagic);
static_assert(ESP_APP_DESC_MAGIC_WORD == logic::update::kAppDescMagic);

// FW-S08: the firmware is written in pieces of one flash sector, each erased
// just before it (OTA_WITH_SEQUENTIAL_WRITES): the loop stalls only for one
// sector at a time, never for the whole partition.
constexpr std::size_t kPieceBytes = 4096;
static_assert(kPieceBytes >= logic::update::kImageStartBytes,
              "the first piece must hold the description of the app");
// How often a piece that times out on the network is tried again.
constexpr int kReceiveRetries = 5;
// Time for the answer to reach the computer before the restart.
constexpr std::uint32_t kRestartDelayMs = 500;

void print_refused(const char* reason) {
  logic::ConsoleLine line(uptime_ms(), "update", "refused");
  line.add("reason", reason)
      // The stack of the server task (6144 bytes) is not measured otherwise.
      .add("stack_free", static_cast<std::int64_t>(uxTaskGetStackHighWaterMark(nullptr)));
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

// Receives up to `want` bytes into the buffer; false when the computer
// stops sending.
bool receive(httpd_req_t* req, char* buffer, std::size_t want, std::size_t* got) {
  *got = 0;
  int retries = 0;
  while (*got < want) {
    const int n = httpd_req_recv(req, buffer + *got, want - *got);
    if (n == HTTPD_SOCK_ERR_TIMEOUT && ++retries <= kReceiveRetries) continue;
    if (n <= 0) return false;
    retries = 0;
    *got += static_cast<std::size_t>(n);
  }
  return true;
}

// One piece in RAM, not on the stack of the server task.
char g_piece[kPieceBytes];

esp_err_t on_update(httpd_req_t* req) {
  char key[logic::update::kMaxKeyLength + 1] = {};
  if (httpd_req_get_hdr_value_str(req, "X-Update-Key", key, sizeof key) != ESP_OK ||
      !logic::update::same_key(key, CONFIG_PAL_UPDATE_KEY)) {
    return refuse(req, "403 Forbidden", "key");
  }
  if (g_pending.load()) return refuse(req, "409 Conflict", "pending");
  const esp_partition_t* target = esp_ota_get_next_update_partition(nullptr);
  if (target == nullptr) return refuse(req, "500 Internal Server Error", "partition");
  const std::size_t size = req->content_len;
  if (size < logic::update::kImageStartBytes || size > target->size) {
    return refuse(req, "400 Bad Request", "size");
  }

  // E253: the first piece holds the description of the app. A file of
  // another project is refused before anything is erased.
  std::size_t got = 0;
  const std::size_t first = size < kPieceBytes ? size : kPieceBytes;
  if (!receive(req, g_piece, first, &got)) return refuse(req, "400 Bad Request", "receive");
  if (!logic::update::is_app_of_project(reinterpret_cast<const std::uint8_t*>(g_piece), got,
                                        esp_app_get_description()->project_name)) {
    return refuse(req, "400 Bad Request", "project");
  }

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
  while (true) {
    if (esp_ota_write(handle, g_piece, got) != ESP_OK) {
      esp_ota_abort(handle);
      return refuse(req, "500 Internal Server Error", "write");
    }
    remaining -= got;
    if (remaining == 0) break;
    if (!receive(req, g_piece, remaining < kPieceBytes ? remaining : kPieceBytes, &got)) {
      esp_ota_abort(handle);
      return refuse(req, "400 Bad Request", "receive");
    }
  }
  // esp_ota_end checks the image: its form, its SHA-256 and (E253,
  // CONFIG_SECURE_SIGNED_ON_UPDATE_NO_SECURE_BOOT) its signature against the
  // key of the running firmware. Anything else is not started.
  if (esp_ota_end(handle) != ESP_OK) return refuse(req, "400 Bad Request", "image");
  if (esp_ota_set_boot_partition(target) != ESP_OK) {
    return refuse(req, "500 Internal Server Error", "boot_partition");
  }
  {
    logic::ConsoleLine line(uptime_ms(), "update", "written");
    line.add("partition", target->label)
        .add("stack_free", static_cast<std::int64_t>(uxTaskGetStackHighWaterMark(nullptr)));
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

// E253: the running firmware carries a signature and ESP-IDF checks every
// update against its key. Without the check on update (settings from
// sdkconfig.local, #416) a signature alone would let any image through.
bool running_signed() {
#if defined(CONFIG_SECURE_SIGNED_APPS_RSA_SCHEME) && defined(CONFIG_SECURE_SIGNED_ON_UPDATE_NO_SECURE_BOOT)
  esp_image_sig_public_key_digests_t digests = {};
  return esp_secure_boot_get_signature_blocks_for_running_app(false, &digests) == ESP_OK &&
         digests.num_digests > 0;
#else
  return false;
#endif
}

#endif

}  // namespace

bool check_at_start() {
  const esp_partition_t* running = esp_ota_get_running_partition();
  esp_ota_img_states_t state = ESP_OTA_IMG_UNDEFINED;
  // Not found: flashed over USB, no entry in otadata: not pending.
  const bool known = running != nullptr && esp_ota_get_state_partition(running, &state) == ESP_OK;
  const bool pending = known && state == ESP_OTA_IMG_PENDING_VERIFY;
  // FW-S23: with rollback the bootloader turns "new" into "pending" before
  // it starts an update. Still "new": it cannot roll back.
  g_started_as_new = known && state == ESP_OTA_IMG_NEW;
  // A display test or MCP23017 test sent as an update never stays (E253):
  // it sends valid heartbeats, so the watchdog would not reset it. It marks
  // itself invalid at once, before the loop starts; the bootloader starts
  // the old firmware again. The heartbeat pauses only for the restart, the
  // enable holds for the approx. 3 s of WD-02.
  if (pending && !logic::update::may_mark_valid(kMode)) {
    logic::ConsoleLine line(uptime_ms(), "update", "rollback");
    line.add("reason", "test_firmware");
    print_line(line);
    esp_ota_mark_app_invalid_rollback_and_reboot();
    // Only when it failed: the firmware stays pending and is never marked.
  }
  g_validation = logic::update::Validation(pending && logic::update::may_mark_valid(kMode));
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
  return pending;
}

void after_cycle(const logic::control_loop::Cycle& cycle) {
  if (g_validation.after_cycle(cycle) && g_mark_task != nullptr) {
    xTaskNotifyGive(g_mark_task);
  }
}

void start_receiver() {
#ifdef PAL_UPDATE_RECEIVER
  logic::update::ReceiverSetup setup;
#ifdef CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE
  setup.rollback_built = true;
#endif
  setup.started_as_new = g_started_as_new;
  // FW-S23: the bootloader in the flash, not the one this firmware was built
  // with: after an app-flash over USB an old one without rollback may run.
  esp_bootloader_desc_t bootloader = {};
  if (esp_ota_get_bootloader_description(nullptr, &bootloader) == ESP_OK) {
    setup.bootloader_version = bootloader.version;
  }
  setup.key_length = std::strlen(CONFIG_PAL_UPDATE_KEY);
  setup.running_signed = running_signed();
  const logic::update::ReceiverOff off = logic::update::receiver_off(setup);
  logic::ConsoleLine line(uptime_ms(), "update", "receiver");
  line.add("bootloader", static_cast<std::int64_t>(setup.bootloader_version));
  if (off != logic::update::ReceiverOff::kNone) {
    line.add("ok", std::int64_t{0}).add("reason", logic::update::reason_word(off));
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
}

}  // namespace update
