---
type: topic
status: current
description: "Program of the watchdog (ATtiny85) in code: how the folder is laid out (main.c with the registers, the logic without registers, unit tests with a simulated clock, the pin header generated from the connection table, fuses in the Makefile), how a tick works, and what the program does so far (heartbeat, enable, reset of the ESP32; the lockout follows)."
decisions: [E145, E222, E225, E240, E241]
---
# Watchdog

The program of the ATtiny85, plain C with avr-gcc and avr-libc, without an Arduino core (E222). What it must do is in the [watchdog requirements](../../software_design/requirements/watchdog.md), why in [watchdog_main_switch](../../hardware_design/watchdog_main_switch.md), how to build, test, set the fuses and flash in [`src/CLAUDE.md`](../CLAUDE.md#commands).

## Layout

| File | What |
|---|---|
| `main.c` | The only file with registers: pins, timer 0, the pin change interrupt at PB2, the main loop, sleeping in between (E225) |
| `logic/wd_logic.h`, `logic/wd_logic.c` | The logic without registers, also builds on the computer. Every constant and check names its requirement |
| `test/wd_logic_test.cpp` | Unit tests of the logic with GoogleTest and a simulated clock, every test named after its requirement (`WD_01_…`) |
| `test/pins_header_test.py` | Checks `pins.h` against the connection rows |
| `pins.h` | Generated from the connection table by `src/firmware/tools/gen_pins.py` (#256), not edited by hand |
| `Makefile` | Build, unit tests, size, and the fuses of WD-09 with writing, reading back and checking before flashing |

## How a tick works

Timer 0 gives a tick every 250 µs (`WD_TICK_US`). The pin change interrupt counts every change at PB2 and reads the level with it. In every tick the main loop hands the level and the number of changes to `wd_tick()` and writes the outputs to PB3 and PB4. One change that turns the level is an edge, more than one in a tick is interference: an invalid pulse, and the previous pulse for the spacing of the next (WD-01, E240). From the second change in a tick the interrupt switches itself off until the next tick, so that interference in the µs range cannot take the CPU from the timer (E145). All times of the logic are counted in ticks, so the unit tests run them with a simulated clock.

## What it does so far

- **Heartbeat** (WD-01): a pulse of 2–20 ms that starts at least 100 ms after the start of the previous pulse of any kind counts. It counts at its end.
- **Enable** (WD-04): PB3 goes High with the third valid heartbeat in a row. An invalid pulse, a gap of more than 1 s, the start of an outage, a reset and the own start begin the count again.
- **Outage** (WD-02, WD-05): 3 s after the last valid heartbeat that was at least the third in a row, the own start or the end of the reset PB3 goes Low and the counter of interventions rises by one, once per outage. Single valid pulses and two in a row do not restart this time (E241).
- **Reset** (WD-03): 30 s after the same point PB4 is High for 100 ms. Pulses during it never count as heartbeats.
- **Not yet:** the lockout after 5 interventions in 24 h, its EEPROM and clearing it at PB0 (WD-06 to WD-08, WD-12, #337). PB0 is an input that is not read yet.
