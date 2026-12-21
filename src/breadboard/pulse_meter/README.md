---
type: topic
status: current
description: "Arduino sketch that turns the second ESP32 into a pulse meter for breadboard 2 (issue #446), in place of a logic analyzer: wiring, commands, what the lines mean and which requirement each one shows."
decisions: [E111, E241]
---
# Pulse meter (breadboard)

A test tool for the steps of issue [#446](https://github.com/Johannes-roth/paludarium/issues/446) that name a logic analyzer (a device that records when a line is High or Low). The workshop has none (user, 21.12.2026), so the **ESP32 of breadboard 1 listens** to breadboard 2 and prints lengths, gaps and counts. It is **not the firmware** and drives nothing on breadboard 2.

It is precise enough for limits of milliseconds and seconds. It shows no curves: whether an edge is clean needs an oscilloscope.

## Wiring

Everything without power. Each line gets a **series resistor on breadboard 2**, right at the tapped point, then a jumper to breadboard 1. The resistor protects both boards while only one of them has power. Tap only the lines a step needs. An open input picks up interference and prints nonsense: connect the inputs not used to GND of breadboard 1.

| Line | Tap on breadboard 2 | Resistor | ESP32 of breadboard 1 |
|---|---|---|---|
| GND | GND rail | none | GND rail, **first in, last out** |
| Heartbeat | GPIO16 of the ESP32, before R12 | 10 kΩ | GPIO16 |
| Main switch | GPIO15 of the ESP32, before R3 | 10 kΩ | GPIO15 |
| EN | RST of the ESP32 | **100 kΩ** | GPIO4 |
| Enable | ATtiny pin 2 (PB3) | 10 kΩ | GPIO5 |
| Reset by the watchdog | ATtiny pin 3 (PB4) | 10 kΩ | GPIO6 |
| Clear the lockout | MCP23017 pin 8 (GPB7), before R14 | 10 kΩ | GPIO7 |

- **EN with 100 kΩ, not 10 kΩ:** without power the meter pulls its inputs toward GND, and through 10 kΩ it could hold the ESP32 of breadboard 2 in reset.
- **Only 3.3 V lines**, never 5 V or 12 V.
- The matrix can stay connected on breadboard 1, it stays dark (R20 holds OE High). Modules on GPIO4 and 5 (second I²C bus) must be unplugged.
- **On:** breadboard 1 first (5 V supply, then USB), then breadboard 2. **Off** in reverse.

## Setup in the Arduino IDE

- Board package **esp32** by Espressif 3.x, board **ESP32S3 Dev Module**, **USB CDC On Boot: Enabled**. No library needed.
- **Upload before breadboard 2 is plugged into USB.** Two ESP32 look the same to the computer: a sketch on the wrong one would replace the firmware, with the ATtiny in its socket (E114).
- Serial Monitor: **115200** baud. Opening it can restart the meter: open it first and leave it open.

**Check the meter first:** a jumper from GPIO18 to GPIO16 of breadboard 1, nothing else on GPIO16, send `t`, after approx. 10 s `z`, after another 10 s `i`. Expected: `length_ms` approx. 5.00, `spacing_ms` approx. 250.0, `invalid=0`, `gaps_over_1s=0`. Send `t` again and take the jumper out.

## Commands

| Command | What |
|---|---|
| `i` | summary, also every 10 min by itself |
| `z` | counters to zero |
| `t` | test pulses at GPIO18 on or off |
| `h` | the list |

## What the lines mean

Every measured line starts with `MET` and the time in ms since the start of the meter; `pulse meter start` and the answers to commands do not. A value of `-1` means: not measured, either not yet or not since the last reset over EN. Healthy heartbeats print nothing, they are in the summary.

| Line | Meaning | Expected |
|---|---|---|
| `start first_ms` / `third_ms` / `enable_ms` | from the release of EN to the first heartbeat, the third in a row, the enable. For `enable_ms` **hold RST for at least 4 s**: after a shorter reset the watchdog still enables ([WD-02](../../../software_design/requirements/watchdog.md#wd-02)) and the line does not come | first below 1500 ([FW-S07](../../../software_design/requirements/firmware.md#fw-s07)), enable right after the third ([WD-04](../../../software_design/requirements/watchdog.md#wd-04)) |
| `heartbeat invalid` | a pulse the watchdog must not count: length or spacing outside [WD-01](../../../software_design/requirements/watchdog.md#wd-01) | none |
| `heartbeat missing`, then `heartbeat gap_ms` | more than 1 s from one valid heartbeat to the next; the second line gives the full length once they are back. `since_release_ms`: after a reset the first heartbeat is more than 1.5 s late | none in normal operation ([FW-S08](../../../software_design/requirements/firmware.md#fw-s08)) |
| `en low=1` | reset over EN, `since_heartbeat_ms` is the time since the last heartbeat | approx. 30000 when the watchdog resets ([WD-03](../../../software_design/requirements/watchdog.md#wd-03)) |
| `enable on=0` / `on=1` | the enable changes; `row` = valid heartbeats in a row up to the last one | off approx. 3000 after the last heartbeat ([WD-02](../../../software_design/requirements/watchdog.md#wd-02)) |
| `reset_pulse length_ms` | PB4 | approx. 100 ([WD-03](../../../software_design/requirements/watchdog.md#wd-03)) |
| `clear_pattern length_ms` | GPB7, `in_window=1` between 2.5 and 5 s | `in_window=1` ([WD-08](../../../software_design/requirements/watchdog.md#wd-08)) |
| `main_switch on=0 was_on_ms` | how long GPIO15 was High, e.g. in the self-test | – |
| `summary …` | counts, smallest and largest length and spacing | in normal operation, after `z`: `valid` approx. 4 per second, `invalid=0`, `gaps_over_1s=0`, `resets=0`, `enable_losses=0`, `lost_edges=0`. **All of them count:** a reset ends a running gap, so it shows only in `resets`, and a loose heartbeat line only in `valid` |

- **A restart without EN** (software restart, update) shows as an ordinary gap.
- `interference` counts spikes too short to measure, at EN every Low below 1 ms. For the heartbeat it should be 0 too: the ATtiny may take a spike for a pulse and not count the heartbeat after it (WD-01), the meter does count it. With many of them check GND and the jumpers.
- `lost_edges` above 0: the meter could not keep up, the counts are not reliable.
- **Over 24 h** (FW-S08): connect heartbeat, enable and EN. Expected at the end: `valid` approx. 320 000 to 346 000 (every 250 to 270 ms) and the zeros of the summary above, above all `enable_losses=0`. Send `z` at the start, keep the computer awake (`caffeinate -i` in a terminal) and the Serial Monitor open. The counters are in the memory of the meter: if it restarts (line `pulse meter start`), the measurement starts again.

The logic is in `pulse_meter_logic.h`, its tests in [`src/firmware/test/pulse_meter_test.cpp`](../../firmware/test/pulse_meter_test.cpp).
