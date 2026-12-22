// Unit tests of the receiver of updates over Wi-Fi (FW-S23, E253): when it
// starts, the key and which file it takes. The values are written out from
// E253 and from the headers of ESP-IDF v6.0.2 (esp_app_format.h,
// esp_app_desc.h), not taken from update_receiver.h.
#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <cstring>
#include <string>

#include "logic/update_receiver.h"

using logic::update::is_app_of_project;
using logic::update::reason_word;
using logic::update::receiver_off;
using logic::update::ReceiverOff;
using logic::update::ReceiverSetup;
using logic::update::same_key;

namespace {

// A setup in which the receiver starts.
ReceiverSetup good() {
  ReceiverSetup s;
  s.rollback_built = true;
  s.started_as_new = false;
  s.bootloader_version = 2;
  s.key_length = 32;
  s.running_signed = true;
  return s;
}

// The start of an app image as ESP-IDF v6.0.2 builds it: esp_image_header_t
// (24 bytes, magic 0xE9 first), esp_image_segment_header_t (8 bytes), then
// esp_app_desc_t: magic_word 0xABCD5432, secure_version, reserv1[2],
// version[32], project_name[32].
std::array<std::uint8_t, 112> image(const char* project) {
  std::array<std::uint8_t, 112> bytes{};
  bytes[0] = 0xE9;
  const std::size_t desc = 24 + 8;
  bytes[desc + 0] = 0x32;
  bytes[desc + 1] = 0x54;
  bytes[desc + 2] = 0xCD;
  bytes[desc + 3] = 0xAB;
  std::memcpy(&bytes[desc + 16], "1.0", 3);  // version
  std::strncpy(reinterpret_cast<char*>(&bytes[desc + 48]), project, 32);
  return bytes;
}

}  // namespace

// --- When the receiver starts ----------------------------------------------

TEST(UpdateReceiver, FW_S23_E253_starts_with_rollback_key_and_signed_firmware) {
  EXPECT_EQ(receiver_off(good()), ReceiverOff::kNone);
}

TEST(UpdateReceiver, FW_S23_never_without_rollback_built_in) {
  ReceiverSetup s = good();
  s.rollback_built = false;
  EXPECT_EQ(receiver_off(s), ReceiverOff::kNoRollback);
}

TEST(UpdateReceiver, FW_S23_never_when_the_bootloader_cannot_roll_back) {
  // After an update the bootloader left the state "new": it did not mark the
  // firmware as pending, so it would not start the old one again either.
  ReceiverSetup s = good();
  s.started_as_new = true;
  EXPECT_EQ(receiver_off(s), ReceiverOff::kBootloader);
}

TEST(UpdateReceiver, FW_S23_never_with_a_bootloader_of_version_1_or_unread) {
  // Version 1 is the starting value of ESP-IDF: the bootloader of #397,
  // built without rollback, has it. 0: the description could not be read.
  for (std::uint32_t version : {0u, 1u}) {
    ReceiverSetup s = good();
    s.bootloader_version = version;
    EXPECT_EQ(receiver_off(s), ReceiverOff::kBootloader) << version;
  }
  ReceiverSetup s = good();
  s.bootloader_version = 3;
  EXPECT_EQ(receiver_off(s), ReceiverOff::kNone);
}

TEST(UpdateReceiver, FW_S23_E253_only_the_normal_firmware_and_the_update_tests_mark_themselves) {
  using logic::update::FirmwareMode;
  using logic::update::may_mark_valid;
  EXPECT_TRUE(may_mark_valid(FirmwareMode::kNormal));
  // The update tests never get the enable, but must not be kept out by mode.
  EXPECT_TRUE(may_mark_valid(FirmwareMode::kUpdateTest));
  // Same project name, no receiver: never valid, the next reset rolls back.
  EXPECT_FALSE(may_mark_valid(FirmwareMode::kDisplayTest));
  // #494: never on the tank by an update.
  EXPECT_FALSE(may_mark_valid(FirmwareMode::kHardwareTest));
}

TEST(UpdateReceiver, E253_never_without_a_key) {
  ReceiverSetup s = good();
  s.key_length = 0;
  EXPECT_EQ(receiver_off(s), ReceiverOff::kNoKey);
}

