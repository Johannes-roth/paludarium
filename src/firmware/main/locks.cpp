#include "locks.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "esp_timer.h"
#include "logic/console_line.h"
#include "nvs.h"
#include "nvs_flash.h"

namespace locks {

namespace {

constexpr const char* kNamespace = "locks";
constexpr const char* kKey = "bits";

bool open(nvs_handle_t& handle, nvs_open_mode_t mode) {
  // ESP_OK also when the NVS is open already. The loop starts before the
  // clock, which opens it too.
  if (nvs_flash_init() != ESP_OK) return false;
  return nvs_open(kNamespace, mode, &handle) == ESP_OK;
}

class NvsLockStore final : public logic::locks::Store {
 public:
  bool load(std::uint16_t& bits) override {
    // Without the namespace (never locked) nvs_open() fails: no lock.
    nvs_handle_t handle;
    if (!open(handle, NVS_READONLY)) return false;
    const bool found = nvs_get_u16(handle, kKey, &bits) == ESP_OK;
    nvs_close(handle);
    return found;
  }
  bool save(std::uint16_t bits) override {
    nvs_handle_t handle;
    if (!open(handle, NVS_READWRITE)) return false;
    const bool ok = nvs_set_u16(handle, kKey, bits) == ESP_OK && nvs_commit(handle) == ESP_OK;
    nvs_close(handle);
    return ok;
  }
};

NvsLockStore the_store;
// Set by the console task, taken by the task of the loop.
std::atomic<bool> reenable_requested{false};

}  // namespace

logic::locks::Store& store() { return the_store; }

bool command(const char* line) {
  if (std::strcmp(line, kReenableCommand) != 0) return false;
  reenable_requested.store(true);
  logic::ConsoleLine out(static_cast<std::uint64_t>(esp_timer_get_time()) / 1000, "lock",
                         "reenable_signal");
  std::printf("%s\n", out.c_str());
  return true;
}

bool take_reenable() { return reenable_requested.exchange(false); }

}  // namespace locks
