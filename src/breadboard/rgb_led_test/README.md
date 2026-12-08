---
type: topic
status: current
description: "Arduino sketch that finds out whether the RGB LED of the board sits on GPIO38 or GPIO48 (issue #139, connection table group C, check (2))."
decisions: [E182]
---
# RGB LED test (board alone)

A test tool for check (2) of group C in the [connection table](../../../hardware_design/connection_table.md): which GPIO drives the RGB LED of the board, 38 or 48. It is **not the firmware**. The board runs alone, plugged in only over USB, nothing else connected: on the breadboard GPIO48 is matrix B (E182).

The sketch sends the LED (a WS2812, it needs a data signal, a plain High does not light it) a color on one pin after the other: **GPIO38 red, GPIO48 blue**, 3 s each, 1 s dark in between, at low brightness. The Serial Monitor names the pin at the same time.

## Setup in the Arduino IDE

As for the [display test](../display_test/README.md#setup-in-the-arduino-ide): board package **esp32** by Espressif 3.x, board **ESP32S3 Dev Module**, **USB CDC On Boot: Enabled**, Flash Size 16MB, PSRAM OPI PSRAM. No library needed. Serial Monitor: 115200 baud.

## What it means

| The LED lights | Then |
|---|---|
| **red** | LED on GPIO38, as planned. Nothing changes |
| **blue** | LED on GPIO48 (board v1.0): GPIO38 and GPIO48 swap roles, matrix B goes to GPIO38 (connection table group C) |
| not at all | LED disconnected (solder jumper “RGB” open) or no WS2812. Then neither pin is taken by it |

Note the result in issue [#139](https://github.com/Johannes-roth/paludarium/issues/139) and say which board it was: the two delivered boards may differ.
