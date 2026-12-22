// The receiver of updates over Wi-Fi (FW-S23, E253): when the firmware takes
// a new firmware at all, and which file it takes.
//
// E253: an update comes from the computer of the user over HTTP in the home
// Wi-Fi. It needs the key from sdkconfig.local (16 to 64 characters), and
// ESP-IDF takes the new firmware only when it is signed with the same key as
// the running one (RSA, Secure Boot V2 scheme, without eFuses: checked in
// esp_ota_end). The receiver runs only when the way back exists (FW-S23):
// the bootloader on the device is the one built with rollback. While the
// running firmware is still pending it refuses every update.
//
// Part of the logic: no ESP-IDF header, builds on the computer (E225). The
// hardware side (main/update.cpp) runs the HTTP server, writes the flash and
// restarts.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace logic::update {

// E253: the length of the key, in characters. A shorter one could be tried
// by anyone in the Wi-Fi.
inline constexpr std::size_t kMinKeyLength = 16;
inline constexpr std::size_t kMaxKeyLength = 64;

// FW-S23: the version in the description of the bootloader
// (CONFIG_BOOTLOADER_PROJECT_VER) from which on it is built with rollback.
// Bootloaders before it (version 1, the starting value of ESP-IDF) cannot
// roll back. tools/check_config.py requires at least this value.
inline constexpr std::uint32_t kBootloaderVersionWithRollback = 2;

// Which firmware runs (boot start … mode=).
enum class FirmwareMode { kNormal, kUpdateTest, kDisplayTest, kHardwareTest };

// FW-S23, E253: whether a firmware may mark itself as valid after an update.
// A display test has no receiver: if it stayed, updates would go only over
// USB again. Sent by mistake, it marks itself invalid at once and the
// bootloader starts the old firmware again. The same holds for the hardware
// test (#494): it comes only over USB, so an update never brings it to the
// tank.
bool may_mark_valid(FirmwareMode mode);

// Why the receiver does not start (kNone: it starts).
enum class ReceiverOff {
  kNone,
  kNoRollback,   // FW-S23: the firmware is built without rollback
  kBootloader,   // FW-S23: the bootloader on the device does not roll back
                 // (version below kBootloaderVersionWithRollback, or a
                 // firmware left "new" after an update)
  kNoKey,        // E253: no key in sdkconfig.local
  kKeyLength,    // E253: key shorter than 16 or longer than 64 characters
  kUnsigned,     // E253: the running firmware is not signed, so no update
                 // could be checked against its key
};

// What the hardware side found at the start.
struct ReceiverSetup {
  // CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE in this firmware.
  bool rollback_built = false;
  // The bootloader started this firmware after an update without marking it
  // as pending (its state is still "new"): it cannot roll back.
  bool started_as_new = false;
  // The version in the description of the bootloader in the flash, 0 when
  // it could not be read.
  std::uint32_t bootloader_version = 0;
  std::size_t key_length = 0;
  // The running firmware has at least one signature block.
  bool running_signed = false;
};

// FW-S23, E253: whether the receiver starts, and if not, the first reason in
// the order of the enum.
ReceiverOff receiver_off(const ReceiverSetup& setup);

// The word for the console (FW-L09), e.g. "no_rollback".
std::string_view reason_word(ReceiverOff reason);

// E253: compares the whole key, so that the time does not tell how much of
// a wrong key was right. An empty expected key never matches.
bool same_key(std::string_view given, std::string_view expected);

// The first bytes of an app image of ESP-IDF that hold its description: the
// image header (24 bytes), the header of the first segment (8 bytes) and
// esp_app_desc_t up to the end of project_name (80 bytes). main/update.cpp
// checks these offsets against the headers of ESP-IDF v6.0.2.
inline constexpr std::size_t kImageHeaderBytes = 24;
inline constexpr std::size_t kSegmentHeaderBytes = 8;
inline constexpr std::size_t kAppDescOffset = kImageHeaderBytes + kSegmentHeaderBytes;
inline constexpr std::size_t kProjectNameOffset = kAppDescOffset + 48;
inline constexpr std::size_t kProjectNameBytes = 32;
inline constexpr std::size_t kImageStartBytes = kProjectNameOffset + kProjectNameBytes;
inline constexpr std::uint8_t kImageMagic = 0xE9;
inline constexpr std::uint32_t kAppDescMagic = 0xABCD5432;

// E253: the file is an app of this project (the name of the project in its
// description), not e.g. a firmware of another project. False when the file
// is shorter than kImageStartBytes. The signature is checked by ESP-IDF
// after the whole file (esp_ota_end), this only refuses a wrong file before
// anything is erased.
bool is_app_of_project(const std::uint8_t* start, std::size_t length, std::string_view project);

}  // namespace logic::update
