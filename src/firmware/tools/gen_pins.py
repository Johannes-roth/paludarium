#!/usr/bin/env python3
"""Generate the pin headers of firmware and watchdog from the netlist (#237, #256).

The pins are only in the connection table (hardware_design/connection_table.md).
build.py writes them to hardware_design/assembly_plan/connections.json, and this
script turns that file into src/firmware/components/pins/include/pins.h (ESP32 and
MCP23017) and src/watchdog/pins.h (ATtiny85), so that the connection table and
the code cannot differ. Nobody types a pin number by hand.

    python3 src/firmware/tools/gen_pins.py          write both headers
    python3 src/firmware/tools/gen_pins.py --check  exit 1 if one is not current

Only the names of the constants are kept here, keyed by the number of the
connection in the table (for the ATtiny by the numbers its row of the pinout
names in the column "Function"). The GPIO numbers, the MCP23017 bits, the
ATtiny port bits, the priorities and the functions come from connections.json. If the table gets a pin with a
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
HEADER = ROOT / "src/firmware/components/pins/include/pins.h"
WATCHDOG_HEADER = ROOT / "src/watchdog/pins.h"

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

# Names of the ATtiny85 pins (WD-10), by the connection numbers in the column
# "Function" of its pinout. PB3 drives two rows (enable B08, feedback B09).
WATCHDOG_NAMES = {
    "B08, B09": "PIN_ENABLE",
    "B10": "PIN_HEARTBEAT",
    "B11": "PIN_CLEAR_LOCKOUT",
    "B12": "PIN_RESET_ESP",
    "B18": "PIN_UNUSED",
}

ESP32 = "U4"
MCP = "U5"
ATTINY = "U2"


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


def attiny_pins(rows):
    """The PB pins of the ATtiny. Its pinout has no column "No.": the
    connection numbers are those its column "Function" names, e.g.
    "Enable main switch (B08) and feedback (B09)" -> "B08, B09"."""
    used, other = [], []
    for row in rows:
        port = re.match(r"PB([0-5])\b", row["name"].strip())
        if not port:
            continue  # VCC, GND
        numbers = re.findall(r"\b[A-Z]\d{2}\b", row["function"])
        entry = {
            "bit": int(port.group(1)),
            "pin_name": row["name"].strip(),
            "board_pin": row["pin"],
            "no": ", ".join(numbers) if numbers else None,
            "direction": clean(row.get("direction", "")),
            "function": clean(row["function"]),
        }
        (used if numbers else other).append(entry)
    return used, other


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


def render_watchdog(netlist):
    pins = netlist.get("pins", {})
    if ATTINY not in pins:
        raise NetlistError(f"connections.json has no pinout of {ATTINY}")
    used, other = attiny_pins(pins[ATTINY])
    errors = check_names("ATtiny85", used, WATCHDOG_NAMES)
    if errors:
        raise NetlistError("\n".join(errors))
    check_unique("ATtiny85 port bit", [p["bit"] for p in used])

    out = []
    w = out.append
    w("/* GENERATED FILE, do not edit by hand.")
    w(" * Made by src/firmware/tools/gen_pins.py from hardware_design/assembly_plan/connections.json")
    w(" * (issue #256). After a change to the table run build.py, then gen_pins.py, and commit both.")
    w(" *")
    w(" * WD-10: the pins of the ATtiny85 as bit numbers of port B, after the connection table,")
    w(" * group B, ATtiny85 pinout. Every constant names its connection rows, the pin of the")
    w(" * chip, its direction and its function. Directions, levels and pull-ups are set in main.c. */")
    w("")
    w("#ifndef WATCHDOG_PINS_H")
    w("#define WATCHDOG_PINS_H")
    w("")
    for p in sorted(used, key=lambda p: p["bit"]):
        w(f"/* {p['no']} · Pin {p['board_pin']} · {p['pin_name']} · {p['direction']} · {p['function']} */")
        w(f"#define {WATCHDOG_NAMES[p['no']]} {p['bit']}")
    w("")
    w("/* Port pins without a connection, as the table says: */")
    for p in sorted(other, key=lambda p: p["bit"]):
        w(f"/*   {p['pin_name']} (pin {p['board_pin']}): {p['function']} */")
    w("")
    w("#endif /* WATCHDOG_PINS_H */")
    return "\n".join(out) + "\n"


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
    w("// Made by src/firmware/tools/gen_pins.py from hardware_design/assembly_plan/connections.json.")
    w("// It carries no date, so that only a change to a pin, its priority or its")
    w("// function makes it stale. After a change to the table run build.py, then gen_pins.py, and")
    w("// commit both (issue #237).")
    w("//")
    w("// Every constant names its row of the connection table and its priority, the")
    w("// stage from which its part is built. What applies to parts not built yet is")
    w("// FW-H01, what applies to every MCP23017 output at every start is FW-S05.")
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
        netlist = json.loads(NETLIST.read_text(encoding="utf-8"))
        headers = [(HEADER, render(netlist)), (WATCHDOG_HEADER, render_watchdog(netlist))]
    except (NetlistError, OSError, json.JSONDecodeError, KeyError) as error:
        print(f"gen_pins.py: {error}", file=sys.stderr)
        return 2
    if args.check:
        stale = [path for path, text in headers
                 if (path.read_text(encoding="utf-8") if path.exists() else "") != text]
        for path in stale:
            print(f"gen_pins.py: {path.relative_to(ROOT)} is not current, run src/firmware/tools/gen_pins.py",
                  file=sys.stderr)
        if stale:
            return 1
        print("gen_pins.py: both pin headers are current")
        return 0
    for path, text in headers:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")
        print(f"gen_pins.py: wrote {path.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
