#!/usr/bin/env python3
"""Tests of tools/check_config.py on small firmware folders (#315).

Run by ctest (CMakeLists.txt in this folder), or alone:
    python3 src/firmware/test/check_config_test.py

One case per setting of FW-S09, FW-S18 and FW-H02 that may be missing, the
settings of the signature (E253, #416), the partition table, the PWM check of FW-S09, the real files of this folder and
the place of the check in the build.
"""

import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

FIRMWARE = Path(__file__).resolve().parent.parent
SCRIPT = FIRMWARE / "tools" / "check_config.py"
sys.path.insert(0, str(SCRIPT.parent))
import check_config as cc  # noqa: E402

GOOD_SDKCONFIG = """\
CONFIG_RTC_CLK_SRC_INT_RC=y
# CONFIG_RTC_CLK_SRC_EXT_CRYS is not set
CONFIG_ESP_SYSTEM_PANIC_PRINT_HALT=y
# CONFIG_ESP_SYSTEM_PANIC_PRINT_REBOOT is not set
CONFIG_ESP_TASK_WDT_PANIC=y
CONFIG_ESP_COREDUMP_ENABLE_TO_FLASH=y
CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG=y
# CONFIG_ESP_CONSOLE_UART_DEFAULT is not set
CONFIG_ESP_CONSOLE_SECONDARY_NONE=y
CONFIG_PARTITION_TABLE_CUSTOM=y
CONFIG_PARTITION_TABLE_CUSTOM_FILENAME="partitions.csv"
CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y
CONFIG_BOOTLOADER_PROJECT_VER=2
CONFIG_PAL_UPDATE_KEY=""
"""

# E253: the lines a signing computer adds in its sdkconfig.local.
SIGNED_LINES = """\
CONFIG_SECURE_SIGNED_APPS_NO_SECURE_BOOT=y
CONFIG_SECURE_SIGNED_APPS_RSA_SCHEME=y
CONFIG_SECURE_SIGNED_ON_UPDATE_NO_SECURE_BOOT=y
CONFIG_SECURE_BOOT_BUILD_SIGNED_BINARIES=y
CONFIG_SECURE_BOOT_SIGNING_KEY="/home/x/update_signing_key.pem"
"""
# E253 (#416): the four settings of a signed firmware that checks updates,
# written here from the rule, not taken from check_config.SIGNED.
SIGNED_NAMES = ["CONFIG_SECURE_SIGNED_APPS_NO_SECURE_BOOT",
                "CONFIG_SECURE_SIGNED_APPS_RSA_SCHEME",
                "CONFIG_SECURE_SIGNED_ON_UPDATE_NO_SECURE_BOOT",
                "CONFIG_SECURE_BOOT_BUILD_SIGNED_BINARIES"]
GOOD_SIGNED_SDKCONFIG = GOOD_SDKCONFIG.replace('CONFIG_PAL_UPDATE_KEY=""',
                                               'CONFIG_PAL_UPDATE_KEY="0123456789abcdef"') + SIGNED_LINES

GOOD_PARTITIONS = """\
# Name,   Type, SubType,  Offset, Size
nvs,      data, nvs,      ,       0x6000
otadata,  data, ota,      ,       0x2000
ota_0,    app,  ota_0,    ,       4M
ota_1,    app,  ota_1,    ,       4M
coredump, data, coredump, ,       64K
"""

PINS = """\
namespace pins {
inline constexpr int kMainSwitchEnable = 15;
inline constexpr int kWatchdogHeartbeat = 16;
inline constexpr int kFanPwm = 41;
namespace mcp {
inline constexpr int kClearLockout = 15;
}  // namespace mcp
}  // namespace pins
"""


class Folder:
    """A firmware folder in a temporary directory."""

    def __init__(self, sdkconfig=GOOD_SDKCONFIG, partitions=GOOD_PARTITIONS, sources=None):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        (self.root / "main").mkdir()
        include = self.root / "components" / "pins" / "include"
        include.mkdir(parents=True)
        (include / "pins.h").write_text(PINS)
        (self.root / "sdkconfig").write_text(sdkconfig)
        if partitions is not None:
            (self.root / "partitions.csv").write_text(partitions)
        for name, text in (sources or {}).items():
            path = self.root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text)

    def errors(self):
        try:
            return cc.check(self.root / "sdkconfig", self.root)
        finally:
            self.tmp.cleanup()


