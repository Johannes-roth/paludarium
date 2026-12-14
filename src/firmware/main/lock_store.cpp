#include "lock_store.h"

#include <cstddef>
#include <cstdint>

#include "nvs.h"
#include "nvs_flash.h"

namespace lock_store {

namespace {

constexpr const char* kNamespace = "locks";
constexpr const char* kKey = "state";

bool open(nvs_handle_t& handle) {
  // ESP_OK also when the NVS is open already.
  if (nvs_flash_init() != ESP_OK) return false;
  return nvs_open(kNamespace, NVS_READWRITE, &handle) == ESP_OK;
}

class NvsLockStore final : public logic::locks::Store {
 public:
  Read read(logic::locks::Stored& out) override {
    nvs_handle_t handle;
    // E268 (4): a NVS that cannot be opened cannot be read.
    if (!open(handle)) return Read::kUnreadable;
    logic::locks::Encoded block{};
    std::size_t size = block.size();
    const esp_err_t got = nvs_get_blob(handle, kKey, block.data(), &size);
    nvs_close(handle);
    if (got == ESP_ERR_NVS_NOT_FOUND) return Read::kEmpty;
    if (got != ESP_OK) return Read::kUnreadable;  // also a block of another size
    const auto decoded = logic::locks::decode(block.data(), size);
    if (!decoded) return Read::kUnreadable;
    out = *decoded;
    return Read::kOk;
  }

  bool write(const logic::locks::Stored& stored) override {
    nvs_handle_t handle;
    if (!open(handle)) return false;
    const logic::locks::Encoded block = logic::locks::encode(stored);
    const bool ok = nvs_set_blob(handle, kKey, block.data(), block.size()) == ESP_OK &&
                    nvs_commit(handle) == ESP_OK;
    nvs_close(handle);
    return ok;
  }
};

NvsLockStore the_store;

}  // namespace

logic::locks::Store& store() { return the_store; }

}  // namespace lock_store
