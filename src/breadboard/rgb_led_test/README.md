---
type: topic
status: current
description: "Arduino sketch that finds out whether the RGB LED of the board sits on GPIO38 or GPIO48 (issue #139, connection table group C, check (2))."
decisions: [E182, E237]
---
# RGB LED test (board alone)

A test tool for check (2) of group C in the [connection table](../../../hardware_design/connection_table.md): which GPIO drives the RGB LED of the board, 38 or 48. It is **not the firmware**. The board runs alone, plugged in only over USB, nothing else connected: on the breadboard GPIO48 is matrix B (E182).

The sketch sends the LED (a WS2812, it needs a data signal, a plain High does not light it) a dim white on one pin after the other: **GPIO38 one blink, GPIO48 two blinks**, with a dark pause of 2.5 s after each pin. The Serial Monitor names the pin at the same time. The pins are told apart by the number of blinks, not by the color, because the color order of WS2812 clones varies (GRB or RGB).

**Run it before the solder jumper “RGB” is opened** (check (2) says to open it, if there is one): after that the LED stays dark on both pins and the question stays unanswered.

## Setup in the Arduino IDE

As for the [display test](../display_test/README.md#setup-in-the-arduino-ide): board package **esp32** by Espressif 3.x, board **ESP32S3 Dev Module**, **Flash Mode: QIO 80MHz**, **USB CDC On Boot: Enabled**, Flash Size 16MB, PSRAM OPI PSRAM. No library needed. Serial Monitor: 115200 baud.

## What it means

| The LED blinks | Then |
|---|---|
| **once** | LED on GPIO38, as planned. Nothing changes |
| **twice** | LED on GPIO48 (board v1.0): GPIO38 and GPIO48 swap roles, matrix B goes to GPIO38 (connection table group C) |
| not at all, **while the Serial Monitor shows the lines `GPIOxx: … now`** | LED disconnected (solder jumper “RGB” open) or no WS2812. Then neither pin is taken by it. If the Serial Monitor shows nothing, the sketch does not run (board setting, port, USB socket “COM” instead of “USB”): that says nothing about the LED |

Note the result in issue [#139](https://github.com/Johannes-roth/paludarium/issues/139) and say which board it was: the two delivered boards may differ.