def without(line):
    return GOOD_SDKCONFIG.replace(line + "\n", "")


class Settings(unittest.TestCase):
    def test_good_folder_passes(self):
        self.assertEqual(Folder().errors(), [])

    def test_each_missing_setting_fails_with_its_requirement(self):
        for requirement, name in [("FW-S09", "CONFIG_RTC_CLK_SRC_INT_RC"),
                                  ("FW-S18", "CONFIG_ESP_SYSTEM_PANIC_PRINT_HALT"),
                                  ("FW-S18", "CONFIG_ESP_TASK_WDT_PANIC"),
                                  ("FW-S18", "CONFIG_ESP_COREDUMP_ENABLE_TO_FLASH"),
                                  ("FW-H02", "CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG"),
                                  ("FW-S23", "CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE")]:
            with self.subTest(name=name):
                errors = Folder(sdkconfig=without(f"{name}=y")).errors()
                self.assertEqual(len(errors), 1, errors)
                self.assertIn(requirement, errors[0])
                self.assertIn(name, errors[0])

    def test_FW_S18_reboot_instead_of_halt_fails(self):
        sdkconfig = GOOD_SDKCONFIG.replace("CONFIG_ESP_SYSTEM_PANIC_PRINT_HALT=y",
                                           "CONFIG_ESP_SYSTEM_PANIC_PRINT_REBOOT=y")
        self.assertIn("PANIC_PRINT_HALT", Folder(sdkconfig=sdkconfig).errors()[0])

    def test_setting_switched_off_fails(self):
        sdkconfig = GOOD_SDKCONFIG.replace("CONFIG_ESP_TASK_WDT_PANIC=y",
                                           "# CONFIG_ESP_TASK_WDT_PANIC is not set")
        self.assertEqual(len(Folder(sdkconfig=sdkconfig).errors()), 1)

    def test_FW_H02_console_on_uart_fails(self):
        # CONFIG_ESP_CONSOLE_UART is set by ESP-IDF for every console on a UART
        # (default or custom). The secondary console has no UART in v6.0.2.
        errors = Folder(sdkconfig=GOOD_SDKCONFIG + "CONFIG_ESP_CONSOLE_UART=y\n").errors()
        self.assertEqual(len(errors), 1, errors)
        self.assertIn("FW-H02", errors[0])


class Signature(unittest.TestCase):
    def test_E253_unsigned_without_key_passes(self):
        # #416: a build without a signing key must start; it takes no update.
        self.assertEqual(Folder().errors(), [])

    def test_E253_signed_with_key_passes(self):
        self.assertEqual(Folder(sdkconfig=GOOD_SIGNED_SDKCONFIG).errors(), [])

    def test_E253_each_missing_signature_setting_fails(self):
        # Without signing (#416) ESP-IDF aborts at the start; without the check
        # on update any image would be taken.
        for name in SIGNED_NAMES:
            with self.subTest(name=name):
                sdkconfig = GOOD_SIGNED_SDKCONFIG.replace(f"{name}=y\n", f"# {name} is not set\n")
                errors = Folder(sdkconfig=sdkconfig).errors()
                self.assertEqual(len(errors), 1, errors)
                self.assertIn("E253", errors[0])
                self.assertIn(name, errors[0])

    def test_E253_416_check_on_update_without_signing_fails(self):
        # The state of #416: sdkconfig.defaults with the check, no signing key.
        sdkconfig = GOOD_SDKCONFIG + SIGNED_LINES.replace(
            "CONFIG_SECURE_BOOT_BUILD_SIGNED_BINARIES=y\n", "").replace(
            'CONFIG_SECURE_BOOT_SIGNING_KEY="/home/x/update_signing_key.pem"\n', "")
        errors = Folder(sdkconfig=sdkconfig).errors()
        self.assertEqual(len(errors), 1, errors)
        self.assertIn("CONFIG_SECURE_BOOT_BUILD_SIGNED_BINARIES", errors[0])

    def test_E253_update_key_without_signature_fails(self):
        sdkconfig = GOOD_SDKCONFIG.replace('CONFIG_PAL_UPDATE_KEY=""',
                                           'CONFIG_PAL_UPDATE_KEY="0123456789abcdef"')
        errors = Folder(sdkconfig=sdkconfig).errors()
        self.assertEqual(len(errors), 1, errors)
        self.assertIn("CONFIG_PAL_UPDATE_KEY", errors[0])

    def test_E253_update_key_missing_in_test_firmware_passes(self):
        # Display test and MCP23017 test have no CONFIG_PAL_UPDATE_KEY at all.
        sdkconfig = GOOD_SDKCONFIG.replace('CONFIG_PAL_UPDATE_KEY=""\n', "")
        self.assertEqual(Folder(sdkconfig=sdkconfig).errors(), [])


