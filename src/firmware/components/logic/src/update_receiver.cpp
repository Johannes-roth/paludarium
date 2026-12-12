// The receiver of updates over Wi-Fi (FW-S23, E253), see update_receiver.h.
#include "logic/update_receiver.h"

namespace logic::update {

ReceiverOff receiver_off(const ReceiverSetup& setup) {
  // FW-S23: never an update without the way back.
  if (!setup.rollback_built) return ReceiverOff::kNoRollback;
  if (setup.started_as_new || setup.bootloader_version < kBootloaderVersionWithRollback) {
    return ReceiverOff::kBootloader;
  }
  // E253: the key, then the signature of the running firmware.
  if (setup.key_length == 0) return ReceiverOff::kNoKey;
  if (setup.key_length < kMinKeyLength || setup.key_length > kMaxKeyLength) {
    return ReceiverOff::kKeyLength;
  }
  if (!setup.running_signed) return ReceiverOff::kUnsigned;
  return ReceiverOff::kNone;
}

bool may_mark_valid(FirmwareMode mode) {
  return mode == FirmwareMode::kNormal || mode == FirmwareMode::kUpdateTest;
}

std::string_view reason_word(ReceiverOff reason) {
  switch (reason) {
    case ReceiverOff::kNone:
      return "none";
    case ReceiverOff::kNoRollback:
      return "no_rollback";
    case ReceiverOff::kBootloader:
      return "bootloader";
    case ReceiverOff::kNoKey:
      return "no_key";
    case ReceiverOff::kKeyLength:
      return "key_length";
    case ReceiverOff::kUnsigned:
      return "unsigned";
  }
  return "unknown";
}

bool same_key(std::string_view given, std::string_view expected) {
  if (expected.empty()) return false;
  unsigned char difference = given.size() == expected.size() ? 0 : 1;
  for (std::size_t i = 0; i < expected.size(); ++i) {
    const char g = i < given.size() ? given[i] : 0;
    difference |= static_cast<unsigned char>(g ^ expected[i]);
  }
  return difference == 0;
}

bool is_app_of_project(const std::uint8_t* start, std::size_t length, std::string_view project) {
  if (start == nullptr || length < kImageStartBytes) return false;
  if (start[0] != kImageMagic) return false;
  const std::uint8_t* desc = start + kAppDescOffset;
  // Little endian, as the ESP32-S3 writes it.
  const std::uint32_t magic = static_cast<std::uint32_t>(desc[0]) |
                              static_cast<std::uint32_t>(desc[1]) << 8 |
                              static_cast<std::uint32_t>(desc[2]) << 16 |
                              static_cast<std::uint32_t>(desc[3]) << 24;
  if (magic != kAppDescMagic) return false;
  if (project.empty() || project.size() >= kProjectNameBytes) return false;
  const char* name = reinterpret_cast<const char*>(start + kProjectNameOffset);
  for (std::size_t i = 0; i < project.size(); ++i) {
    if (name[i] != project[i]) return false;
  }
  // The name ends there: "paludarium2" is another project.
  return name[project.size()] == '\0';
}

}  // namespace logic::update
