#!/usr/bin/env python3
"""Generate the pin header of the firmware from the netlist (issue #237).

The pins are only in the connection table (hardware_design/connection_table.md).
build.py writes them to hardware_design/assembly_plan/connections.json, and this
script turns that file into src/firmware/main/include/pins.h, so that the
connection table and the code cannot differ. Nobody types a GPIO number by hand.

    python3 src/firmware/tools/gen_pins.py          write pins.h
    python3 src/firmware/tools/gen_pins.py --check  exit 1 if pins.h is not current

Only the names of the constants are kept here, keyed by the number of the
connection in the table. The GPIO numbers, the MCP23017 bits, the priorities and
the functions come from connections.json. If the table gets a pin with a
connection number this list does not know, or a number here is no longer in the
table, the script stops with an error: then the list is updated, never the
header by hand.

Standard library only, runs from any folder.
"""

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
NETLIST = ROOT / "hardware_design/assembly_plan/connections.json"
HEADER = ROOT / "src/firmware/main/include/pins.h"

# Names of the ESP32 GPIOs, by connection number. Matrix lines are named after
# the HUB75 signal, the color on this panel is in the comment (D01, D03).
ESP32_NAMES = {
    "B07": "kMainSwitchEnable",
    "B10": "kWatchdogHeartbeat",
    "C02": "kI2c1Sda",
    "C03": "kI2c1Scl",
    "C07": "kI2c2Sda",
    "C08": "kI2c2Scl",
    "D01": "kMatrixR1",
    "D02": "kMatrixG1",
    "D03": "kMatrixB1",
    "D07": "kMatrixA",
    "D08": "kMatrixB",
    "D09": "kMatrixC",
    "D12": "kMatrixClk",
    "D13": "kMatrixLat",
    "D14": "kMatrixOe",
    "E02": "kEncoderA",
    "E03": "kEncoderB",
    "E04": "kEncoderButton",
    "E08": "kPiezo",
    "F01": "kOneWireBus1",
    "F02": "kOneWireBus2",
    "G23": "kAtoPumpServo",
    "G29": "kFertilizerPumpServo",
    "G33": "kHeaterGate",
    "G41": "kFanPwm",
    "G42": "kFanTach",
}

# Names of the MCP23017 pins (bit 0-7 = GPA0-7, bit 8-15 = GPB0-7).
MCP_NAMES = {
    "G03": "kCo2Valve",
    "G09": "kFogger",
    "G15": "kCirculationPumpOff",
    "G37": "kPeltierCool",
    "G39": "kHBridgeHeat",
    "G40": "kHBridgeEnable",
    "G48": "kCo2SwitchFeedback",
    "E11": "kPiezo12V",
    "F10": "kLevelSensor1",
    "F11": "kLevelSensor2",
    "F12": "kLeakSensor",
    "B09": "kWatchdogFeedback",
    "G21": "kAtoPump",
    "G27": "kFertilizerPump",
    "B20": "kMainSwitchFeedback",
    "B11": "kClearLockout",
}

ESP32 = "U4"
MCP = "U5"


class NetlistError(Exception):
    pass


def clean(text):
    """One line of text for a C++ comment: no Markdown, no line breaks."""
    text = text.replace("**", "").replace("`", "")
    return " ".join(text.split())


def connection_numbers(field):
    """'B13, C06' -> ['B13', 'C06'], '–' -> []. Anything else stops the script."""
    field = field.strip()
    if field in ("", "–", "-"):
        return []
    numbers = [part.strip() for part in field.split(",")]
    for number in numbers:
        if not re.fullmatch(r"[A-Z]\d{2}", number):
            raise NetlistError(f"unknown connection number {number!r} in {field!r}")
    return numbers


def esp32_pins(rows):
    used, other = [], []
    for row in rows:
        gpio = re.search(r"GPIO(\d+)", row["name"])
        if not gpio:
            continue  # supply, ground, EN
        numbers = connection_numbers(row["no"])
        if len(numbers) > 1:
            raise NetlistError(f"{ESP32} {row['name']}: more than one connection ({row['no']})")
        entry = {
            "gpio": int(gpio.group(1)),
            "no": numbers[0] if numbers else None,
            "prio": row["prio"],
            "function": clean(row["function"]),
            "board_pin": row["pin"],
        }
        (used if numbers else other).append(entry)
    return used, other


def mcp_pins(rows):
    used = []
    for row in rows:
        match = re.fullmatch(r"GP([AB])([0-7])", row["name"].strip())
        if not match:
            raise NetlistError(f"{MCP}: unknown pin name {row['name']!r}")
        numbers = connection_numbers(row["no"])
        if len(numbers) != 1:
            raise NetlistError(f"{MCP} {row['name']}: expected one connection, got {row['no']!r}")
        bit = (0 if match.group(1) == "A" else 8) + int(match.group(2))
        used.append({
            "bit": bit,
            "pin_name": row["name"].strip(),
            "no": numbers[0],
            "prio": row["prio"],
            "direction": clean(row.get("direction", "")),
            "function": clean(row["function"]),
            "without_signal": clean(row.get("without_signal", "")),
        })
    return used