class Partitions(unittest.TestCase):
    def test_FW_S18_no_custom_table_fails(self):
        errors = Folder(sdkconfig=without("CONFIG_PARTITION_TABLE_CUSTOM=y")).errors()
        self.assertEqual(len(errors), 1)
        self.assertIn("FW-S18", errors[0])

    def test_FW_S18_table_file_missing_fails(self):
        self.assertIn("not found", Folder(partitions=None).errors()[0])

    def test_FW_S18_table_without_coredump_fails(self):
        partitions = GOOD_PARTITIONS.replace("coredump, data, coredump, ,       64K\n", "")
        self.assertIn("coredump", Folder(partitions=partitions).errors()[0])

    def test_FW_S23_bootloader_version_below_2_fails(self):
        for line in ["CONFIG_BOOTLOADER_PROJECT_VER=1\n", ""]:
            with self.subTest(line=line):
                sdkconfig = GOOD_SDKCONFIG.replace("CONFIG_BOOTLOADER_PROJECT_VER=2\n", line)
                errors = Folder(sdkconfig=sdkconfig).errors()
                self.assertEqual(len(errors), 1, errors)
                self.assertIn("CONFIG_BOOTLOADER_PROJECT_VER", errors[0])

    def test_FW_S23_table_without_two_apps_or_otadata_fails(self):
        for line in ["otadata,  data, ota,      ,       0x2000\n",
                     "ota_0,    app,  ota_0,    ,       4M\n",
                     "ota_1,    app,  ota_1,    ,       4M\n"]:
            with self.subTest(line=line):
                errors = Folder(partitions=GOOD_PARTITIONS.replace(line, "")).errors()
                self.assertEqual(len(errors), 1, errors)
                self.assertIn("FW-S23", errors[0])
        one_factory = GOOD_PARTITIONS.replace("ota_1,    app,  ota_1,    ,       4M\n",
                                              "factory,  app,  factory,  ,       4M\n")
        self.assertTrue(any("FW-S23" in e for e in Folder(partitions=one_factory).errors()))

    def test_FW_S18_coredump_only_in_a_comment_fails(self):
        partitions = GOOD_PARTITIONS.replace("coredump, data", "# coredump, data")
        self.assertEqual(len(Folder(partitions=partitions).errors()), 1)


