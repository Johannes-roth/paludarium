---
type: topic
status: current
description: "Program of the watchdog (ATtiny85) in code: how the folder is laid out (main.c with the registers, the logic without registers, unit tests with a simulated clock, the pin header generated from the connection table, fuses in the Makefile, the check of the built program and the fuses against WD-09 to WD-13), how a tick works, why the Leonardo is unplugged right after flashing, how the lockout is stored in the EEPROM, how the internal watchdog timer guards the program and how its test builds for the breadboard work, and what the program does (heartbeat, enable, reset of the ESP32, lockout and clearing it)."
decisions: [E45, E75, E145, E199, E222, E225, E240, E241, E242, E243, E244, E245, E246, E262]
---
# Watchdog

The program of the ATtiny85, plain C with avr-gcc and avr-libc, without an Arduino core (E222). What it must do is in the [watchdog requirements](../../software_design/requirements/watchdog.md), why in [watchdog_main_switch](../../hardware_design/watchdog_main_switch.md), how to build, test, set the fuses and flash in [`src/CLAUDE.md`](../CLAUDE.md#commands).

## Layout

| File | What |
|---|---|
| `main.c` | The only file with registers: the watchdog timer of the ATtiny, pins, timer 0, the pin change interrupt at PB2, the EEPROM, the main loop, sleeping in between (E225) |
| `logic/wd_logic.h`, `logic/wd_logic.c` | The logic without registers, also builds on the computer. Every constant and check names its requirement |
| `test/wd_logic_test.cpp` | Unit tests of the logic with GoogleTest and a simulated clock, every test named after its requirement (`WD_01_…`) |
| `test/pins_header_test.py` | Checks `pins.h` against the connection rows |
| `pins.h` | Generated from the connection table by `src/firmware/tools/gen_pins.py` (#256), not edited by hand |
| `tools/check_build.py` | Checks the built program and the fuses against the rows of WD-09 to WD-13 before the hex or the fuses are written (#378, #383), with a self-test in `make test` |
| `Makefile` | Build, the check of the built program, unit tests, size, the fuses of WD-09 with writing, reading back and checking before flashing, and the test builds of WD-13 |

## How a tick works

Timer 0 gives a tick every 250 µs (`WD_TICK_US`). The pin change interrupt counts every change at PB2 and reads the level with it. In every tick the main loop hands the level and the number of changes to `wd_tick()`, together with the level at PB0 read in this tick, and writes the outputs to PB3 and PB4. One change that turns the level is an edge, more than one in a tick is interference: an invalid pulse, and the previous pulse for the spacing of the next (WD-01, E240). From the second change in a tick the interrupt switches itself off until the next tick, so that interference in the µs range cannot take the CPU from the timer (E145). All times of the logic are counted in ticks, so the unit tests run them with a simulated clock.

## How the lockout is stored

One byte in the EEPROM holds the lockout (WD-07): 0xFF “no lockout”, which is also the erased state of a new ATtiny, 0x00 “locked out”. Every other value counts as a lockout: locking out only turns bits from 1 to 0 and clearing only from 0 to 1, so a write cut off by a power loss leaves the old value, the new one or a mix, and a mix reads as a lockout. It is as if the power had failed just before or just after the write. This holds as long as the bits read the same every time: a bit cut off halfway could be weak and read differently later, then a stored lockout could be lost at a later start. Until it is cleared, the program does not write such a byte again (WD-07: only when locking out and when clearing). The user has accepted this rare case, the code stays as it is (E246).

After every tick `wd_eeprom_write_due()` says whether the byte has to be written, once per lockout and once per clearing. `main.c` only starts the write: it takes a few ms and runs by itself, while timer, interrupt and main loop go on, so no heartbeat is lost. `make flash` erases the EEPROM too and with it a lockout, because the fuse EESAVE is not set. The user has accepted that (E244).

## The fuses

`make fuses` writes them and reads them back, `make flash` writes the program only to an ATtiny whose fuses match (WD-09):

| Fuse | Value | What |
|---|---|---|
| low | 0xE2 | internal oscillator at 8 MHz, CKDIV8 off |
| high | 0xCD | brown-out detection at 2.7 V (BODLEVEL 101), watchdog timer always on (WDTON, WD-13), EEPROM not kept on a chip erase (EESAVE off, E244), ISP on, RESET stays the reset pin |
| extended | 0xFF | no self-programming, no bootloader (WD-11) |

An ATtiny that got the fuses before WD-13 (high 0xDD, without WDTON) no longer matches: `make flash` refuses it until `make fuses` has written them again.

## Flashing

On the Leonardo with the sketch ArduinoISP (E239), avrdude type `stk500v1` (E262), commands in [`src/CLAUDE.md`](../CLAUDE.md#commands). After the last `make flash` or `make flash-hang-test` unplug the Leonardo at once or take the ATtiny out of it: there the ATtiny has power but no heartbeats, so it pulses the reset of the ESP32 at PB4 about every 30 s (WD-03), every outage counts as an intervention (WD-02), and after the fifth, approx. 2 min after the flashing, it locks out and stores the lockout (WD-06, WD-07). That is intended, not a fault: the lockout is cleared by the pattern at PB0 (WD-08) or by a new `make flash`, which erases the EEPROM (E244).

## The watchdog timer of the ATtiny

If the program of the ATtiny itself hangs, its internal watchdog timer resets it after approx. 250 ms (WD-13, E242). The fuse WDTON keeps the timer on from every start, so no faulty program can switch it off. The first step of `main()` sets the time to 250 ms, with a reset and without its interrupt, and writes the bit WDE with it, so that the timer also runs on an ATtiny whose fuse was forgotten. It does not use `wdt_enable()` of avr-libc, which also feeds the timer.

`make` checks the built program before it writes `build/watchdog.hex` (#378): exactly one `wdr`, in `main()`, the first two writes of `main()` set WDTCR to WDCE | WDE and then to WDE with the time of WD-13 (0x18, 0x0C), and LFUSE, HFUSE and EFUSE of the Makefile equal the fuses built from the rows (#383): the internal oscillator at 8 MHz without CKDIV8 (WD-09), no clock output on PB4, the reset of the ESP32 (WD-10), the high fuse of WD-09, no self-programming (WD-11). SUT, the start-up time, is in no row and stays at the default of the datasheet. It reads the rows of the requirements, not the constants of the code, so a later change that breaks one of these points stops the build and `make flash` has nothing to write. `make fuses` checks all three against the rows before it writes them. Before these two writes `main()` may only run the frame the compiler puts at its start: a call, jump, branch or `sei` there fails the check (#385). From the reset to the call of `main()` only the start code of avr-libc may run, compared instruction by instruction: a constructor or code in `.init0` to `.init8` stops the build (#405). If another version of avr-gcc builds the start code differently, the build stops too: read the new start code in `avr-objdump -d build/watchdog.elf` and, if it only sets up the registers, the stack and the variables, adapt `START_INIT` and `START_BLOCKS` in `tools/check_build.py`. The check does not see where in `main()` the `wdr` sits (after the logic and the outputs, not while waiting): that and the rest of WD-13 are still proved by the review of the code and the breadboard.

The timer is fed at one place only: at the end of the main loop, once per tick, after the logic, the outputs and the EEPROM. Waiting for the next tick does not feed it, so a time base that stopped resets the ATtiny as well as a loop that never ends. After the reset the ATtiny starts as after power-on: both outputs Low, the enable only after 3 valid heartbeats, a stored lockout stays, the counter of interventions is lost (it is in RAM, WD-07). The pull-down at the base of the transistor holds the main switch off while the pins are open (E74). Such a reset is not counted and not stored.

## Test builds of WD-13

WD-13 is proved on the breadboard with programs that hang on purpose. `make hang-test` builds two of them, each in a file of its own, `make flash` never writes one:

| Build | How it hangs |
|---|---|
| `build/watchdog_hang_loop.hex` | an endless loop, the interrupts run on |
| `build/watchdog_hang_sleep.hex` | timer 0 stops, the main loop sleeps on and wakes only for changes at PB2 |

Both work like the program until the first tick in which PB0 is High, after it was Low since the start, and PB3 or PB4 is High or the watchdog is locked out: in that tick they hang, after the outputs are written. A High at PB0 that is already there at the start does not hang them again, so after the reset the test build runs normally until PB0 goes Low and High again. PB0 is the line that clears the lockout: on the breadboard a wire to 3.3 V instead of the MCP23017.

`make flash-hang-test HANG=loop PORT=<port>` (or `HANG=sleep`) writes one of them, only if the fuses match. Afterwards `make flash PORT=<port>` writes the program again.

## What it does

- **Heartbeat** (WD-01): a pulse of 2–20 ms that starts at least 100 ms after the start of the previous pulse of any kind counts. It counts at its end.
- **Enable** (WD-04): PB3 goes High with the third valid heartbeat in a row. An invalid pulse, a gap of more than 1 s, the start of an outage, a reset, the own start and clearing the lockout begin the count again.
- **Outage** (WD-02, WD-05): 3 s after the last valid heartbeat that was at least the third in a row, the own start or the end of the reset PB3 goes Low and the counter of interventions rises by one, once per outage. Single valid pulses and two in a row do not restart this time (E241).
- **Reset** (WD-03): 30 s after the same point PB4 is High for 100 ms. Pulses during it never count as heartbeats.
- **Lockout** (WD-06): the logic keeps the age of the last 5 interventions. If the fifth comes within 24 h of the first, PB3 stays Low, also with valid heartbeats and after a power outage (WD-07). The reset of a hanging ESP32 goes on (WD-12).
- **Clearing** (WD-08): PB0 High for 2.5–5 s, then Low. PB3 goes High with the third valid heartbeat after it clears a lockout (WD-04). A High that was there when the ATtiny started does not count, because nobody knows its length. A single Low reading ends the pattern, it needs no minimum length (E246).
- **Counter** (WD-08, E245): the pattern always sets the counter of interventions to zero, also without a lockout. Without a lockout it changes nothing else: the enable stays and nothing is written to the EEPROM.
