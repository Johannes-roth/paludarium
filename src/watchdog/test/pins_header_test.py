#!/usr/bin/env python3
"""Tests of the generated pin header of the watchdog (WD-10, issue #256).

Run by ctest (CMakeLists.txt in this folder, `make test`), or alone:
    python3 src/watchdog/test/pins_header_test.py

1. WD_10_HeaderAgainstRequirement checks every constant of pins.h against
   the row WD-10 of software_design/requirements/watchdog.md, which names the
   port pin of each function ("PB3 enable", "PB2 heartbeat", ...).
2. WD_10_HeaderAgainstConnectionRows checks every constant against the
   columns "From" and "To" of its connection rows ("ATtiny PB3 (Pin 2)"), a
   second source that gen_pins.py does not use, and that every connection
   row at a PB pin has its constant.
3. WD_10_GeneratorStops runs gen_pins.py on small netlists and expects it to
   stop (exit code 2) on a missing or stale name and a port bit used twice,
   and --check to fail (exit code 1) on a stale watchdog header.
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
HEADER = ROOT / "src/watchdog/pins.h"
REQUIREMENTS = ROOT / "software_design/requirements/watchdog.md"
GENERATOR = ROOT / "src/firmware/tools/gen_pins.py"

# The words of WD-10 that name each constant's function, kept here on
# purpose, apart from the names in gen_pins.py.
WD_10_WORDS = {
    "PIN_ENABLE": "enable (output)",
    "PIN_RESET_ESP": "reset of the ESP32 (output)",
    "PIN_HEARTBEAT": "heartbeat (input)",
    "PIN_CLEAR_LOCKOUT": "clear the lockout (input)",
    "PIN_UNUSED": "unused as an output Low",
}

CONSTANT = re.compile(
    r"^/\* (?P<no>[A-Z]\d{2}(?:, [A-Z]\d{2})*) · Pin \d+ · PB(?P<port>\d) · [^\n]*\*/\n"
    r"#define (?P<name>\w+) (?P<value>\d+)$",
    re.MULTILINE,
)


def read_header():
    text = HEADER.read_text(encoding="utf-8")
    return [m.groupdict() for m in CONSTANT.finditer(text)]


def wd_10_row():
    for line in REQUIREMENTS.read_text(encoding="utf-8").splitlines():
        if 'id="wd-10"' in line:
            return line
    raise AssertionError("row WD-10 not found")


class WD_10_HeaderAgainstRequirement(unittest.TestCase):
    def test_every_function_of_wd_10_has_its_constant(self):
        names = {c["name"] for c in read_header()}
        self.assertEqual(names, set(WD_10_WORDS))

    def test_port_bit_matches_wd_10(self):
        row = wd_10_row()
        for c in read_header():
            with self.subTest(name=c["name"]):
                self.assertEqual(c["value"], c["port"], "value and comment of the header differ")
                # WD-10 names the pin right before the function: "PB3 enable (output)".
                self.assertIn(f"PB{c['value']} {WD_10_WORDS[c['name']]}", row)

    def test_no_bit_twice(self):
        values = [c["value"] for c in read_header()]
        self.assertEqual(len(values), len(set(values)))


class WD_10_HeaderAgainstConnectionRows(unittest.TestCase):
    def setUp(self):
        netlist = json.loads(NETLIST.read_text(encoding="utf-8"))
        self.rows = {row["no"]: row for row in netlist["connections"]}
        self.header = read_header()

    def test_bit_matches_every_connection_row(self):
        for c in self.header:
            for no in c["no"].split(", "):
                with self.subTest(name=c["name"], no=no):
                    self.assertIn(no, self.rows, "connection row missing")
                    row = self.rows[no]
                    ports = re.findall(r"ATtiny PB(\d)", row["from"] + " | " + row["to"])
                    self.assertEqual(ports, [c["value"]], f"row {no} names PB {ports}")

    def test_every_attiny_port_row_is_in_the_header(self):
        in_header = {no for c in self.header for no in c["no"].split(", ")}
        for no, row in self.rows.items():
            if re.search(r"ATtiny PB\d", row["from"] + " | " + row["to"]):
                with self.subTest(no=no):
                    self.assertIn(no, in_header)


def small_netlist():
    """A netlist with one pin of each chip."""
    return {
        "table_as_of": "01.01.2026",
        "connections": [],
        "pins": {
            "U4": [{"pin": "J1-8", "name": "GPIO15", "no": "B07", "prio": "2", "function": "Main switch enable (Q2)"}],
            "U5": [{"pin": "21", "name": "GPA0", "no": "G03", "prio": "2", "direction": "Output",
                    "function": "CO2 valve, gate (M1)", "without_signal": "R38 → off"}],
            "U2": [
                {"pin": "1", "name": "PB5 / RESET", "isp": "RESET", "function": "Reset", "direction": "–"},
                {"pin": "2", "name": "PB3", "isp": "–", "function": "Enable main switch (B08) and feedback (B09)",
                 "direction": "Output"},
                {"pin": "4", "name": "GND", "isp": "GND", "function": "GND", "direction": "–"},
            ],
        },
    }


class WD_10_GeneratorStops(unittest.TestCase):
    """gen_pins.py in a copy of the folders it reads and writes."""

    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        (self.tmp / "hardware_design/assembly_plan").mkdir(parents=True)
        (self.tmp / "src/firmware/tools").mkdir(parents=True)
        self.script = self.tmp / "src/firmware/tools/gen_pins.py"
        shutil.copy(GENERATOR, self.script)
        self.set_watchdog_names('{"B08, B09": "PIN_ENABLE"}')

    def set_watchdog_names(self, names):
        text = self.script.read_text(encoding="utf-8")
        text = re.sub(r"ESP32_NAMES = \{.*?\n\}", 'ESP32_NAMES = {"B07": "kMainSwitchEnable"}', text, flags=re.S)
        text = re.sub(r"MCP_NAMES = \{.*?\n\}", 'MCP_NAMES = {"G03": "kCo2Valve"}', text, flags=re.S)
        text = re.sub(r"WATCHDOG_NAMES = \{.*?\n?\}", f"WATCHDOG_NAMES = {names}", text, count=1, flags=re.S)
        self.script.write_text(text, encoding="utf-8")

    def tearDown(self):
        shutil.rmtree(self.tmp)

    def run_generator(self, netlist, *args):
        (self.tmp / "hardware_design/assembly_plan/connections.json").write_text(json.dumps(netlist), encoding="utf-8")
        return subprocess.run([sys.executable, str(self.script), *args], capture_output=True, text=True)

    def header(self):
        return (self.tmp / "src/watchdog/pins.h").read_text(encoding="utf-8")

    def test_small_netlist_is_written_and_current(self):
        self.assertEqual(self.run_generator(small_netlist()).returncode, 0)
        self.assertIn("#define PIN_ENABLE 3\n", self.header())
        # The RESET pin has no connection number: listed, but no constant.
        self.assertIn("PB5 / RESET (pin 1)", self.header())
        self.assertEqual(self.header().count("#define PIN_"), 1)
        self.assertEqual(self.run_generator(small_netlist(), "--check").returncode, 0)

    def test_check_fails_on_stale_watchdog_header(self):
        self.assertEqual(self.run_generator(small_netlist()).returncode, 0)
        netlist = small_netlist()
        netlist["pins"]["U2"][1]["name"] = "PB4"
        result = self.run_generator(netlist, "--check")
        self.assertEqual(result.returncode, 1)
        self.assertIn("src/watchdog/pins.h is not current", result.stderr)

    def test_stops_without_attiny_pinout(self):
        netlist = small_netlist()
        del netlist["pins"]["U2"]
        result = self.run_generator(netlist)
        self.assertEqual(result.returncode, 2)
        self.assertIn("no pinout of U2", result.stderr)

    def test_stops_on_connection_without_name(self):
        netlist = small_netlist()
        netlist["pins"]["U2"][1]["function"] = "Enable main switch (B08)"
        result = self.run_generator(netlist)
        self.assertEqual(result.returncode, 2)
        self.assertIn("no name for connection(s) B08", result.stderr)
        self.assertIn("B08, B09 no longer in the table", result.stderr)

    def test_stops_on_port_bit_used_twice(self):
        netlist = small_netlist()
        netlist["pins"]["U2"].append({"pin": "3", "name": "PB3", "isp": "–",
                                      "function": "Reset of the ESP32 (B12)", "direction": "Output"})
        self.set_watchdog_names('{"B08, B09": "PIN_ENABLE", "B12": "PIN_RESET_ESP"}')
        result = self.run_generator(netlist)
        self.assertEqual(result.returncode, 2)
        self.assertIn("used twice", result.stderr)


if __name__ == "__main__":
    unittest.main()
