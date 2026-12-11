---
type: topic
status: current
description: "Program of the watchdog (ATtiny85) in code: how the folder is laid out (main.c with the registers, the logic without registers, unit tests with a simulated clock, the pin header generated from the connection table, fuses in the Makefile), how a tick works, how the lockout is stored in the EEPROM, and what the program does (heartbeat, enable, reset of the ESP32, lockout and clearing it)."
decisions: [E45, E75, E145, E199, E222, E225, E240, E241, E244, E245, E246]
---
# Watchdog

The program of the ATtiny85, plain C with avr-gcc and avr-libc, without an Arduino core (E222). What it must do is in the [watchdog requirements](../../software_design/requirements/watchdog.md), why in [watchdog_main_switch](../../hardware_design/watchdog_main_switch.md), how to build, test, set the fuses and flash in [`src/CLAUDE.md`](../CLAUDE.md#commands).

## Layout

| File | What |
|---|---|
| `main.c` | The only file with registers: pins, timer 0, the pin change interrupt at PB2, the EEPROM, the main loop, sleeping in between (E225) |
| `logic/wd_logic.h`, `logic/wd_logic.c` | The logic without registers, also builds on the computer. Every constant and check names its requirement |
| `test/wd_logic_test.cpp` | Unit tests of the logic with GoogleTest and a simulated clock, every test named after its requirement (`WD_01_…`) |
| `test/pins_header_test.py` | Checks `pins.h` against the connection rows |
| `pins.h` | Generated from the connection table by `src/firmware/tools/gen_pins.py` (#256), not edited by hand |
| `Makefile` | Build, unit tests, size, and the fuses of WD-09 with writing, reading back and checking before flashing |

## How a tick works

Timer 0 gives a tick every 250 µs (`WD_TICK_US`). The pin change interrupt counts every change at PB2 and reads the level with it. In every tick the main loop hands the level and the number of changes to `wd_tick()`, together with the level at PB0 read in this tick, and writes the outputs to PB3 and PB4. One change that turns the level is an edge, more than one in a tick is interference: an invalid pulse, and the previous pulse for the spacing of the next (WD-01, E240). From the second change in a tick the interrupt switches itself off until the next tick, so that interference in the µs range cannot take the CPU from the timer (E145). All times of the logic are counted in ticks, so the unit tests run them with a simulated clock.

## How the lockout is stored

One byte in the EEPROM holds the lockout (WD-07): 0xFF “no lockout”, which is also the erased state of a new ATtiny, 0x00 “locked out”. Every other value counts as a lockout: locking out only turns bits from 1 to 0 and clearing only from 0 to 1, so a write cut off by a power loss leaves the old value, the new one or a mix, and a mix reads as a lockout. It is as if the power had failed just before or just after the write. This holds as long as the bits read the same every time: a bit cut off halfway could be weak and read differently later, then a stored lockout could be lost at a later start. Until it is cleared, the program does not write such a byte again (WD-07: only when locking out and when clearing). The user has accepted this rare case, the code stays as it is (E246).

After every tick `wd_eeprom_write_due()` says whether the byte has to be written, once per lockout and once per clearing. `main.c` only starts the write: it takes a few ms and runs by itself, while timer, interrupt and main loop go on, so no heartbeat is lost. `make flash` erases the EEPROM too and with it a lockout, because the fuse EESAVE is not set. The user has accepted that (E244).

## What it does

- **Heartbeat** (WD-01): a pulse of 2–20 ms that starts at least 100 ms after the start of the previous pulse of any kind counts. It counts at its end.
- **Enable** (WD-04): PB3 goes High with the third valid heartbeat in a row. An invalid pulse, a gap of more than 1 s, the start of an outage, a reset, the own start and clearing the lockout begin the count again.
- **Outage** (WD-02, WD-05): 3 s after the last valid heartbeat that was at least the third in a row, the own start or the end of the reset PB3 goes Low and the counter of interventions rises by one, once per outage. Single valid pulses and two in a row do not restart this time (E241).
- **Reset** (WD-03): 30 s after the same point PB4 is High for 100 ms. Pulses during it never count as heartbeats.
- **Lockout** (WD-06): the logic keeps the age of the last 5 interventions. If the fifth comes within 24 h of the first, PB3 stays Low, also with valid heartbeats and after a power outage (WD-07). The reset of a hanging ESP32 goes on (WD-12).
- **Clearing** (WD-08): PB0 High for 2.5–5 s, then Low. PB3 goes High with the third valid heartbeat after it clears a lockout (WD-04). A High that was there when the ATtiny started does not count, because nobody knows its length. A single Low reading ends the pattern, it needs no minimum length (E246).
- **Counter** (WD-08, E245): the pattern always sets the counter of interventions to zero, also without a lockout. Without a lockout it changes nothing else: the enable stays and nothing is written to the EEPROM.
