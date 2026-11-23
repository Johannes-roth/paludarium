---
type: topic
status: current
description: "Arduino sketch for the display test on the breadboard (issue #138): fast output with DMA and grayscale through the level shifters, test images, brightness, Wi-Fi load and settings over the Serial Monitor, and what to look for."
decisions: [E90, E182]
---
# Display test (breadboard)

A test tool for the LED matrix on the breadboard, for the open checks in issue [#138](https://github.com/Johannes-roth/paludarium/issues/138). It is **not the firmware**: that is ESP-IDF in [`src/firmware/`](../../firmware/README.md). The sketch runs in the Arduino IDE, because the computer at the breadboard has only that so far. It drives only the matrix: no load, no main switch, no heartbeat.

It uses the library **ESP32-HUB75-MatrixPanel-DMA** (MIT), set up for this panel as worked out in the comment on #138: 32 × 128 so that one data line per color drives 64 rows, row driver `SM5368` (A row clock, B blanking, C row data), column driver `SHIFTREG`. The mapping to the panel (landscape 64 × 32, pixel order from the middle outward, red and blue swapped) is in `setPixel()` and follows [led_matrix](../../../hardware_design/display_and_controls/led_matrix.md#as-determined-on-the-module). The pins are those of the [connection table](../../../hardware_design/connection_table.md), group D, the same as in [`pins.h`](../../firmware/main/include/pins.h): an Arduino sketch cannot include that file, so they are written out with their connection numbers.

## Setup in the Arduino IDE

- Board package **esp32** by Espressif, version 3.x. Board **ESP32S3 Dev Module**.
- Tools: **USB CDC On Boot: Enabled** (the output must go over the port “USB”, GPIO43 is matrix R1, FW-H02), **Flash Size: 16MB**, **PSRAM: OPI PSRAM**.
- Library Manager: **ESP32 HUB75 LED MATRIX PANEL DMA Display** by MrCodetastic, and **Adafruit GFX Library** when the IDE asks for its dependencies.
- Serial Monitor: 115200 baud. A key and Enter sends a command, `h` shows the list.

## Keys

| Key | What |
|---|---|
| `0`–`4` | black, white, red, green, blue (whole area) |
| `5` | checkerboard |
| `6` | white frame with red (top left), green (top right), blue (bottom left) and white (bottom right) corners, shown at start |
| `7` | four grayscale ramps (white, red, green, blue), 16 steps each |
| `8` | a white column running left to right, then a row top to bottom |
| `9` | a typical image, about 10 % of the pixels lit |
| `+` `-` `l` `m` `x` | brightness up, down, lowest (1), middle (128), max (255). It starts at 16 |
| `w` | Wi-Fi load on/off: scans for networks all the time, connects to none |
| `s` `c` | clock speed (8, 10, 16, 20 MHz) and clock phase, each saved and followed by a restart |
| `r` `R` | shift the rows by one, if the image starts one row off |
| `i` | info: flash, PSRAM, settings |
| `z` | reset all settings |

Brightness, clock speed, clock phase and row offset are kept over a restart.

## What to look for

- **Image 6:** red at the top left (at the IN connector, on the side of the red core of the ribbon cable). If the corners are elsewhere, the mapping in `setPixel()` is wrong. If everything is one row off, `r`.
- **Image 7:** 16 even steps per band. Missing steps or a jump mean the grayscale (BCM) does not work cleanly.
- **Images 1, 5, 8:** flicker, sporadic wrong pixels or ghost rows. If so, first `s` (slower clock), then `c`.
- **`w`:** does the image flicker while Wi-Fi scans?
- **Current:** images 0, 1, 9 and 1 with `l`, measured in the +5 V line of the matrix. FW-H05 later caps the firmware at about 1 A, the sketch does not: it measures what the panel draws.
