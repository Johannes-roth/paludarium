#include "restart_notice.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string_view>

#include "esp_core_dump.h"
#include "esp_flash.h"
#include "esp_ota_ops.h"
#include "esp_rom_crc.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logic/console_line.h"
#include "logic/restart_notice.h"
#include "nvs.h"
#include "rtc.h"

namespace restart_notice {

namespace {

namespace lr = logic::restart_notice;

// The namespace of restart_note.cpp, with keys of its own.
constexpr const char* kNamespace = "restart";
// FW-S21: the checksum of the last core dump that was reported.
constexpr const char* kReportedKey = "dump_crc";
// E255 (1): the last time stored (UTC, seconds).
constexpr const char* kTimeKey = "time";

std::uint64_t uptime_ms() { return static_cast<std::uint64_t>(esp_timer_get_time() / 1000); }

void print_line(logic::ConsoleLine& line) { std::printf("%s\n", line.c_str()); }

void print_failed(std::string_view event) {
  logic::ConsoleLine line(uptime_ms(), "restart", event);
  line.add("ok", std::int64_t{0});
  print_line(line);
}

lr::ResetKind reset_kind(esp_reset_reason_t reason) {
  switch (reason) {
    // FW-S21: a panic or a watchdog of the ESP32 itself. With FW-S18 a panic
    // halts, so these come only from a watchdog of the ESP32 or without the
    // ATtiny.
    case ESP_RST_PANIC:
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:
      return lr::ResetKind::kCrash;
    case ESP_RST_BROWNOUT:
      return lr::ResetKind::kBrownout;
    default:
      return lr::ResetKind::kOther;
  }
}

// FW-S18, FW-S21: a core dump in the flash whose image checks out, and the
// CRC-32 of the whole image as its checksum. The image ends with its own
// checksum, so two different core dumps give two different values.
bool core_dump(std::uint32_t& checksum) {
  if (esp_core_dump_image_check() != ESP_OK) return false;
  std::size_t address = 0;
  std::size_t size = 0;
  if (esp_core_dump_image_get(&address, &size) != ESP_OK || size == 0) return false;
  std::uint8_t buffer[256];
  std::uint32_t crc = 0;
  for (std::size_t offset = 0; offset < size; offset += sizeof buffer) {
    const std::size_t n = std::min(sizeof buffer, size - offset);
    if (esp_flash_read(nullptr, buffer, address + offset, n) != ESP_OK) return false;
    crc = esp_rom_crc32_le(crc, buffer, n);
  }
  checksum = crc;
  return true;
}

// E255 (3): the first start of a new firmware after an update, not yet
// marked as valid (FW-S23). Without the two app partitions of FW-S23 the
// state cannot be read: then no update.
bool new_firmware_pending() {
  const esp_partition_t* running = esp_ota_get_running_partition();
  esp_ota_img_states_t state = ESP_OTA_IMG_UNDEFINED;
  return running != nullptr && esp_ota_get_state_partition(running, &state) == ESP_OK &&
         state == ESP_OTA_IMG_PENDING_VERIFY;
}

const char* reason_text(lr::Reason reason) {
  switch (reason) {
    case lr::Reason::kCrash: return "crash";
    case lr::Reason::kI2cError: return "i2c_error";
    case lr::Reason::kBrownout: return "brownout";
    case lr::Reason::kPowerOutageOrWatchdog: break;
  }
  return "power_outage_or_watchdog";
}

void print_notice(const lr::Notice& notice) {
  logic::ConsoleLine line(uptime_ms(), "restart", "notice");
  line.add("reason", reason_text(notice.reason));
  // FW-S04: approx., up to approx. 1 min too long (E255). Without one "-".
  if (notice.has_downtime) {
    line.add("downtime_s", notice.downtime_s);
  } else {
    line.add("downtime_s", "-");
  }
  if (notice.from_core_dump) {
    // FW-S21: the reason from the core dump, cut to what fits on the line.
    char cause[64] = {};
    if (esp_core_dump_get_panic_reason(cause, sizeof cause) == ESP_OK) {
      line.add("cause", cause);
    } else {
      line.add("cause", "-");
    }
  }
  print_line(line);
}

bool store_time(std::int64_t utc_s) {
  nvs_handle_t handle;
  if (nvs_open(kNamespace, NVS_READWRITE, &handle) != ESP_OK) return false;
  const bool ok = nvs_set_i64(handle, kTimeKey, utc_s) == ESP_OK && nvs_commit(handle) == ESP_OK;
  nvs_close(handle);
  return ok;
}

// E255 (1): approx. every minute while the time is valid. A line only when a
// store fails or works again, so that the console stays quiet.
// The result of the store at the start, set before the task starts, so that
// the first store that works after a failed one writes "ok=1".
bool g_start_ok = true;

void store_task(void*) {
  bool ok = g_start_ok;
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(lr::kStoreIntervalS * 1000));
    // The time from the DS3231, not from the crystal of the ESP32, which
    // drifts without a network (E255 (1)).
    rtc::refresh_from_ds3231();
    std::int64_t now = 0;
    if (!rtc::now_utc(now)) continue;
    const bool stored = store_time(now);
    if (stored != ok) {
      logic::ConsoleLine line(uptime_ms(), "restart", "time_store");
      line.add("ok", static_cast<std::int64_t>(stored));
      print_line(line);
    }
    ok = stored;
  }
}

}  // namespace

void start(bool i2c_note, bool full_test_note) {
  lr::Start found;
  found.reset = reset_kind(esp_reset_reason());
  found.i2c_note = i2c_note;
  // E255 (3): an update (FW-S23) or the full self-test (FW-S15).
  found.planned = full_test_note || new_firmware_pending();
  found.core_dump = core_dump(found.core_dump_checksum);

  // A NVS that cannot be opened: nothing reported and no time stored (E9).
  nvs_handle_t handle;
  const bool nvs = nvs_open(kNamespace, NVS_READWRITE, &handle) == ESP_OK;
  if (nvs) {
    found.reported = nvs_get_u32(handle, kReportedKey, &found.reported_checksum) == ESP_OK;
    found.stored = nvs_get_i64(handle, kTimeKey, &found.stored_utc_s) == ESP_OK;
  }
  found.time_valid = rtc::now_utc(found.now_utc_s);

  const lr::Notice notice = lr::decide(found);
  if (notice.give) print_notice(notice);

  // FW-S21: only after the notice is given. The core dump stays in the flash.
  if (notice.give && notice.mark_reported) {
    const bool marked = nvs && nvs_set_u32(handle, kReportedKey, notice.checksum_to_mark) == ESP_OK &&
                        nvs_commit(handle) == ESP_OK;
    if (!marked) print_failed("reported");
  }
  // E255 (1): a start without a valid time deletes the stored one.
  if (notice.delete_stored) {
    const bool deleted = nvs && nvs_erase_key(handle, kTimeKey) == ESP_OK &&
                         nvs_commit(handle) == ESP_OK;
    if (!deleted) print_failed("time_delete");
  }
  if (nvs) nvs_close(handle);

  // E255 (1): once now, so that a restart within the next minute counts from
  // here, then approx. every minute.
  g_start_ok = !found.time_valid || store_time(found.now_utc_s);
  if (!g_start_ok) print_failed("time_store_start");
  // Lowest priority above idle, as the line of the found.
  if (xTaskCreate(store_task, "time_store", 3072, nullptr, 1, nullptr) != pdPASS) {
    print_failed("task");
  }
}

}  // namespace restart_notice
