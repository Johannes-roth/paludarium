#!/usr/bin/env python3
"""Tests of the generated pin header and of its generator (issue #237).

Run by ctest (CMakeLists.txt in this folder), or alone:
    python3 src/firmware/test/pins_header_test.py

1. PinsHeaderAgainstConnectionRows reads components/pins/include/pins.h as text and checks
   every constant against a second source that gen_pins.py does not use: the
   columns "From" and "To" of the connection rows, which name the pin itself
   ("ESP32 GPIO15", "MCP23017 GPA0"). A wrong offset, a swapped name or a
   number used twice in the generator is found here even after regenerating.
2. NamesMatchFunctions checks that every name belongs to its row: a word of
   the function that the name must carry. A swap of two names in gen_pins.py
   is found here.
3. GeneratorStops runs gen_pins.py on small netlists and expects it to stop
   (exit code 2) on a GPIO or bit used twice, a missing or stale name and an
   unknown connection number, and --check to fail (exit code 1) on a stale
   header.
4. SketchPinsMatchHeader checks that the pins written out in breadboard
   sketches (src/breadboard/) equal those of pins.h.
"""

import json
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
NETLIST = ROOT / "hardware_design/assembly_plan/connections.json"
HEADER = ROOT / "src/firmware/components/pins/include/pins.h"
GENERATOR = ROOT / "src/firmware/tools/gen_pins.py"
# Breadboard sketches cannot include pins.h, they write their pins out. Each
# PIN_<NAME> constant there must equal the constant of pins.h named here.
SKETCH_PINS = {
    ROOT / "src/breadboard/display_test/display_test.ino": {
        "PIN_R1": "kMatrixR1", "PIN_G1": "kMatrixG1", "PIN_B1": "kMatrixB1",
        "PIN_A": "kMatrixA", "PIN_B": "kMatrixB", "PIN_C": "kMatrixC",
        "PIN_CLK": "kMatrixClk", "PIN_LAT": "kMatrixLat", "PIN_OE": "kMatrixOe",
    },
    # GPIO3 for the 12 V stage stands in for MCP GPA7 on the breadboard only,
    # so it is not a PIN_ constant (comment on #457).
    ROOT / "src/breadboard/piezo_test/piezo_test.ino": {
        "PIN_PIEZO": "kPiezo",
    },
}

# A word from the function of the row that each name must belong to. Kept here
# on purpose, apart from the names in gen_pins.py.
NAME_WORDS = {
    "kMainSwitchEnable": "Main switch enable",
    "kWatchdogHeartbeat": "Heartbeat",
    "kI2c1Sda": "I²C-1 SDA",
    "kI2c1Scl": "I²C-1 SCL",
    "kI2c2Sda": "I²C-2 SDA",
    "kI2c2Scl": "I²C-2 SCL",
    "kMatrixR1": "Matrix R1",
    "kMatrixG1": "Matrix G1",
    "kMatrixB1": "Matrix B1",
    "kMatrixA": "Matrix A",
    "kMatrixB": "Matrix B (",
    "kMatrixC": "Matrix C",
    "kMatrixClk": "Matrix CLK",
    "kMatrixLat": "Matrix LAT",
    "kMatrixOe": "Matrix OE",
    "kEncoderA": "Encoder A",
    "kEncoderB": "Encoder B",
    "kEncoderButton": "Encoder push button",
    "kPiezo": "Piezo (Q5)",
    "kOneWireBus1": "1-Wire bus 1",
    "kOneWireBus2": "1-Wire bus 2",
    "kAtoPumpServo": "ATO pump, servo",
    "kFertilizerPumpServo": "Fertilizer pump, servo",
    "kHeaterGate": "Heater gate",
    "kFanPwm": "Fan PWM",
    "kFanTach": "Fan tach",
    "kCo2Valve": "CO2 valve",
    "kFogger": "Fogger",
    "kCirculationPumpOff": "Circulation pump off",
    "kPeltierCool": "Peltier",
    "kHBridgeHeat": "Peltier direction",  # relay K1 since E273, rename in a follow-up
    "kHBridgeEnable": "spare",  # GPA5 spare since E273
    "kCo2SwitchFeedback": "Feedback CO2 switch",
    "kPiezo12V": "spare",  # GPA7 spare since E276 (E11), name kept, accepted in PR #465
    "kLevelSensor1": "Level sensor 1",
    "kLevelSensor2": "Level sensor 2",
    "kLeakSensor": "Leak sensor",
    "kWatchdogFeedback": "Watchdog feedback",
    "kAtoPump": "ATO pump, switch",
    "kFertilizerPump": "Fertilizer pump, switch",
    "kMainSwitchFeedback": "Feedback main switch",
    "kClearLockout": "Clear the lockout",
}

