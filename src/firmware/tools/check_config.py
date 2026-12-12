#!/usr/bin/env python3
"""Checks the configuration of the firmware in every build (#315).

FW-S09, FW-S18 and FW-H02 name "Check of the configuration" as their
criterion. This script runs before the firmware is compiled
(main/CMakeLists.txt), in the CI and on the computer that builds the firmware
to flash, and stops the build when:

- a setting is missing from the generated sdkconfig:
  FW-S09  CONFIG_RTC_CLK_SRC_INT_RC (the RTC clock stays internal)
  FW-S18  CONFIG_ESP_SYSTEM_PANIC_PRINT_HALT, CONFIG_ESP_TASK_WDT_PANIC,
          CONFIG_ESP_COREDUMP_ENABLE_TO_FLASH
  FW-H02  CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG, and no console on a UART
  FW-S23  CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE (never an update without
          the way back), CONFIG_BOOTLOADER_PROJECT_VER at least 2 (the
          receiver recognizes a bootloader with rollback by it)
- the settings of the signature (E253) are set only in part, or the key of
  updates is set without them:
  E253    CONFIG_SECURE_SIGNED_APPS_NO_SECURE_BOOT,
          CONFIG_SECURE_SIGNED_APPS_RSA_SCHEME,
          CONFIG_SECURE_SIGNED_ON_UPDATE_NO_SECURE_BOOT (an update only when
          it is signed with the key of the running firmware),
          CONFIG_SECURE_BOOT_BUILD_SIGNED_BINARIES (the build signs the
          firmware: with the check on update set, ESP-IDF aborts at the start
          of a firmware that is not signed itself, #416)
          all four or none; CONFIG_PAL_UPDATE_KEY only with all four (a key
          without them gives a firmware that takes no update)
- the partition table has no partition for the core dump (FW-S18: without
  one ESP-IDF writes no core dump, without a word in the build), or not the
  two app partitions ota_0 and ota_1 and otadata (FW-S23),
- a source file of the firmware that calls a PWM driver of ESP-IDF (LEDC,
  MCPWM, sigma-delta) names GPIO15 (FW-S09: GPIO15 only ever a simple output).

The generated sdkconfig is the one to check, not sdkconfig.defaults: a
sdkconfig.local (not in Git) or an old sdkconfig can change any setting.

Limit of the PWM check: it reads the source text and knows GPIO15 only as a
name from pins.h, GPIO_NUM_15 or "gpio_num = 15". It does not see a GPIO
number that reaches a PWM driver through a variable from another file, a cast
such as (gpio_num_t)15, or PWM made another way (RMT, a signal routed with
esp_rom_gpio_connect_out_signal). That is why a PWM driver may only be called
in a file that names its pins itself, by their names from pins.h.

Usage: check_config.py <sdkconfig> <firmware folder>
"""

import csv
import re
import sys
from pathlib import Path

# (requirement, setting): each must be "=y" in the sdkconfig.
REQUIRED = [
    ("FW-S09", "CONFIG_RTC_CLK_SRC_INT_RC"),
    ("FW-S18", "CONFIG_ESP_SYSTEM_PANIC_PRINT_HALT"),
    ("FW-S18", "CONFIG_ESP_TASK_WDT_PANIC"),
    ("FW-S18", "CONFIG_ESP_COREDUMP_ENABLE_TO_FLASH"),
    ("FW-H02", "CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG"),
    ("FW-S23", "CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE"),
]
# E253: the settings of a signed firmware that checks updates. They come from
# the sdkconfig.local of the computer that signs, all four or none: a build
# without them starts and takes no update (#416).
SIGNED = [
    "CONFIG_SECURE_SIGNED_APPS_NO_SECURE_BOOT",
    "CONFIG_SECURE_SIGNED_APPS_RSA_SCHEME",
    "CONFIG_SECURE_SIGNED_ON_UPDATE_NO_SECURE_BOOT",
    "CONFIG_SECURE_BOOT_BUILD_SIGNED_BINARIES",
]
# FW-S23: kBootloaderVersionWithRollback in logic/update_receiver.h.
MIN_BOOTLOADER_VERSION = 2
# (requirement, setting): each must not be "=y".
FORBIDDEN = [
    # FW-H02: GPIO43, the transmit line of UART0, is matrix R1. ESP-IDF sets
    # this for every console on a UART (default or custom). The secondary
    # console can only be none or USB Serial/JTAG (ESP-IDF v6.0.2).
    ("FW-H02", "CONFIG_ESP_CONSOLE_UART"),
]

# Folders with the sources of the firmware, below the firmware folder.
SOURCES = ["main", "components"]
SUFFIXES = {".c", ".cc", ".cpp", ".h", ".hpp"}
# A call of a PWM driver of ESP-IDF: ledc_channel_config(...), mcpwm_...(...),
# sdm_new_channel(...).
PWM_CALL = re.compile(r"\b(ledc_\w+|mcpwm_\w+|sdm_\w+)\s*\(")
PINS_HEADER = Path("components") / "pins" / "include" / "pins.h"


def read_sdkconfig(path):
    """Maps every set option to its value ("y", a number, a string)."""
    values = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        match = re.match(r"^(CONFIG_\w+)=(.*)$", line)
        if match:
            values[match.group(1)] = match.group(2).strip('"')
    return values


