---
type: topic
status: current
description: "Firmware of the ESP32-S3 in code: how the folder is laid out (hardware side, logic, unit tests, the pin header generated from the connection table by tools/gen_pins.py, the check of the configuration, the partition table, the matrix library), the fixed format of the output on the serial console, what the firmware does so far (among it the driver of the MCP23017, which sets it up and compares its outputs and configuration, and the control loop with the heartbeat to the watchdog), the display test and the MCP23017 test on the breadboard."
decisions: [E114, E146, E221, E225, E228, E232, E235, E236, E247]
---
# Firmware

The firmware of the ESP32-S3, C++ on ESP-IDF v6.0.2 (E221). What it must do is in the [firmware requirements](../../software_design/requirements/firmware.md), how to build, test and flash in [`src/CLAUDE.md`](../CLAUDE.md#commands).

## Layout

- `main/`: the hardware side, the only part that uses ESP-IDF. It reads inputs, calls the logic and drives outputs.
- `components/logic/`: the logic in plain C++ without ESP-IDF headers. It builds in the firmware and on the computer (E225). For the LED matrix: `matrix_frame` (an image in panel coordinates and where each pixel goes in the library), `matrix_power` (color depth, white balance and brightness, E228, E232, E235) and `matrix_test_images`.
- `components/logic/`, `mcp23017`: the driver of the MCP23017, the set-up at every start ([FW-S05](../../software_design/requirements/firmware.md#fw-s05)), the reading and comparison for every loop cycle ([FW-S27](../../software_design/requirements/firmware.md#fw-s27)) and the outputs. It only detects and reports a deviation. Its directions come from `pins.h`. `main/mcp23017.cpp` connects it to the first I²C bus, `test/simulated_mcp23017.h` is the chip it is tested against.
- `components/logic/`, `control_loop`: the loop cycle of [FW-S06](../../software_design/requirements/firmware.md#fw-s06): read the MCP23017 and compare it, evaluate the rules (none yet: every load off, the circulation pump on), set the outputs, and only then the heartbeat, at most one every 250 ms. A cycle whose reading fails or deviates, or whose outputs cannot be written, sends none: until FW-S25 ([#340](https://github.com/Johannes-roth/paludarium/issues/340)) handles such an error, the watchdog takes over. `main/control_loop.cpp` runs it in a task of its own on the second core and sends the pulse of approx. 5 ms on GPIO16 with the RMT peripheral, started by the cycle: its length holds also while the flash stalls the CPUs (FW-S08). The RMT channel holds one pulse at a time and its interrupt runs on the core of the loop, so that it never overlaps the start of the next pulse and no pulse waits in the driver and goes out late (#389, #394): never raise `trans_queue_depth`, even if ESP-IDF suggests it (`test/heartbeat_rmt_test.py` checks it).
- `components/logic/`, `local_time`: local time with summer time from the POSIX time zone of the configuration (starting value Europe/Berlin) and the next instant of a clock time of the plan, with the rules of [FW-O13](../../software_design/requirements/firmware.md#fw-o13) for the nights of the change of the clock: a fog session in the hour that does not exist is skipped, every other clock time takes effect at its end, a clock time that occurs twice counts once. The daily rhythm (FW-O\*) will ask it; nothing uses `next_clock_time` yet. `main/net.cpp` connects to the Wi-Fi after the first heartbeat (FW-S07) and takes the time by SNTP, `main/rtc.cpp` sets the DS3231 with it ([below](#wi-fi-and-the-time-from-the-network)).
- `components/hub75_dma/`: the library ESP32-HUB75-MatrixPanel-DMA, copied with one patch ([its README](components/hub75_dma/README.md)). Only `main/matrix.cpp` uses it.
- `main/matrix.cpp`: the output layer of the matrix. It starts the DMA output dark and hands OE to it only after at least 10 black images ([led_matrix](../../hardware_design/display_and_controls/led_matrix.md#ready-made-library)), and it sets a shorter OE window before the new image, a longer one after it (#266). `show()` returns only once the DMA output reads the new image and waits for it without a time limit: it must not be called from the control loop.
- `components/pins/include/pins.h`: the ESP32 GPIOs and the MCP23017 bits as constants, **generated** by `tools/gen_pins.py` from `hardware_design/assembly_plan/connections.json`, never edited by hand (issue #237). Each constant names its row and priority of the connection table. After a change to the table, `build.py` runs first, then `gen_pins.py` (how to call it is at the top of the script), and both results are committed. Every firmware build checks it and stops when it is not current. In `test/`, `pins_header_current` fails when the header is not current, and `pins_header_test.py` checks every constant against a second source, the pin named in its connection row, and every name against its function. The same script also writes `src/watchdog/pins.h`, the pins of the ATtiny85 (WD-10, #256): the watchdog build and its `make test` check it the same way (`src/watchdog/test/pins_header_test.py`).
- `tools/check_panic_hook.py`: runs after every link and stops the build when the disassembly does not show that every panic passes the hook of the matrix (FW-S60, #301): the hook missing, not calling `hold_oe_high_on_panic` before the real handler, or ESP-IDF calling the handler past it. What the hook writes to the registers is shown only on the breadboard (keys `p`, `h`, `H`). `test/check_panic_hook_test.py` tests the script, its exit code and its place in the build.
- `tools/check_config.py`: the check of the configuration of [FW-S09](../../software_design/requirements/firmware.md#fw-s09), [FW-S18](../../software_design/requirements/firmware.md#fw-s18) and [FW-H02](../../software_design/requirements/firmware.md#fw-h02) (#315), and of the settings of updates (FW-S23, E253). It runs in every build before the firmware is compiled, on the generated `sdkconfig` (so with `sdkconfig.local` too), and stops it when a setting of these rows is missing (rollback and signed updates included), a console runs on a UART, the partition table has no partition for the core dump or not the two app partitions with `otadata`, or a source file that calls a PWM driver of ESP-IDF (LEDC, MCPWM, sigma-delta) names GPIO15. It reads the source text and knows GPIO15 only by its name from `pins.h`, `GPIO_NUM_15` or `gpio_num = 15`: a GPIO number that reaches a PWM driver through a variable from another file, a cast such as `(gpio_num_t)15` or PWM made another way (RMT, a signal routed with `esp_rom_gpio_connect_out_signal`) is not seen, so a PWM driver is only called in a file that names its pins itself, by their names from `pins.h`. `test/check_config_test.py` tests it.
- `partitions.csv`: the partitions of the flash: two apps of 4 MB each for updates with rollback ([FW-S23](../../software_design/requirements/firmware.md#fw-s23), `ota_0`, `ota_1` and `otadata`, which names the one the bootloader starts) and the core dump of FW-S18 (64 KB: a core dump of the display test with Wi-Fi and BLE running, 13 tasks, took approx. 20 KB on the breadboard, #325). The partition of Matter and Wi-Fi ([AH-S02](../../software_design/requirements/apple_home.md#ah-s02)) changes it with its function; a new table means flashing over USB once ([below](#updates-over-wi-fi)).
- `components/logic/`, `update`: when a new firmware marks itself as valid after an update (FW-S23): after its first own heartbeat and then approx. 10 s of enable at GPB3 without a break, a break starts the 10 s again (E252). `update_receiver`: when the receiver of updates runs, the key and which file it takes (E253). `main/update.cpp` asks the bootloader whether the firmware is pending, writes the mark and runs the receiver ([below](#updates-over-wi-fi)).
- `test/`: unit tests of the logic with GoogleTest on the computer. Every test names the ID of its requirement in its name.
- `sdkconfig.local`: settings of one computer, not in Git, e.g. the display test with its Wi-Fi ([below](#display-test)). `sdkconfig.local.example` shows its content. Like `sdkconfig.defaults` it counts only when `sdkconfig` is generated anew.
- `sdkconfig.defaults`: the settings that differ from ESP-IDF's defaults, each with its reason. The file `sdkconfig` is generated from it by the build and is not in Git. ESP-IDF generates it only when it is missing: a folder that was built before keeps its old `sdkconfig` when `sdkconfig.defaults` changes, while the CI always starts without one. So the check of the configuration (`tools/check_config.py`, above) is a part of every build, also on the computer of the user, and stops it: the firmware that is flashed is built there, not in the CI.

**What it does so far:** a panic halts the ESP32 and writes a core dump to the flash, a timeout of the task watchdog is a panic (FW-S18); without the ATtiny only the reset button (EN) starts it again. At the start it first sets up the MCP23017 with all loads off and the circulation pump on (FW-S05), then it writes the line `boot start` with its version and the reason of the last reset, reads the MCP23017 once and writes what it found, starts the control loop and starts the LED matrix dark (FW-H05) and shows nothing. The control loop reads the MCP23017 in every cycle (FW-S27) and sends the heartbeat (FW-S06), the first one right after the start (FW-S07). The reaction to an error (FW-S25) comes with [#340](https://github.com/Johannes-roth/paludarium/issues/340): until then a reading that fails or deviates stops the heartbeat, and with the ATtiny in its socket the watchdog removes the enable after approx. 3 s and resets the ESP32 after approx. 30 s. Without an MCP23017 it starts all the same and writes `mcp23017 set_up ok=0`, and it sends no heartbeat. Once a computer has been connected to the USB port for approx. 4 s it writes the line again as `boot repeat` (below). It switches no load and no main switch on, so every load and the main switch stay off: besides the matrix and the first I²C bus it drives only GPIO16, the heartbeat. GPIO0 is matrix G1 and is driven from then on: do not press BOOT while the firmware runs. With a Wi-Fi in `sdkconfig.local` it connects after the first heartbeat and sets the DS3231 with the time from the network ([below](#wi-fi-and-the-time-from-the-network)). esp-matter (E221) comes with the connection to Apple Home. In the display test it shows test images ([below](#display-test)), in the MCP23017 test it switches the output of the CO2 valve ([below](#mcp23017-test)).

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
| `mcp23017 reading` | once at every start, after `heartbeat stop reason=mcp23017_reading`, in the MCP23017 test twice a second | `ok` 1 when it is set up, everything was read and nothing deviates (FW-S27), `bus` 0 on an I²C error, `set_up` 0 when the last set-up failed, `inputs` the levels of the inputs as a hexadecimal number, bit 0 = GPA0 to bit 15 = GPB7 (not written when they cannot be trusted) |
| `mcp23017 deviation` | after `mcp23017 reading`, one line per pin that deviates (FW-S27) | `pin` its name, and 1 for what deviates: `level` (GPIO or OLAT), `direction` (IODIR), `pull_up` (GPPU), `polarity` (IPOL, the input reads inverted, E247). Or only `iocon=1` for the register IOCON |
| `heartbeat first` | once, with the first heartbeat after the start (FW-S07) | `stack_free_bytes` the least free stack of the task of the loop so far. The time is that of the pulse |
| `heartbeat stop` | when a loop cycle sends no heartbeat after one that did, or the first cycle sends none (FW-S06) | `reason`: `mcp23017_reading` (the reading failed or deviates, the lines `mcp23017 reading` and `mcp23017 deviation` follow), `mcp23017_write` (the outputs could not be written) or `pulse` (GPIO16 did not take the pulse, e.g. while the interrupt of the previous pulse has not run yet, #389; ESP-IDF then also writes its own line `rmt: … no free transaction descriptor …`, in every cycle while the pulse fails), and `stack_free_bytes` as above |
| `heartbeat resume` | with the first heartbeat after `heartbeat stop` | `stack_free_bytes` as above, now including the lines written at `heartbeat stop` |
| `heartbeat open`, `heartbeat task` | at the start, when the output on GPIO16 or the task of the loop could not be started: no heartbeat | `ok` 0 |
| `mcptest co2_valve_on`, `mcptest restart` | MCP23017 test only, when it switches the output GPA0 on, and just before the software restart | `ok` 1 when the write was acknowledged, `co2_valve` 1 when the output is High |
| `matrix start` | once at every start, after OE is handed to the DMA output | `ok` 1 or 0 (0: the library did not start, OE stays High, the matrix dark), `heap_free_bytes` internal RAM free after the start of the library, with 1 also `depth_bits`, `latch_blanking` (1, E232, in the display test also 2 or 4), `max_oe_clocks` longest OE window at that blanking (30 at 1), `transition_bit` (0 = full binary weighting, E228), `refresh_hz` and `heap_used_bytes` internal RAM the library took at its start (mostly its DMA buffers, #309) |
| `encoder start` | once at every start, after `matrix start` | `ok` 1 or 0 (0: the pulse counter, the input of the push button or the task could not be set up, the encoder then gives no line) |
| `encoder step` | for every detent the encoder is turned, read every 10 ms (FW-H04) | `steps` the detents since the last line, + clockwise (A before B, seen from above), − the other way, more than ±1 when turned fast; `position` the sum since the start. Which way is “forward” is open (#151) |
| `encoder press` | once per press of the push button, on the way down (E59) | `position` as in `encoder step` |
| `rtc start` | once at every start, after `encoder start` (FW-S28) | `answered` 1 when the DS3231 on the second bus gave its status and time, with 1 also `osf` 1 when its oscillator-stop flag is set and `time` its time in UTC (FW-O13; `-` when the registers hold no possible time); `valid` 1 when the time counts as valid, `reminder` 1 when the reminder to replace the coin cell is active, `nvs` 0 when the NVS could not be used |
| `alarm raise level=warning id=i2c2_error` | after every error on the second I²C bus, once the bus is freed (FW-S26) | `errors` the errors since the start. The names of the alarms are provisional until the alarm catalog (#212) |
| `alarm raise level=reminder id=coin_cell` | at the start when the flag of the DS3231 is set and the reminder was not active yet (FW-S28) | none |
| `rtc console` | normal firmware only, once at the start | `ok` 0 when the driver of the USB port or the task could not be started: then the command `coin_cell_replaced` cannot be read |
| `rtc coin_cell_replaced` | normal firmware only, after the console command `coin_cell_replaced` (typed in `idf.py monitor`, then Enter), which stands in for the entry of the web app (WA-E02) until M7 | `reminder` 0, `nvs` 0 when it could not be saved |
| `rtc zone` | once at every start, after `rtc start` (FW-O13) | `ok` 0 when the time zone of the configuration (`CONFIG_PAL_TIME_ZONE`) cannot be read: then there is no local time; `tz` the time zone as configured |
| `wifi off` | normal firmware only, once at the start when `sdkconfig.local` names no Wi-Fi: no Wi-Fi, no time from the network | none |
| `wifi start` | normal firmware only, once, after the first heartbeat (FW-S07): without a heartbeat (e.g. no MCP23017) no Wi-Fi | `ok` 0 when Wi-Fi or SNTP could not be set up |
| `wifi connected` | at every connection to the Wi-Fi, once it has an IP address. The time from the network follows within approx. 5 s | `ip` the address, for updates ([below](#updates-over-wi-fi)) |
| `wifi disconnected` | when a connection is lost. The firmware connects again by itself, the failed attempts give no line | `reason` the number ESP-IDF gives (`wifi_err_reason_t`) |
| `update start` | once at every start, before the control loop starts (FW-S23) | `partition` the app partition that runs (`ota_0` or `ota_1`), `pending` 1 when it is new after an update and waits for its check, `rollback` 0 when the firmware was built without the rollback of the bootloader (`CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE`), `mark_task` 0 when the task that writes the mark could not be started (then the firmware is never marked, the next reset starts the old one) |
| `update valid` | once after an update, approx. 10 s after the first reading of the enable after its first own heartbeat (FW-S23, E252) | `ok` 0 when the mark could not be written, `stack_free` the bytes of its task's stack that were never used |
| `update receiver` | normal firmware only, once after `wifi start ok=1` (FW-S23, E253) | `ok` 1 when the receiver runs; 0 with `reason`: `no_rollback` (built without rollback), `bootloader` (the bootloader on the device cannot roll back: flash everything over USB once), `no_key`, `key_length` (not 16 to 64 characters), `unsigned` (the running firmware is not signed: flash a signed one over USB once) |
| `update begin` | when an update is taken and the writing begins | `partition` the partition written, `bytes` the size of the file |
| `update written` | when the new firmware is complete and checked; the restart follows after 0.5 s | `partition` the one the bootloader starts next |
| `update refused` | when an update is not taken; the running firmware goes on | `reason`: `key`, `pending` (this firmware still waits for its check), `size`, `receive` (the computer stopped sending), `project` (not a firmware of this project), `image` (not a valid image or not signed with the key of the running firmware), `begin`, `write`, `partition`, `boot_partition` |
| `rtc network_time` | after every time from the network: at every connection and then every hour (FW-O13) | `time` the time set in the DS3231, in UTC, `local` the same in local time (`-` with `rtc zone ok=0`), `set` 0 when the DS3231 was not set: after a bus error `alarm raise … i2c2_error` follows and the time is valid all the same (the next time from the network tries again); a time outside 2000-2099 is not taken at all (E9). `valid` 1 when the time counts as valid |
| `disptest start`, `disptest set`, `disptest info` | display test only: at its start, after every key, on `i` | `image` key of the image, `depth_bits` color depth, `oe_clocks` OE window, `wb_r`, `wb_g`, `wb_b` white balance, `blank` latch blanking |
| `disptest restart` | display test only, on `q` and `k` | none |
| `disptest hang` | display test only, on `h`, `H`, `p`, just before the firmware stops | `kind` `task`, `irq` or `panic` |
| `load stats` | display test only, every 10 s and on `i` | `started`, `wifi` 1 when connected, `udp_sent`, `ble_events`, `nvs_writes` (counters since the start) |
| `load heap` | display test only, with every `load stats` | internal RAM (#309): `free_bytes` free now, `min_bytes` the lowest since the start, `block_bytes` the largest free block. It includes about 8 KB of RTC memory that cannot do DMA |
| `load wifi`, `load ble`, `load nvs` | display test only, when a load starts, connects or fails | `connected`, `configured` or `ok`, each 1 or 0 |

Example: `PAL 312 boot start fw=0.1.0 reset=poweron mode=normal`

**Why `boot repeat`** (#236, tested on the breadboard 08.12.2026): after a reset over EN (the button RST, later the watchdog) and at power-on the native USB port signs on to the computer anew. `idf.py monitor` opens it again only after approx. 1–2 s, while the firmware writes `boot start` after approx. 0.1 s: the line is lost. The firmware does not wait for the computer, that would delay the first heartbeat (WD-05). It writes the line again once the computer is back and starts it with an empty line, because the computer may catch the end of a line cut by the reconnect. A reset over EN gives the reason `poweron` on the ESP32-S3, not `external` (E152).

## Wi-Fi and the time from the network

The normal firmware connects to a Wi-Fi only when `sdkconfig.local` names one ([FW-O13](../../software_design/requirements/firmware.md#fw-o13), issue [#346](https://github.com/Johannes-roth/paludarium/issues/346)). The name and the password are only there, never in Git:

```
CONFIG_PAL_WIFI_SSID="name of the Wi-Fi"
CONFIG_PAL_WIFI_PASSWORD="password"
```

Then delete `sdkconfig`, build and flash ([`src/CLAUDE.md`](../CLAUDE.md#commands)). It excludes the display test and the MCP23017 test, which have their own `sdkconfig.local`.

It starts Wi-Fi only after the first heartbeat (FW-S07), never without one, on the first core; the control loop runs on the second and waits for nothing of it (FW-S08). At every connection it takes the time by SNTP from `CONFIG_PAL_NTP_SERVER` (starting value `pool.ntp.org`) and then every hour (`CONFIG_LWIP_SNTP_UPDATE_DELAY`, the build stops above one day), sets the DS3231 with it in UTC and clears its oscillator-stop flag (FW-S28): the time is valid from then on, also after a restart without Wi-Fi. A wrong name or password gives `wifi start ok=1` and then no `wifi connected`.

The clock times of the plan are local time of `CONFIG_PAL_TIME_ZONE`, in the POSIX form (starting value `CET-1CEST,M3.5.0,M10.5.0/3`, Europe/Berlin). The DS3231 and the log keep UTC.

## Updates over Wi-Fi

The flash holds two app partitions ([FW-S23](../../software_design/requirements/firmware.md#fw-s23), issue [#347](https://github.com/Johannes-roth/paludarium/issues/347)). A new firmware written by an update starts as *pending*: it marks itself as valid only after its first own heartbeat and then approx. 10 s of enable at GPB3 without a break, a break starts the 10 s again (E252, `update valid`). If it hangs or its heartbeats are not valid, the watchdog resets it after approx. 30 s, and the bootloader starts the old firmware again; the same holds for any reset before `update valid` (EN, a power cut).

How an update comes is [E253](../../project/decisions.md): the computer sends the file over HTTP in the home Wi-Fi, with a key, and the firmware takes it only when it is signed with the same key as the running one (RSA, the scheme of Secure Boot V2, without eFuses). The bootloader does not check the signature at the start, `esp_ota_end` checks it before the new firmware may start. Whoever has the key and is in the Wi-Fi can send a file, but without the signature key no firmware of their own. The build in the CI and every build without the lines below does not sign: such a firmware runs, but takes no update (`update receiver ok=0 reason=unsigned`).

**Once, to set it up** (on the computer that builds the firmware):

1. A signing key outside the repo, e.g. in `~/paludarium-local/`: `espsecure generate-signing-key --version 2 --scheme rsa3072 ~/paludarium-local/update_signing_key.pem` (after the activation of ESP-IDF). Keep a copy on a second medium: without it, updates go only over USB again, with a new key.
2. In `sdkconfig.local`, with the Wi-Fi ([above](#wi-fi-and-the-time-from-the-network)), never in Git:
   ```
   CONFIG_PAL_UPDATE_KEY="16 to 64 characters"
   CONFIG_SECURE_BOOT_BUILD_SIGNED_BINARIES=y
   CONFIG_SECURE_BOOT_SIGNING_KEY="/Users/<name>/paludarium-local/update_signing_key.pem"
   ```
3. **Over USB** (ATtiny out, E114): delete `sdkconfig`, build and `idf.py -p <port> flash`. It writes the bootloader (with rollback, `CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE` from `sdkconfig.defaults`), the partition table and an empty `otadata`, so the firmware starts from `ota_0`; the NVS stays where it was. A firmware flashed over USB is never pending (`update start … pending=0`). `idf.py app-flash` would keep an old bootloader without rollback: after the next update the line `update receiver ok=0 reason=bootloader` says so.

The console then shows `wifi connected ip=…` and `update receiver ok=1`.

**An update:** build (signed, as above), then

```
curl --data-binary @build/paludarium.bin -H "X-Update-Key: <the key>" http://<ip>/update
```

The answer is `ok, restarting` or `refused: <reason>` (as in `update refused`). The firmware writes it in pieces of 4 KB, each sector erased just before it, so the control loop stalls only briefly (FW-S08), and takes no second update while the new one is still pending. Only a firmware of this project is taken (its name in the image), never send the display test or the MCP23017 test: they have no receiver, after them updates go only over USB.

### Update tests

On the breadboard only, with the ATtiny in its socket (FW-S23, WD-01): two firmwares that must not stay. Build each with one extra line in `sdkconfig.local`, send it as an update and check that the old one runs again:

| Line in `sdkconfig.local` | `boot start … mode=` | What must happen |
|---|---|---|
| `CONFIG_PAL_UPDATE_TEST_HANG=y` | `updtest_hang` | no heartbeat: the watchdog removes the enable after approx. 3 s and resets after approx. 30 s, the bootloader starts the old firmware (`update start partition=<old> pending=0`) |
| `CONFIG_PAL_UPDATE_TEST_PULSE_1MS=y` | `updtest_pulse` | pulses of 1 ms, which the watchdog does not count: as above, no `update valid` |

A good update (without these lines) shows `update start pending=1`, approx. 10 s after the first enable `update valid ok=1` and stays after the next reset. Delete the test line and `sdkconfig` afterwards.

## MCP23017 test

A mode of the firmware for the breadboard (issue [#338](https://github.com/Johannes-roth/paludarium/issues/338)), not for the device: it shows that a software restart switches an output off that was on (FW-S05). The ATtiny must not be in its socket (E114), and no valve hangs on the output, only an LED with 1 kΩ from GPA0 to GND. The MCP23017 is wired as in rows C01 to C06 of the [connection table](../../hardware_design/connection_table.md#connections-c), with R18 and R19.

It runs without the control loop and sends no heartbeat: it uses the driver itself and restarts on purpose.

**Switching it on:** a file `sdkconfig.local` with the single line `CONFIG_PAL_MCP23017_TEST=y`, then as in the display test: delete `sdkconfig`, build and flash. **Back:** delete both files, build and flash (with a Wi-Fi of the normal firmware in it: put its two lines back into `sdkconfig.local` instead of deleting it, [below](#wi-fi-and-the-time-from-the-network)). It excludes the display test.

It repeats by itself: 3 s with GPA0 Low, 3 s with GPA0 High, then a software restart with GPA0 still High. The start sets up the MCP23017, waits 2 s (only in this test, so that the eye can tell the two apart) and goes on with `boot start`.

## Display test

A mode of the firmware for the breadboard (issues [#261](https://github.com/Johannes-roth/paludarium/issues/261), [#269](https://github.com/Johannes-roth/paludarium/issues/269), [#176](https://github.com/Johannes-roth/paludarium/issues/176)), not for the device. It shows the test images of the Arduino sketch [`src/breadboard/display_test/`](../breadboard/display_test/README.md) and takes single keys over the serial console. It drives the matrix and, as the normal firmware, the heartbeat (FW-S06), no load and no main switch. The MCP23017 is set up at the start as always, with all loads off (FW-S05), and read by the control loop. With the load `w` it shows on GPIO16 whether Wi-Fi, BLE and the writes to the NVS hold up the heartbeat (FW-S08, issue [#339](https://github.com/Johannes-roth/paludarium/issues/339)): a gap shows on a logic analyzer, an I²C error during a write to the flash as `heartbeat stop reason=mcp23017_reading`. The ATtiny must not be in its socket (E114).

**Switching it on:** copy `sdkconfig.local.example` to `sdkconfig.local`, put in the name and password of the Wi-Fi (without Wi-Fi the test runs without the Wi-Fi load), delete `sdkconfig`, build and flash ([`src/CLAUDE.md`](../CLAUDE.md#commands)). **Back to the normal firmware:** delete `sdkconfig.local` and `sdkconfig`, build and flash; for its Wi-Fi write a new `sdkconfig.local` with only its two lines ([below](#wi-fi-and-the-time-from-the-network)). `sdkconfig.local` is not in Git, so the password stays on the computer.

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