CONSTANT = re.compile(
    r"^// (?P<no>[A-Z]\d{2}) · Prio (?P<prio>[^·]+) · [^\n]*?· (?P<function>[^\n]*)\n"
    r"inline constexpr int (?P<name>\w+) = (?P<value>\d+);$",
    re.MULTILINE,
)


def read_header():
    """{'esp32': [...], 'mcp': [...]}, each entry with no, name, value, function."""
    text = HEADER.read_text(encoding="utf-8")
    start = text.index("namespace mcp {")
    esp_part, mcp_part = text[:start], text[start:]
    return {
        "esp32": [m.groupdict() for m in CONSTANT.finditer(esp_part)],
        "mcp": [m.groupdict() for m in CONSTANT.finditer(mcp_part)],
    }


def connection_rows():
    netlist = json.loads(NETLIST.read_text(encoding="utf-8"))
    return {row["no"]: row for row in netlist["connections"]}


def pins_in_row(row, pattern):
    return re.findall(pattern, row["from"] + " | " + row["to"])


class PinsHeaderAgainstConnectionRows(unittest.TestCase):
    def setUp(self):
        self.header = read_header()
        self.rows = connection_rows()

    def test_header_has_constants(self):
        self.assertGreater(len(self.header["esp32"]), 0)
        self.assertGreater(len(self.header["mcp"]), 0)

    def test_esp32_gpio_matches_connection_row(self):
        for c in self.header["esp32"]:
            with self.subTest(name=c["name"], no=c["no"]):
                self.assertIn(c["no"], self.rows, "connection row missing")
                gpios = pins_in_row(self.rows[c["no"]], r"GPIO(\d+)")
                self.assertEqual(gpios, [c["value"]], f"row {c['no']} names GPIO {gpios}")

    def test_mcp_bit_matches_connection_row(self):
        for c in self.header["mcp"]:
            with self.subTest(name=c["name"], no=c["no"]):
                self.assertIn(c["no"], self.rows, "connection row missing")
                pins = pins_in_row(self.rows[c["no"]], r"MCP23017 GP([AB])([0-7])")
                self.assertEqual(len(pins), 1, f"row {c['no']} names {pins}")
                port, index = pins[0]
                bit = (0 if port == "A" else 8) + int(index)
                self.assertEqual(int(c["value"]), bit)

    def test_no_value_twice(self):
        for kind in ("esp32", "mcp"):
            values = [c["value"] for c in self.header[kind]]
            self.assertEqual(len(values), len(set(values)), f"{kind}: a pin is used twice")

    def test_every_esp32_gpio_row_is_in_the_header(self):
        """Every connection row that starts or ends at an ESP32 GPIO has its constant."""
        in_header = {c["no"] for c in self.header["esp32"]}
        for no, row in self.rows.items():
            ends = [row["from"], row["to"]]
            if any(re.search(r"(ESP32 |X6 → )GPIO\d+", end) for end in ends):
                with self.subTest(no=no):
                    self.assertIn(no, in_header)


    def test_every_mcp_row_is_in_the_header(self):
        """Every connection row that starts or ends at a MCP23017 pin has its constant."""
        in_header = {c["no"] for c in self.header["mcp"]}
        for no, row in self.rows.items():
            if pins_in_row(row, r"MCP23017 GP[AB][0-7]"):
                with self.subTest(no=no):
                    self.assertIn(no, in_header)