TEST(UpdateReceiver, E253_key_of_16_to_64_characters) {
  for (std::size_t length : {1u, 15u, 65u, 200u}) {
    ReceiverSetup s = good();
    s.key_length = length;
    EXPECT_EQ(receiver_off(s), ReceiverOff::kKeyLength) << length;
  }
  for (std::size_t length : {16u, 40u, 64u}) {
    ReceiverSetup s = good();
    s.key_length = length;
    EXPECT_EQ(receiver_off(s), ReceiverOff::kNone) << length;
  }
}

TEST(UpdateReceiver, E253_never_when_the_running_firmware_is_not_signed) {
  // Without a signature of its own there is no key to check an update
  // against.
  ReceiverSetup s = good();
  s.running_signed = false;
  EXPECT_EQ(receiver_off(s), ReceiverOff::kUnsigned);
}

TEST(UpdateReceiver, FW_S23_the_way_back_is_named_first) {
  // Every reason at once: the missing rollback is what the user must fix
  // first.
  ReceiverSetup s;
  EXPECT_EQ(receiver_off(s), ReceiverOff::kNoRollback);
}

TEST(UpdateReceiver, FW_L09_every_reason_has_its_own_word) {
  EXPECT_EQ(reason_word(ReceiverOff::kNoRollback), "no_rollback");
  EXPECT_EQ(reason_word(ReceiverOff::kBootloader), "bootloader");
  EXPECT_EQ(reason_word(ReceiverOff::kNoKey), "no_key");
  EXPECT_EQ(reason_word(ReceiverOff::kKeyLength), "key_length");
  EXPECT_EQ(reason_word(ReceiverOff::kUnsigned), "unsigned");
}

// --- The key ---------------------------------------------------------------

TEST(UpdateReceiver, E253_the_right_key_is_taken) {
  EXPECT_TRUE(same_key("0123456789abcdef", "0123456789abcdef"));
}

TEST(UpdateReceiver, E253_every_other_key_is_refused) {
  const std::string key = "0123456789abcdef";
  EXPECT_FALSE(same_key("", key));
  EXPECT_FALSE(same_key("0123456789abcde", key));     // one short
  EXPECT_FALSE(same_key("0123456789abcdefg", key));   // one more
  EXPECT_FALSE(same_key("0123456789abcdeF", key));    // last one wrong
  EXPECT_FALSE(same_key("1123456789abcdef", key));    // first one wrong
  EXPECT_FALSE(same_key(std::string(16, '\0'), key));
}

TEST(UpdateReceiver, E253_an_empty_key_never_matches) {
  EXPECT_FALSE(same_key("", ""));
}

// --- Which file ------------------------------------------------------------

TEST(UpdateReceiver, E253_an_app_of_this_project_is_taken) {
  const auto bytes = image("paludarium");
  EXPECT_TRUE(is_app_of_project(bytes.data(), bytes.size(), "paludarium"));
}

TEST(UpdateReceiver, E253_an_app_of_another_project_is_refused) {
  for (const char* other : {"hello_world", "paludarium2", "paludariu", "Paludarium", ""}) {
    const auto bytes = image(other);
    EXPECT_FALSE(is_app_of_project(bytes.data(), bytes.size(), "paludarium")) << other;
  }
}

TEST(UpdateReceiver, E253_a_file_that_is_no_app_is_refused) {
  auto bytes = image("paludarium");
  bytes[0] = 0x00;  // no image header
  EXPECT_FALSE(is_app_of_project(bytes.data(), bytes.size(), "paludarium"));
  bytes = image("paludarium");
  bytes[24 + 8] = 0x00;  // no app description
  EXPECT_FALSE(is_app_of_project(bytes.data(), bytes.size(), "paludarium"));
}

TEST(UpdateReceiver, E253_a_file_too_short_for_its_description_is_refused) {
  const auto bytes = image("paludarium");
  EXPECT_FALSE(is_app_of_project(bytes.data(), 24 + 8 + 48 + 31, "paludarium"));
  EXPECT_FALSE(is_app_of_project(nullptr, 0, "paludarium"));
  EXPECT_TRUE(is_app_of_project(bytes.data(), 24 + 8 + 48 + 32, "paludarium"));
}
