// Updates with automatic rollback on the hardware (FW-S23): the state of the
// running firmware and the mark "valid". What counts for the mark is in
// logic/update.h. The receiver of updates over Wi-Fi follows with #347.
#include "update.h"

#include <cstdint>
#include <cstdio>

#include "esp_ota_ops.h"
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
TaskHandle_t g_mark_task = nullptr;

// Writes the mark into the flash (otadata), on the first core: the loop on
// the second only stalls for the write itself (FW-S08).
void mark_task(void*) {
  ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
  const bool ok = esp_ota_mark_app_valid_cancel_rollback() == ESP_OK;
  logic::ConsoleLine line(uptime_ms(), "update", "valid");
  line.add("ok", static_cast<std::int64_t>(ok));
  print_line(line);
  vTaskDelete(nullptr);
}

}  // namespace

void check_at_start() {
  const esp_partition_t* running = esp_ota_get_running_partition();
  esp_ota_img_states_t state = ESP_OTA_IMG_UNDEFINED;
  // Not found: flashed over USB, no entry in otadata: not pending.
  const bool pending = running != nullptr &&
                       esp_ota_get_state_partition(running, &state) == ESP_OK &&
                       state == ESP_OTA_IMG_PENDING_VERIFY;
  g_validation = logic::update::Validation(pending);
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

}  // namespace update