def check_names(kind, pins, names):
    numbers = [p["no"] for p in pins]
    missing = sorted(set(numbers) - set(names))
    stale = sorted(set(names) - set(numbers))
    errors = []
    if missing:
        errors.append(f"{kind}: no name for connection(s) {', '.join(missing)}, add them to the list in gen_pins.py")
    if stale:
        errors.append(f"{kind}: connection(s) {', '.join(stale)} no longer in the table, remove them from gen_pins.py")
    if len(set(names.values())) != len(names):
        errors.append(f"{kind}: a name is used twice in gen_pins.py")
    return errors


def check_unique(kind, values):
    seen = set()
    for value in values:
        if value in seen:
            raise NetlistError(f"{kind}: {value} is used twice")
        seen.add(value)


def render(netlist):
    pins = netlist.get("pins", {})
    if ESP32 not in pins or MCP not in pins:
        raise NetlistError(f"connections.json has no pinout of {ESP32} and {MCP}")
    esp_used, esp_other = esp32_pins(pins[ESP32])
    mcp_used = mcp_pins(pins[MCP])
    errors = check_names("ESP32", esp_used, ESP32_NAMES) + check_names("MCP23017", mcp_used, MCP_NAMES)
    if errors:
        raise NetlistError("\n".join(errors))
    check_unique("ESP32 GPIO", [p["gpio"] for p in esp_used])
    check_unique("MCP23017 bit", [p["bit"] for p in mcp_used])

    out = []
    w = out.append
    w("// GENERATED FILE, do not edit by hand.")
    w("// Made by src/firmware/tools/gen_pins.py from hardware_design/assembly_plan/connections.json,")
    w(f"// connection table as of {netlist.get('table_as_of', '?')}. After a change to the table run")
    w("// build.py, then gen_pins.py, and commit both (issue #237).")
    w("//")
    w("// Every constant names its row of the connection table and its priority, the")
    w("// stage from which its part is built. Functions whose parts are not built yet")
    w("// must be switched off (FW-H01). FW-S05 still writes every MCP23017 output Low")
    w("// at every start, whatever its priority (all loads off, circulation pump on).")
    w("")
    w("#pragma once")
    w("")
    w("namespace pins {")
    w("")
    w("// ESP32-S3 GPIO numbers (connection table, group C, ESP32 pinout).")
    for p in sorted(esp_used, key=lambda p: (p["no"])):
        w(f"// {p['no']} · Prio {p['prio']} · {p['board_pin']} · {p['function']}")
        w(f"inline constexpr int {ESP32_NAMES[p['no']]} = {p['gpio']};")
    w("")
    w("// GPIOs without a connection (spare or not usable, as the table says):")
    for p in sorted(esp_other, key=lambda p: p["gpio"]):
        w(f"//   GPIO{p['gpio']}: {p['function']}")
    w("")
    w("// MCP23017 pins as bit numbers: 0-7 = GPA0-GPA7, 8-15 = GPB0-GPB7")
    w("// (connection table, group C, MCP23017 pinout).")
    w("namespace mcp {")
    for p in sorted(mcp_used, key=lambda p: p["bit"]):
        extra = f", without signal: {p['without_signal']}" if p["without_signal"] else ""
        w(f"// {p['no']} · Prio {p['prio']} · {p['pin_name']} · {p['direction']} · {p['function']}{extra}")
        w(f"inline constexpr int {MCP_NAMES[p['no']]} = {p['bit']};")
    w("}  // namespace mcp")
    w("")
    w("}  // namespace pins")
    return "\n".join(out) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--check", action="store_true", help="exit 1 if pins.h is not current")
    args = parser.parse_args()
    try:
        text = render(json.loads(NETLIST.read_text(encoding="utf-8")))
    except (NetlistError, OSError, json.JSONDecodeError, KeyError) as error:
        print(f"gen_pins.py: {error}", file=sys.stderr)
        return 2
    if args.check:
        current = HEADER.read_text(encoding="utf-8") if HEADER.exists() else ""
        if current != text:
            print(f"gen_pins.py: {HEADER.relative_to(ROOT)} is not current, run src/firmware/tools/gen_pins.py",
                  file=sys.stderr)
            return 1
        print("gen_pins.py: pins.h is current")
        return 0
    HEADER.parent.mkdir(parents=True, exist_ok=True)
    HEADER.write_text(text, encoding="utf-8")
    print(f"gen_pins.py: wrote {HEADER.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
