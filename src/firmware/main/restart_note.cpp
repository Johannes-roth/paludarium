#include "restart_note.h"

#include <cstdint>

#include "nvs.h"
#include "nvs_flash.h"

namespace restart_note {

namespace {

constexpr const char* kNamespace = "restart";
constexpr const char* kKey = "reason";
// FW-S21: the reason "I²C error" of a restart that FW-S25 triggers.
constexpr std::uint8_t kI2cError = 1;

bool open(nvs_handle_t& handle) {
  // ESP_OK also when the NVS is open already (e.g. in the display test).
  if (nvs_flash_init() != ESP_OK) return false;
  return nvs_open(kNamespace, NVS_READWRITE, &handle) == ESP_OK;
}

class NvsRestartNote final : public logic::mcp23017::RestartNote {
 public:
  bool write() override {
    nvs_handle_t handle;
    if (!open(handle)) return false;
    const bool ok = nvs_set_u8(handle, kKey, kI2cError) == ESP_OK && nvs_commit(handle) == ESP_OK;
    nvs_close(handle);
    return ok;
  }
};

NvsRestartNote the_note;

}  // namespace

bool take() {
  nvs_handle_t handle;
  if (!open(handle)) return false;
  std::uint8_t reason = 0;
  const bool found = nvs_get_u8(handle, kKey, &reason) == ESP_OK;
  if (found) {
    nvs_erase_key(handle, kKey);
    nvs_commit(handle);
  }
  nvs_close(handle);
  return found && reason == kI2cError;
}

logic::mcp23017::RestartNote& note() { return the_note; }

}  // namespace restart_note