def setting_errors(values):
    errors = []
    for requirement, name in REQUIRED:
        if values.get(name) != "y":
            errors.append(f"{requirement}: {name}=y is missing from the sdkconfig")
    try:
        bootloader_version = int(values.get("CONFIG_BOOTLOADER_PROJECT_VER", "0"))
    except ValueError:
        bootloader_version = 0
    if bootloader_version < MIN_BOOTLOADER_VERSION:
        errors.append(f"FW-S23: CONFIG_BOOTLOADER_PROJECT_VER must be at least {MIN_BOOTLOADER_VERSION}: "
                      "the receiver of updates recognizes a bootloader with rollback by it")
    errors += signature_errors(values)
    for requirement, name in FORBIDDEN:
        if values.get(name) == "y":
            errors.append(f"{requirement}: {name}=y is set, the console must run only over USB Serial/JTAG")
    return errors


def signature_errors(values):
    """E253: the settings of the signature all or none, the key only with them."""
    missing = [name for name in SIGNED if values.get(name) != "y"]
    if not missing:
        return []
    if len(missing) < len(SIGNED):
        return [f"E253: the settings of the signature are set only in part, {', '.join(missing)}=y "
                "is missing from the sdkconfig: all four or none (README \"Updates over Wi-Fi\", #416)"]
    if values.get("CONFIG_PAL_UPDATE_KEY", ""):
        return ["E253: CONFIG_PAL_UPDATE_KEY is set without the settings of the signature "
                f"({', '.join(SIGNED)}): the firmware would take no update "
                "(README \"Updates over Wi-Fi\")"]
    return []


def partition_errors(values, firmware):
    """FW-S18: the custom partition table must have a core dump partition.
    FW-S23: and two app partitions for updates (ota_0, ota_1) with otadata."""
    if values.get("CONFIG_PARTITION_TABLE_CUSTOM") != "y":
        return ["FW-S18: no custom partition table (CONFIG_PARTITION_TABLE_CUSTOM), "
                "the tables of ESP-IDF have no partition for the core dump"]
    name = values.get("CONFIG_PARTITION_TABLE_CUSTOM_FILENAME", "")
    table = firmware / name
    if not name or not table.is_file():
        return [f"FW-S18: partition table {name or '(no name)'} not found in {firmware}"]
    rows = [r for r in csv.reader(table.read_text(encoding="utf-8").splitlines())
            if r and not r[0].lstrip().startswith("#")]
    def has(kind, subtype):
        return any(len(r) > 2 and r[1].strip() == kind and r[2].strip() == subtype for r in rows)

    errors = []
    if not has("data", "coredump"):
        errors.append(f"FW-S18: {name} has no partition of type data, subtype coredump")
    for kind, subtype in [("app", "ota_0"), ("app", "ota_1"), ("data", "ota")]:
        if not has(kind, subtype):
            errors.append(f"FW-S23: {name} has no partition of type {kind}, subtype {subtype}: "
                          "updates need two app partitions and otadata")
    return errors


def gpio15_names(firmware):
    """The names of GPIO15 in pins.h (only the ESP32 part, not namespace mcp)."""
    header = firmware / PINS_HEADER
    if not header.is_file():
        return None
    esp32_part = header.read_text(encoding="utf-8").split("namespace mcp", 1)[0]
    return re.findall(r"constexpr\s+int\s+(\w+)\s*=\s*15\s*;", esp32_part)


def pwm_errors(firmware):
    """FW-S09: no file that calls a PWM driver names GPIO15."""
    names = gpio15_names(firmware)
    if names is None:
        return [f"FW-S09: {PINS_HEADER} not found, the PWM check cannot run"]
    gpio15 = re.compile(r"\bGPIO_NUM_15\b|\bgpio_num\s*=\s*15\b"
                        + "".join(rf"|\b{re.escape(n)}\b" for n in names))
    errors = []
    for folder in SOURCES:
        for path in sorted((firmware / folder).rglob("*")):
            if path.suffix not in SUFFIXES or not path.is_file():
                continue
            text = path.read_text(encoding="utf-8", errors="replace")
            if PWM_CALL.search(text):
                found = gpio15.search(text)
                if found:
                    errors.append(f"FW-S09: {path.relative_to(firmware)} calls a PWM driver and names "
                                  f"GPIO15 ({found.group(0)}): GPIO15 must only be a simple output")
    return errors


def check(sdkconfig, firmware):
    values = read_sdkconfig(sdkconfig)
    return setting_errors(values) + partition_errors(values, firmware) + pwm_errors(firmware)


def main(argv):
    if len(argv) != 3:
        print(__doc__.strip().splitlines()[-1], file=sys.stderr)
        return 2
    sdkconfig, firmware = Path(argv[1]), Path(argv[2])
    if not sdkconfig.is_file():
        print(f"check_config: {sdkconfig} not found", file=sys.stderr)
        return 1
    errors = check(sdkconfig, firmware)
    for error in errors:
        print(f"check_config: {error}", file=sys.stderr)
    if errors:
        print("check_config: the firmware is not built (#315). The settings are in sdkconfig.defaults, "
              "those of the signature in sdkconfig.local (README \"Updates over Wi-Fi\"): "
              "check sdkconfig.local, delete sdkconfig and build again.", file=sys.stderr)
        return 1
    print("check_config: FW-S09, FW-S18, FW-H02, FW-S23, E253 OK")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