class NamesMatchFunctions(unittest.TestCase):
    def test_every_name_belongs_to_its_function(self):
        header = read_header()
        constants = header["esp32"] + header["mcp"]
        self.assertEqual({c["name"] for c in constants}, set(NAME_WORDS))
        for c in constants:
            with self.subTest(name=c["name"]):
                self.assertIn(NAME_WORDS[c["name"]], c["function"])


def small_netlist():
    """A netlist with one ESP32 pin and one MCP23017 pin."""
    return {
        "table_as_of": "01.01.2026",
        "connections": [],
        "pins": {
            "U4": [{"pin": "J1-8", "name": "GPIO15", "no": "B07", "prio": "2", "function": "Main switch enable (Q2)"}],
            "U5": [{"pin": "21", "name": "GPA0", "no": "G03", "prio": "2", "direction": "Output",
                    "function": "CO2 valve, gate (M1)", "without_signal": "R38 → off"}],
            # The watchdog header is generated too (#256), its tests are in
            # src/watchdog/test/pins_header_test.py.
            "U2": [{"pin": "7", "name": "PB2", "isp": "SCK", "function": "Heartbeat (B10)", "direction": "Input"}],
        },
    }


class SketchPinsMatchHeader(unittest.TestCase):
    """The pins written out in breadboard sketches equal those of pins.h."""

    def test_sketch_pins(self):
        header = read_header()
        values = {c["name"]: int(c["value"]) for c in header["esp32"]}
        for sketch, expected in SKETCH_PINS.items():
            text = sketch.read_text(encoding="utf-8")
            # Only real declarations at the start of a line, not text in a
            # comment, and every name only once.
            matches = re.findall(r"^const int (PIN_\w+) = (\d+);", text, re.MULTILINE)
            names = [name for name, _ in matches]
            found = {name: int(value) for name, value in matches}
            with self.subTest(sketch=sketch.name):
                self.assertEqual(len(names), len(set(names)), f"a PIN_ name is declared twice: {names}")
                self.assertEqual(set(found), set(expected), "PIN_ constants in the sketch")
                for pin, name in expected.items():
                    self.assertEqual(found[pin], values[name], f"{pin} vs pins::{name}")


