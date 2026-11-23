---
type: topic
status: current
description: "Firmware of the ESP32-S3 in code: how the folder is laid out (hardware side, logic, unit tests, the pin header generated from the connection table by tools/gen_pins.py), the fixed format of the output on the serial console, and what the firmware does so far."
decisions: [E114, E221, E225]
---
# Firmware

The firmware of the ESP32-S3, C++ on ESP-IDF v6.0.2 (E221). What it must do is in the [firmware requirements](../../software_design/requirements/firmware.md), how to build, test and flash in [`src/CLAUDE.md`](../CLAUDE.md#commands).

## Layout

- `main/`: the hardware side, the only part that uses ESP-IDF. It reads inputs, calls the logic and drives outputs.
- `components/logic/`: the logic in plain C++ without ESP-IDF headers. It builds in the firmware and on the computer (E225).
- `main/include/pins.h`: the ESP32 GPIOs and the MCP23017 bits as constants, **generated** by `tools/gen_pins.py` from `hardware_design/assembly_plan/connections.json`, never edited by hand (issue #237). Each constant names its row and priority of the connection table. After a change to the table, `build.py` runs first, then `gen_pins.py` (how to call it is at the top of the script), and both results are committed. Every firmware build checks it and stops when it is not current. In `test/`, `pins_header_current` fails when the header is not current, and `pins_header_test.py` checks every constant against a second source, the pin named in its connection row, and every name against its function.
- `test/`: unit tests of the logic with GoogleTest on the computer. Every test names the ID of its requirement in its name.
- `sdkconfig.defaults`: the settings that differ from ESP-IDF's defaults, each with its reason. The file `sdkconfig` is generated from it by the build and is not in Git. ESP-IDF generates it only when it is missing: a folder that was built before keeps its old `sdkconfig` when `sdkconfig.defaults` changes, while the CI always starts without one. So the check of the configuration (E225, first for [FW-S18](../../software_design/requirements/firmware.md#fw-s18)) must be a part of every build, also on the computer of the user, and stop it: the firmware that is flashed is built there, not in the CI.

**What it does so far** (D3b): at the start it writes the line `boot start` with its version and the reason of the last reset, and then nothing. It drives no pin, so every load stays off by its hardware and the main switch stays off. esp-matter (E221) comes with the connection to Apple Home.

## Output on the serial console

The serial console (here: the text the firmware writes over the USB port “USB”) mixes the lines of the firmware with those of ESP-IDF and the boot ROM. So that a person and Claude can read and filter them at the breadboard, every line the firmware writes itself has a fixed form ([FW-L09](../../software_design/requirements/firmware.md#fw-l09)):

```
PAL <uptime_ms> <source> <event> <key>=<value> <key>=<value> …
```

- **`PAL`** marks the line as ours: `grep '^PAL '` shows only these lines.
- **`<uptime_ms>`** is the time since the start in milliseconds. The device time is left out on purpose, because it is not always valid ([FW-S28](../../software_design/requirements/firmware.md#fw-s28)); where it matters it is a pair of its own.
- **`<source>`** is the part that writes (e.g. `boot`, `co2`, `alarm`), **`<event>`** what happened (e.g. `start`, `on`, `raise`). Both, like the keys, are made of lowercase letters, digits and `_`.
- **Pairs** `key=value` follow, separated by one space. A key carries its unit as an ending: `_ms`, `_s`, `_c` (°C), `_v`, `_ma`, `_pct`. Numbers have a decimal point. A value has no space and no `=`, an empty value is written as `-`.
- Characters that would break this form are replaced by `_`, words that are too long are cut. If a pair does not fit into the line, it and every pair after it are left out whole and the line ends with `trunc=1`: what is written is complete up to there. A number too large to write is `overflow`. The limits are in FW-L09.
- Alarms and warnings appear as the source `alarm` (e.g. `PAL 81234 alarm raise level=warning id=…`): this is what the criteria of the requirements mean by “visible in the output on the serial console”. The names of the alarms come with the alarm catalog ([#212](https://github.com/Johannes-roth/paludarium/issues/212)).

**Lines so far:**

| Line | When | Pairs |
|---|---|---|
| `boot start` | once at every start | `fw` version of the firmware, `reset` reason of the last reset (`poweron`, `external`, `software`, `panic`, `int_wdt`, `task_wdt`, `wdt`, `brownout`, `usb`, `jtag`, `efuse`, `pwr_glitch`, `cpu_lockup`, …, `unknown` when ESP-IDF cannot tell, the number of ESP-IDF for a reason without a word here) |

Example: `PAL 312 boot start fw=0.1.0 reset=poweron`
