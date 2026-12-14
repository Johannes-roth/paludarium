#include "logic/locks.h"

namespace logic::locks {

std::uint16_t Locks::start() {
  // FW-S57: every stored lock holds again, also bits this firmware does not
  // know yet (a later firmware may have set them): they stay as they are.
  std::uint16_t stored = 0;
  if (store_.load(stored)) bits_ = static_cast<std::uint16_t>(bits_ | stored);
  return bits_;
}

void Locks::lock(std::uint16_t bits) {
  const std::uint16_t before = bits_;
  bits_ = static_cast<std::uint16_t>(bits_ | bits);
  if (bits_ != before) pending_ = true;
}

std::optional<bool> Locks::save_pending() {
  if (!pending_) return std::nullopt;
  pending_ = false;
  return store_.save(bits_);
}

Reenabled Locks::reenable() {
  Reenabled r;
  r.lifted = static_cast<std::uint16_t>(bits_ & kReenableOnDeviceOrWebApp);
  if (r.lifted == 0) return r;
  bits_ = static_cast<std::uint16_t>(bits_ & ~kReenableOnDeviceOrWebApp);
  // Stored at once: a lock set and not yet stored is lifted with it.
  pending_ = false;
  r.save_ok = store_.save(bits_);
  return r;
}

}  // namespace logic::locks