class GeneratorStops(unittest.TestCase):
    """gen_pins.py in a copy of the folders it reads and writes."""

    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        (self.tmp / "hardware_design/assembly_plan").mkdir(parents=True)
        (self.tmp / "src/firmware/tools").mkdir(parents=True)
        shutil.copy(GENERATOR, self.tmp / "src/firmware/tools/gen_pins.py")
        # Only the names of the small netlist, so that the name checks pass.
        script = self.tmp / "src/firmware/tools/gen_pins.py"
        text = script.read_text(encoding="utf-8")
        text = re.sub(r"ESP32_NAMES = \{.*?\n\}", 'ESP32_NAMES = {"B07": "kMainSwitchEnable"}', text, flags=re.S)
        text = re.sub(r"MCP_NAMES = \{.*?\n\}", 'MCP_NAMES = {"G03": "kCo2Valve"}', text, flags=re.S)
        text = re.sub(r"WATCHDOG_NAMES = \{.*?\n\}", 'WATCHDOG_NAMES = {"B10": "PIN_HEARTBEAT"}', text, flags=re.S)
        script.write_text(text, encoding="utf-8")

    def tearDown(self):
        shutil.rmtree(self.tmp)

    def run_generator(self, netlist, *args):
        (self.tmp / "hardware_design/assembly_plan/connections.json").write_text(json.dumps(netlist), encoding="utf-8")
        return subprocess.run([sys.executable, str(self.tmp / "src/firmware/tools/gen_pins.py"), *args],
                              capture_output=True, text=True)

    def test_small_netlist_is_written_and_current(self):
        self.assertEqual(self.run_generator(small_netlist()).returncode, 0)
        header = (self.tmp / "src/firmware/components/pins/include/pins.h").read_text(encoding="utf-8")
        self.assertIn("inline constexpr int kMainSwitchEnable = 15;", header)
        self.assertIn("inline constexpr int kCo2Valve = 0;", header)
        self.assertEqual(self.run_generator(small_netlist(), "--check").returncode, 0)

    def test_gpb_bits_start_at_8(self):
        netlist = small_netlist()
        netlist["pins"]["U5"][0]["name"] = "GPB3"
        self.assertEqual(self.run_generator(netlist).returncode, 0)
        header = (self.tmp / "src/firmware/components/pins/include/pins.h").read_text(encoding="utf-8")
        self.assertIn("inline constexpr int kCo2Valve = 11;", header)

    def test_check_fails_on_stale_header(self):
        self.assertEqual(self.run_generator(small_netlist()).returncode, 0)
        netlist = small_netlist()
        netlist["pins"]["U4"][0]["name"] = "GPIO16"
        self.assertEqual(self.run_generator(netlist, "--check").returncode, 1)

    def test_check_fails_without_header(self):
        self.assertEqual(self.run_generator(small_netlist(), "--check").returncode, 1)

    def test_stops_on_gpio_used_twice(self):
        netlist = small_netlist()
        second = dict(netlist["pins"]["U4"][0], pin="J1-9", no="B10")
        netlist["pins"]["U4"].append(second)
        # B10 needs a name, so that only the double GPIO can stop it.
        script = self.tmp / "src/firmware/tools/gen_pins.py"
        text = script.read_text(encoding="utf-8").replace(
            'ESP32_NAMES = {"B07": "kMainSwitchEnable"}',
            'ESP32_NAMES = {"B07": "kMainSwitchEnable", "B10": "kWatchdogHeartbeat"}')
        script.write_text(text, encoding="utf-8")
        result = self.run_generator(netlist)
        self.assertEqual(result.returncode, 2)
        self.assertIn("used twice", result.stderr)

    def test_stops_on_mcp_bit_used_twice(self):
        netlist = small_netlist()
        netlist["pins"]["U5"].append(dict(netlist["pins"]["U5"][0], no="G09"))
        script = self.tmp / "src/firmware/tools/gen_pins.py"
        text = script.read_text(encoding="utf-8").replace(
            'MCP_NAMES = {"G03": "kCo2Valve"}', 'MCP_NAMES = {"G03": "kCo2Valve", "G09": "kFogger"}')
        script.write_text(text, encoding="utf-8")
        result = self.run_generator(netlist)
        self.assertEqual(result.returncode, 2)
        self.assertIn("used twice", result.stderr)

    def test_stops_on_gpio_with_two_connections(self):
        netlist = small_netlist()
        netlist["pins"]["U4"][0]["no"] = "B07, B10"
        result = self.run_generator(netlist)
        self.assertEqual(result.returncode, 2)
        self.assertIn("more than one connection", result.stderr)

    def test_stops_on_connection_without_name(self):
        netlist = small_netlist()
        netlist["pins"]["U4"][0]["no"] = "B99"
        result = self.run_generator(netlist)
        self.assertEqual(result.returncode, 2)
        self.assertIn("no name for connection", result.stderr)
        self.assertIn("no longer in the table", result.stderr)

    def test_stops_on_unknown_connection_number(self):
        netlist = small_netlist()
        netlist["pins"]["U4"][0]["no"] = "see B07"
        result = self.run_generator(netlist)
        self.assertEqual(result.returncode, 2)
        self.assertIn("unknown connection number", result.stderr)


if __name__ == "__main__":
    unittest.main()
