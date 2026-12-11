---
type: topic
status: current
description: "Firmware of the ESP32-S3 in code: how the folder is laid out (hardware side, logic, unit tests, the pin header generated from the connection table by tools/gen_pins.py, the check of the configuration, the partition table, the matrix library), the fixed format of the output on the serial console, what the firmware does so far (among it the driver of the MCP23017, which sets it up and compares its outputs and configuration), the display test and the MCP23017 test on the breadboard."
decisions: [E114, E146, E221, E225, E228, E232, E235, E236, E247]
---
# Firmware

The firmware of the ESP32-S3, C++ on ESP-IDF v6.0.2 (E221). What it must do is in the [firmware requirements](../../software_design/requirements/firmware.md), how to build, test and flash in [`src/CLAUDE.md`](../CLAUDE.md#commands).

## Layout

- `main/`: the hardware side, the only part that uses ESP-IDF. It reads inputs, calls the logic and drives outputs.
- `components/logic/`: the logic in plain C++ without ESP-IDF headers. It builds in the firmware and on the computer (E225). For the LED matrix: `matrix_frame` (an image in panel coordinates and where each pixel goes in the library), `matrix_power` (color depth, white balance and brightness, E228, E232, E235) and `matrix_test_images`.
- `components/logic/`, `mcp23017`: the driver of the MCP23017, the set-up at every start ([FW-S05](../../software_design/requirements/firmware.md#fw-s05)), the reading and comparison for every loop cycle ([FW-S27](../../software_design/requirements/firmware.md#fw-s27)) and the outputs. It only detects and reports a deviation. Its directions come from `pins.h`. `main/mcp23017.cpp` connects it to the first I²C bus, `test/simulated_mcp23017.h` is the chip it is tested against.
- `components/hub75_dma/`: the library ESP32-HUB75-MatrixPanel-DMA, copied with one patch ([its README](components/hub75_dma/README.md)). Only `main/matrix.cpp` uses it.
- `main/matrix.cpp`: the output layer of the matrix. It starts the DMA output dark and hands OE to it only after at least 10 black images ([led_matrix](../../hardware_design/display_and_controls/led_matrix.md#ready-made-library)), and it sets a shorter OE window before the new image, a longer one after it (#266). `show()` returns only once the DMA output reads the new image and waits for it without a time limit: it must not be called from the control loop.
- `components/pins/include/pins.h`: the ESP32 GPIOs and the MCP23017 bits as constants, **generated** by `tools/gen_pins.py` from `hardware_design/assembly_plan/connections.json`, never edited by hand (issue #237). Each constant names its row and priority of the connection table. After a change to the table, `build.py` runs first, then `gen_pins.py` (how to call it is at the top of the script), and both results are committed. Every firmware build checks it and stops when it is not current. In `test/`, `pins_header_current` fails when the header is not current, and `pins_header_test.py` checks every constant against a second source, the pin named in its connection row, and every name against its function. The same script also writes `src/watchdog/pins.h`, the pins of the ATtiny85 (WD-10, #256): the watchdog build and its `make test` check it the same way (`src/watchdog/test/pins_header_test.py`).
- `tools/check_panic_hook.py`: runs after every link and stops the build when the disassembly does not show that every panic passes the hook of the matrix (FW-S60, #301): the hook missing, not calling `hold_oe_high_on_panic` before the real handler, or ESP-IDF calling the handler past it. What the hook writes to the registers is shown only on the breadboard (keys `p`, `h`, `H`). `test/check_panic_hook_test.py` tests the script, its exit code and its place in the build.
- `tools/check_config.py`: the check of the configuration of [FW-S09](../../software_design/requirements/firmware.md#fw-s09), [FW-S18](../../software_design/requirements/firmware.md#fw-s18) and [FW-H02](../../software_design/requirements/firmware.md#fw-h02) (#315). It runs in every build before the firmware is compiled, on the generated `sdkconfig` (so with `sdkconfig.local` too), and stops it when a setting of the three rows is missing, a console runs on a UART, the partition table has no partition for the core dump, or a source file that calls a PWM driver of ESP-IDF (LEDC, MCPWM, sigma-delta) names GPIO15. It reads the source text and knows GPIO15 only by its name from `pins.h`, `GPIO_NUM_15` or `gpio_num = 15`: a GPIO number that reaches a PWM driver through a variable from another file, a cast such as `(gpio_num_t)15` or PWM made another way (RMT, a signal routed with `esp_rom_gpio_connect_out_signal`) is not seen, so a PWM driver is only called in a file that names its pins itself, by their names from `pins.h`. `test/check_config_test.py` tests it.
- `partitions.csv`: the partitions of the flash, for now one app (4 MB) and the core dump of FW-S18 (64 KB: a core dump of the display test with Wi-Fi and BLE running, 13 tasks, took approx. 20 KB on the breadboard, #325). The two app partitions for updates ([FW-S23](../../software_design/requirements/firmware.md#fw-s23)) and the partition of Matter and Wi-Fi ([AH-S02](../../software_design/requirements/apple_home.md#ah-s02)) change it with their functions; a new table means flashing over USB once.
- `test/`: unit tests of the logic with GoogleTest on the computer. Every test names the ID of its requirement in its name.
- `sdkconfig.local`: settings of one computer, not in Git, e.g. the display test with its Wi-Fi ([below](#display-test)). `sdkconfig.local.example` shows its content. Like `sdkconfig.defaults` it counts only when `sdkconfig` is generated anew.
- `sdkconfig.defaults`: the settings that differ from ESP-IDF's defaults, each with its reason. The file `sdkconfig` is generated from it by the build and is not in Git. ESP-IDF generates it only when it is missing: a folder that was built before keeps its old `sdkconfig` when `sdkconfig.defaults` changes, while the CI always starts without one. So the check of the configuration (`tools/check_config.py`, above) is a part of every build, also on the computer of the user, and stops it: the firmware that is flashed is built there, not in the CI.

**What it does so far:** a panic halts the ESP32 and writes a core dump to the flash, a timeout of the task watchdog is a panic (FW-S18); without the ATtiny only the reset button (EN) starts it again. At the start it first sets up the MCP23017 with all loads off and the circulation pump on (FW-S05), then it writes the line `boot start` with its version and the reason of the last reset, reads the MCP23017 once and writes what it found, and starts the LED matrix dark (FW-H05) and shows nothing. The reading in every loop cycle (FW-S27) comes with the control loop ([#339](https://github.com/Johannes-roth/paludarium/issues/339)), the reaction to an error (FW-S25) with [#340](https://github.com/Johannes-roth/paludarium/issues/340). Without an MCP23017 it starts all the same and writes `mcp23017 set_up ok=0`. Once a computer has been connected to the USB port for approx. 4 s it writes the line again as `boot repeat` (below). It switches no output on and drives no other pin, so every load and the main switch stay off. GPIO0 is matrix G1 and is driven from then on: do not press BOOT while the firmware runs. esp-matter (E221) comes with the connection to Apple Home. In the display test it shows test images ([below](#display-test)), in the MCP23017 test it switches the output of the CO2 valve ([below](#mcp23017-test)).

## Output on the serial console

The serial console (here: the text the firmware writes over the USB port “USB”) mixes the lines of the firmware with those of ESP-IDF and the boot ROM. So that a person and Claude can read and filter them at the breadboard, every line the firmware writes itself has a fixed form ([FW-L09](../../software_design/requirements/firmware.md#fw-l09)):

```
PAL <uptime_ms> <source> <event> <key>=<value> <key>=<value> …
```

- **`PAL`** marks the line as ours: `grep '^PAL '` shows only these lines.
- **`<uptime_ms>`** is the time since the start in milliseconds. The device time is left out on purpose, because it is not always valid ([FW-S28](../../software_design/requirements/firmware.md#fw-s28)); where it matters it is a pair of its own.
- **`<source>`** is the part that writes (e.g. `boot`, `co2`, `alarm`), **`<event>`** what happened (e.g. `start`, `on`, `raise`). Both, like the keys, are made of lowercase letters, digits and `_`.
- **Pairs** `key=value` follow, separated by one space. A key carries its unit as an ending: `_ms`, `_s`, `_c` (°C), `_v`, `_ma`, `_pct`, `_bytes`. Numbers have a decimal point. A value has no space and no `=`, an empty value is written as `-`.
- Characters that would break this form are replaced by `_`, words that are too long are cut. If a pair does not fit into the line, it and every pair after it are left out whole and the line ends with `trunc=1`: what is written is complete up to there. A number too large to write is `overflow`. The limits are in FW-L09.
- **One exception:** before `boot repeat` the firmware writes an empty line, so that the line starts on a line of its own after the end of a line cut by the reconnect of the USB port (#236, decided by the user 08.12.2026). An empty line carries nothing, `grep '^PAL '` leaves it out.
- Alarms and warnings appear as the source `alarm` (e.g. `PAL 81234 alarm raise level=warning id=…`): this is what the criteria of the requirements mean by “visible in the output on the serial console”. The names of the alarms come with the alarm catalog ([#212](https://github.com/Johannes-roth/paludarium/issues/212)).

**Lines so far:**

| Line | When | Pairs |
|---|---|---|
| `boot start` | once at every start | `mode` `normal`, `disptest` (display test, below) or `mcptest` (MCP23017 test, below), `fw` version of the firmware, `reset` reason of the last reset (`poweron`, `external`, `software`, `panic`, `int_wdt`, `task_wdt`, `wdt`, `brownout`, `usb`, `jtag`, `efuse`, `pwr_glitch`, `cpu_lockup`, …, `unknown` when ESP-IDF cannot tell, the number of ESP-IDF for a reason without a word here) |
| `boot repeat` | once per connection of a computer to the USB port, when it has lasted approx. 4 s, the first connection after the start included: a computer connected the whole time sees `boot start` and `boot repeat` (#236) | the same as `boot start`, `<uptime_ms>` is the time of the repeat |
| `mcp23017 set_up` | once at every start | `ok` 1 or 0 (0: an I²C error, e.g. no MCP23017 connected, it is not set up) |
| `mcp23017 reading` | once at every start, in the MCP23017 test twice a second | `ok` 1 when it is set up, everything was read and nothing deviates (FW-S27), `bus` 0 on an I²C error, `set_up` 0 when the last set-up failed, `inputs` the levels of the inputs as a hexadecimal number, bit 0 = GPA0 to bit 15 = GPB7 (not written when they cannot be trusted) |
| `mcp23017 deviation` | after `mcp23017 reading`, one line per pin that deviates (FW-S27) | `pin` its name, and 1 for what deviates: `level` (GPIO or OLAT), `direction` (IODIR), `pull_up` (GPPU), `polarity` (IPOL, the input reads inverted, E247). Or only `iocon=1` for the register IOCON |
| `mcptest co2_valve_on`, `mcptest restart` | MCP23017 test only, when it switches the output GPA0 on, and just before the software restart | `ok` 1 when the write was acknowledged, `co2_valve` 1 when the output is High |
| `matrix start` | once at every start, after OE is handed to the DMA output | `ok` 1 or 0 (0: the library did not start, OE stays High, the matrix dark), `heap_free_bytes` internal RAM free after the start of the library, with 1 also `depth_bits`, `latch_blanking` (1, E232, in the display test also 2 or 4), `max_oe_clocks` longest OE window at that blanking (30 at 1), `transition_bit` (0 = full binary weighting, E228), `refresh_hz` and `heap_used_bytes` internal RAM the library took at its start (mostly its DMA buffers, #309) |
| `encoder start` | once at every start, after `matrix start` | `ok` 1 or 0 (0: the pulse counter, the input of the push button or the task could not be set up, the encoder then gives no line) |
| `encoder step` | for every detent the encoder is turned, read every 10 ms (FW-H04) | `steps` the detents since the last line, + clockwise (A before B, seen from above), − the other way, more than ±1 when turned fast; `position` the sum since the start. Which way is “forward” is open (#151) |
| `encoder press` | once per press of the push button, on the way down (E59) | `position` as in `encoder step` |
| `disptest start`, `disptest set`, `disptest info` | display test only: at its start, after every key, on `i` | `image` key of the image, `depth_bits` color depth, `oe_clocks` OE window, `wb_r`, `wb_g`, `wb_b` white balance, `blank` latch blanking |
| `disptest restart` | display test only, on `q` and `k` | none |
| `disptest hang` | display test only, on `h`, `H`, `p`, just before the firmware stops | `kind` `task`, `irq` or `panic` |
| `load stats` | display test only, every 10 s and on `i` | `started`, `wifi` 1 when connected, `udp_sent`, `ble_events`, `nvs_writes` (counters since the start) |
| `load heap` | display test only, with every `load stats` | internal RAM (#309): `free_bytes` free now, `min_bytes` the lowest since the start, `block_bytes` the largest free block. It includes about 8 KB of RTC memory that cannot do DMA |
| `load wifi`, `load ble`, `load nvs` | display test only, when a load starts, connects or fails | `connected`, `configured` or `ok`, each 1 or 0 |

Example: `PAL 312 boot start fw=0.1.0 reset=poweron mode=normal`

**Why `boot repeat`** (#236, tested on the breadboard 08.12.2026): after a reset over EN (the button RST, later the watchdog) and at power-on the native USB port signs on to the computer anew. `idf.py monitor` opens it again only after approx. 1–2 s, while the firmware writes `boot start` after approx. 0.1 s: the line is lost. The firmware does not wait for the computer, that would delay the first heartbeat (WD-05). It writes the line again once the computer is back and starts it with an empty line, because the computer may catch the end of a line cut by the reconnect. A reset over EN gives the reason `poweron` on the ESP32-S3, not `external` (E152).

## MCP23017 test

A mode of the firmware for the breadboard (issue [#338](https://github.com/Johannes-roth/paludarium/issues/338)), not for the device: it shows that a software restart switches an output off that was on (FW-S05). The ATtiny must not be in its socket (E114), and no valve hangs on the output, only an LED with 1 kΩ from GPA0 to GND. The MCP23017 is wired as in rows C01 to C06 of the [connection table](../../hardware_design/connection_table.md#connections-c), with R18 and R19.

**Switching it on:** a file `sdkconfig.local` with the single line `CONFIG_PAL_MCP23017_TEST=y`, then as in the display test: delete `sdkconfig`, build and flash. **Back:** delete both files, build and flash. It excludes the display test.

It repeats by itself: 3 s with GPA0 Low, 3 s with GPA0 High, then a software restart with GPA0 still High. The start sets up the MCP23017, waits 2 s (only in this test, so that the eye can tell the two apart) and goes on with `boot start`.

## Display test

A mode of the firmware for the breadboard (issues [#261](https://github.com/Johannes-roth/paludarium/issues/261), [#269](https://github.com/Johannes-roth/paludarium/issues/269), [#176](https://github.com/Johannes-roth/paludarium/issues/176)), not for the device. It shows the test images of the Arduino sketch [`src/breadboard/display_test/`](../breadboard/display_test/README.md) and takes single keys over the serial console. It drives only the matrix: no load, no main switch, no heartbeat. The MCP23017 is set up at the start as always, with all loads off (FW-S05). The ATtiny must not be in its socket (E114).

**Switching it on:** copy `sdkconfig.local.example` to `sdkconfig.local`, put in the name and password of the Wi-Fi (without Wi-Fi the test runs without the Wi-Fi load), delete `sdkconfig`, build and flash ([`src/CLAUDE.md`](../CLAUDE.md#commands)). **Back to the normal firmware:** delete `sdkconfig.local` and `sdkconfig`, build and flash. `sdkconfig.local` is not in Git, so the password stays on the computer.

At the start it shows image 6 at 4 OE clocks. Keys, in the monitor of `idf.py` ([`src/CLAUDE.md`](../CLAUDE.md#commands)), each without Enter:

| Key | What |
|---|---|
| `0`–`9` | the images of the sketch: `0` black, `1` white, `2` red, `3` green, `4` blue, `5` checkerboard, `6` frame with colored corners, `7` grayscale ramps, `8` running column and row, `9` typical image |
| `s` | dim UI states (#269): white at 255, 194 and 122 (steps 15, 8 and 3 at 4 bits, chosen when the firmware had 4 bits) from left to right, above as blocks, below as strokes one pixel wide as in a font |
| `f` | fades (#269), as *Test image › View › Fades* in the [click prototype](../hmi_prototype/README.md): bands of white, orange 255 / 128 / 0 and blue, the upper four rows a ramp from full on the left to 0 on the right, the lower four fading in time: 0.5 s full, 2 s to black, 0.5 s black, again |
| `k` | next latch blanking, 1 → 2 → 4 → 1 clocks at each end of a row (#263), for comparisons, with a restart: the library takes it only at its start. The line `matrix start` shows it with the longest OE window (30, 28 or 24 of 32), `disptest set` as `blank`. It stays until the power is off or until `k` again (after a reset over EN: see `matrix start`). The device always runs with 1 (E232, `kLatchBlanking`) |
| `+` `-` `l` `m` `x` | OE window one clock longer or shorter, lowest (1), middle (half the maximum), maximum (30 of 32 at blanking 1, 28 at 2, 24 at 4). No current limit (E234) |
| `r` `R`, `g` `G`, `b` `B` | white balance of red, green, blue weaker or stronger by 5 (of 255) |
| `w` | starts the load as Matter brings it: Wi-Fi connected with about 1.1 Mbit/s to the router, BLE advertising every 20 ms and scanning, one write to the NVS per second. Stays on until the next restart |
| `i` | info: state of the matrix and counters of the load |
| `q` | restart |
| `h` | the firmware hangs (#176): a loop that never gives the core back, interrupts on. Whether the DMA output runs on by itself is what the test shows. After 5 s the task watchdog of ESP-IDF reports it, with the settings below as a panic |
| `H` | the firmware hangs with interrupts off on its core (#176): after 0.3 s the interrupt watchdog of ESP-IDF triggers a panic |
| `p` | panic at once (#176), as a crash |

As in the device (FW-S18, `sdkconfig.defaults`) a panic halts the ESP32 after the core dump and a timeout of the task watchdog is a panic, so `h`, `H` and `p` all end in a halted ESP32. Without the ATtiny nothing restarts it: back with the reset button (EN). The build stops when `sdkconfig.local` changes these settings (`tools/check_config.py`), so the restart after a panic can no longer be chosen for the display test. If a single row stays lit brightly after the key (64 times brighter than in operation, led_matrix.md "Safe state on crash"), press EN at once: start these keys at a small OE window. The halt holds for every panic of the display test, not only for these keys, also in a long run that nobody watches (e.g. the load `w`): FW-S60 drives the matrix dark first, also with the core dump (led_matrix.md "Safe state on crash", #325). **Reading the core dump:** after the restart (EN) end the monitor and run `idf.py -p <port> coredump-info` in `src/firmware` with the same build: it shows the crashed task, the reason (e.g. `abort()`, `InterruptWDTTimoutCPU0`) and every task with its stack. At the start the firmware writes `Core dump data checksum is correct` and the size when one is in the flash; after a reset over EN these lines are lost like `boot start`.

**Not guarded (E236):** a forgotten `sdkconfig.local` with the display test builds a firmware that never leaves it. Only the line `boot start … mode=disptest` and test image 6 show it.

Every key writes a line `disptest set` with the OE window and the white balance (table above). Settings are not kept over a restart, except the latch blanking of `k`: the white balance found by eye goes into `kWhiteBalance` in `matrix_power.h` (E228).
