#include "full_self_test_note.h"

#include <cstdint>

#include "nvs.h"
#include "nvs_flash.h"

namespace full_self_test_note {

namespace {

using logic::full_self_test::Result;

// The namespace of restart_note.cpp, with a key of its own.
constexpr const char* kNamespace = "restart";
constexpr const char* kKey = "full_test";

// The values in the NVS. Fixed numbers, so that a later firmware reads them
// the same way.
constexpr std::uint8_t kNone = 0;
constexpr std::uint8_t kNotEnabled = 1;
constexpr std::uint8_t kEnabled = 2;
constexpr std::uint8_t kNotRead = 3;

std::uint8_t value_of(Result result) {
  switch (result) {
    case Result::kNotEnabled: return kNotEnabled;
    case Result::kEnabled: return kEnabled;
    case Result::kNotRead: return kNotRead;
    case Result::kNone: break;
  }
  return kNone;
}

Result result_of(std::uint8_t value) {
  switch (value) {
    case kNotEnabled: return Result::kNotEnabled;
    case kEnabled: return Result::kEnabled;
    case kNotRead: return Result::kNotRead;
    default: return Result::kNone;  // E9: an unknown value is no result
  }
}

bool open(nvs_handle_t& handle) {
  // ESP_OK also when the NVS is open already.
  if (nvs_flash_init() != ESP_OK) return false;
  return nvs_open(kNamespace, NVS_READWRITE, &handle) == ESP_OK;
}

class NvsNote final : public logic::full_self_test::Note {
 public:
  bool write(Result result) override {
    nvs_handle_t handle;
    if (!open(handle)) return false;
    const bool ok =
        nvs_set_u8(handle, kKey, value_of(result)) == ESP_OK && nvs_commit(handle) == ESP_OK;
    nvs_close(handle);
    return ok;
  }

  bool erase() override {
    nvs_handle_t handle;
    if (!open(handle)) return false;
    const esp_err_t erased = nvs_erase_key(handle, kKey);
    // A note that is not there is deleted already.
    const bool ok = (erased == ESP_OK || erased == ESP_ERR_NVS_NOT_FOUND) &&
                    nvs_commit(handle) == ESP_OK;
    nvs_close(handle);
    return ok;
  }
};

NvsNote the_note;

}  // namespace

std::optional<Result> take() {
  nvs_handle_t handle;
  if (!open(handle)) return std::nullopt;
  std::uint8_t value = 0;
  const bool found = nvs_get_u8(handle, kKey, &value) == ESP_OK;
  if (found) {
    nvs_erase_key(handle, kKey);
    nvs_commit(handle);
  }
  nvs_close(handle);
  if (!found) return std::nullopt;
  return result_of(value);
}

logic::full_self_test::Note& note() { return the_note; }

}  // namespace full_self_test_note