class Pwm(unittest.TestCase):
    def test_FW_S09_pwm_on_gpio15_by_name_fails(self):
        source = "ledc_channel_config_t c = {.gpio_num = pins::kMainSwitchEnable};\nledc_channel_config(&c);\n"
        errors = Folder(sources={"main/fan.cpp": source}).errors()
        self.assertEqual(len(errors), 1, errors)
        self.assertIn("FW-S09", errors[0])
        self.assertIn("main/fan.cpp", errors[0])

    def test_FW_S09_pwm_on_gpio15_by_number_fails(self):
        for text in [".gpio_num = 15", "GPIO_NUM_15"]:
            with self.subTest(text=text):
                source = f"x = {{{text}}};\nmcpwm_new_generator(op, &cfg, &gen);\n"
                self.assertEqual(len(Folder(sources={"components/m/m.c": source}).errors()), 1)

    def test_FW_S09_pwm_on_other_pin_passes(self):
        source = "ledc_channel_config_t c = {.gpio_num = pins::kFanPwm};\nledc_channel_config(&c);\n"
        self.assertEqual(Folder(sources={"main/fan.cpp": source}).errors(), [])

    def test_FW_S09_gpio15_as_simple_output_passes(self):
        source = "gpio_set_level(static_cast<gpio_num_t>(pins::kMainSwitchEnable), 1);\n"
        self.assertEqual(Folder(sources={"main/switch.cpp": source}).errors(), [])

    def test_FW_S09_mcp_bit_15_is_no_gpio(self):
        source = "ledc_channel_config(&c);\nmcp.write(pins::mcp::kClearLockout, 1);\n"
        self.assertEqual(Folder(sources={"main/fan.cpp": source}).errors(), [])


class RealFiles(unittest.TestCase):
    def test_sdkconfig_defaults_has_every_required_setting(self):
        defaults = (FIRMWARE / "sdkconfig.defaults").read_text()
        for _, name in cc.REQUIRED:
            with self.subTest(name=name):
                self.assertRegex(defaults, rf"(?m)^{name}=y$")

    def test_E253_416_sdkconfig_defaults_has_no_signature_setting(self):
        # A build without sdkconfig.local (the README, the CI) must start: with
        # the check on update but without a signing key ESP-IDF aborts (#416).
        defaults = (FIRMWARE / "sdkconfig.defaults").read_text()
        for name in SIGNED_NAMES + ["CONFIG_SECURE_BOOT_SIGNING_KEY"]:
            with self.subTest(name=name):
                self.assertNotRegex(defaults, rf"(?m)^{name}=")

    def test_defaults_and_real_partitions_pass(self):
        values = cc.read_sdkconfig(FIRMWARE / "sdkconfig.defaults")
        self.assertEqual(cc.partition_errors(values, FIRMWARE), [])

    def test_real_sources_pass(self):
        self.assertEqual(cc.pwm_errors(FIRMWARE), [])

    def test_real_pins_header_names_gpio15(self):
        self.assertEqual(cc.gpio15_names(FIRMWARE), ["kMainSwitchEnable"])

    def test_check_runs_in_every_build_before_compiling(self):
        cmake = (FIRMWARE / "main" / "CMakeLists.txt").read_text()
        self.assertRegex(cmake, r"add_custom_target\(config_check ALL")
        self.assertIn("check_config.py", cmake)
        self.assertRegex(cmake, r"add_dependencies\(\$\{COMPONENT_LIB\} config_check\)")

    def test_check_reads_the_generated_sdkconfig(self):
        # The generated sdkconfig, not sdkconfig.defaults: only it shows what a
        # sdkconfig.local or an old sdkconfig changed. The CI never has one, so
        # only this test notices when the build hands over another file.
        cmake = (FIRMWARE / "main" / "CMakeLists.txt").read_text()
        self.assertRegex(cmake, r"idf_build_get_property\(sdkconfig SDKCONFIG\)")
        self.assertRegex(cmake, r"check_config\.py\s+\$\{sdkconfig\}\s")
        self.assertNotIn("sdkconfig.defaults", cmake)


class CommandLine(unittest.TestCase):
    def run_script(self, folder):
        try:
            return subprocess.run([sys.executable, str(SCRIPT), str(folder.root / "sdkconfig"),
                                   str(folder.root)], capture_output=True, text=True)
        finally:
            folder.tmp.cleanup()

    def test_exit_code_0_when_good(self):
        self.assertEqual(self.run_script(Folder()).returncode, 0)

    def test_exit_code_1_and_message_when_bad(self):
        result = self.run_script(Folder(sdkconfig=without("CONFIG_ESP_TASK_WDT_PANIC=y")))
        self.assertEqual(result.returncode, 1)
        self.assertTrue(re.search(r"FW-S18: CONFIG_ESP_TASK_WDT_PANIC", result.stderr))


if __name__ == "__main__":
    unittest.main()
