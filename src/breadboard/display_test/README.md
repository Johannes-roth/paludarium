---
type: topic
status: current
description: "Arduino sketch for the display test on the breadboard (issue #138): fast output with DMA and grayscale through the level shifters, test images, brightness, Wi-Fi load and settings over the Serial Monitor, and what to look for."
decisions: [E90, E182, E237]
---
# Display test (breadboard)

A test tool for the LED matrix on the breadboard, for the open checks in issue [#138](https://github.com/Johannes-roth/paludarium/issues/138). It is **not the firmware**: that is ESP-IDF in [`src/firmware/`](../../firmware/README.md). The sketch runs in the Arduino IDE, because the computer at the breadboard has only that so far. It drives only the matrix: no load, no main switch, no heartbeat. The matrix gets its 5 V as on the breadboard at the time of the test: either its own 5 V power supply (first tests) or the 5 V supply of the device through F8 (2.5 A fast-acting, connection table D19). With DMA every row lights much longer than in the first bit-banging tests, full white drew 0.91 A at 10 MHz on the breadboard (02.12.2026, [led_matrix](../../../hardware_design/display_and_controls/led_matrix.md)): the supply used must manage that.

It uses the library **ESP32-HUB75-MatrixPanel-DMA** (MIT), set up for this panel as worked out in the comment on #138: 32 × 128 so that one data line per color drives 64 rows, row driver `SM5368` (A row clock, B blanking, C row data), column driver `SHIFTREG`. The mapping to the panel (landscape 64 × 32, pixel order from the middle outward, red and blue swapped) is in `setPixel()` and follows the [data sheet](../../../hardware_design/display_and_controls/houkem_p125_panel.md#drive). The pins are those of the [connection table](../../../hardware_design/connection_table.md), group D, the same as in [`pins.h`](../../firmware/components/pins/include/pins.h): an Arduino sketch cannot include that file, so they are written out with their connection numbers.

## Setup in the Arduino IDE

- Board package **esp32** by Espressif, version 3.x. Board **ESP32S3 Dev Module**, **Flash Mode: QIO 80MHz** (with OPI the sketch uploads but does not start, connection table group C).
- Tools: **USB CDC On Boot: Enabled** (the output must go over the port “USB”, GPIO43 is matrix R1, FW-H02), **Flash Size: 16MB**, **PSRAM: OPI PSRAM**.
- Library Manager: **ESP32 HUB75 LED MATRIX PANEL DMA Display** by MrCodetastic, version **3.1.1** (older versions do not compile: the info uses a function that is new in 3.1.1). 3.1.1 came out on 23.11.2026: if the Library Manager offers only an older one, download the ZIP of tag 3.1.1 from GitHub and add it with “Sketch → Include Library → Add .ZIP Library”, **and Adafruit GFX Library** by Adafruit. The IDE does not ask for the second one, but without it the sketch does not compile (`Adafruit_GFX.h: No such file or directory`).
- **Antenna:** the key `w` switches Wi-Fi on. On the boards delivered, the built-in antenna is selected (issue #139, connection table group C, check (4)), so nothing needs to be attached.
- **Watchdog:** the sketch sends no heartbeat. The ATtiny must not sit in its socket (it comes with Prio 2, E114).
- **Do not press BOOT while the sketch runs:** GPIO0 is matrix G1 and is driven; the button would short it to GND.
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
| `+` `-` `l` `m` `x` | brightness up, down, lowest (1), middle (128), max (255). It starts at 16 the first time, after that at the last value. The library turns the value into a number of OE clocks per row (24 at 10 MHz, 16 from 16 MHz, at least 1): values up to about 21 (10 MHz) or 31 (16 MHz and more) all light the same. The lowest brightness of the sketch is 1 clock of 32, a limit of the sketch, not of the later firmware |
| `w` | Wi-Fi load on/off: scans for networks all the time, connects to none |
| `s` `c` `g` | clock speed (10, 16, 22.9 MHz, the three steps the library has on the S3, 10 MHz is the slowest), clock phase and color depth (8, 6, 5, 4 bits), each saved and followed by a restart |
| `r` `R` | shift the rows by one, if the image starts one row off (at once, no restart) |
| `i` | info: flash, PSRAM, settings |
| `z` | reset all settings |

Brightness, clock speed, clock phase, color depth and row offset are kept over a restart.

## What to look for

- **Image 6:** red at the top left (at the IN connector, on the side of the red core of the ribbon cable). If the corners are elsewhere, the mapping in `setPixel()` is wrong. If everything is one row off, `r`.
- **Image 7:** First press `i` and look at the “transition bit”. To reach 200 Hz at 8 bits, the library lets the lowest bit planes light equally long (transition bit above 0), so the steps are **not** even at 8 bits, and a step may even look darker than the one before. That comes from the setting, not from the panel. With `g` lower the color depth until the transition bit is 0 (4 bits at 10 MHz, 5 bits at 16 and 22.9 MHz): then the binary weighting is complete. Even so the 16 steps are **not** 16 different brightnesses: the library corrects every value for the eye (CIE 1931 table), and the dark end of the ramp maps to the same low values. At 4 bits only about 11 different steps remain and the first four are black, at 5 bits about 13, at 6 bits about 15. **What counts:** from left to right no step may be darker than the one before it, and the right end must be clearly brightest. A step darker than its left neighbor at transition bit 0, or a band with a wrong color, points to a real problem.
- **Images 1, 5, 8:** flicker, sporadic wrong pixels or ghost rows. If so, first `c` (clock phase), then compare the clocks with `s`. The sketch starts at 10 MHz, the slowest step: slower is not possible without changing the library.
- **`w`:** does the image flicker while Wi-Fi scans? A scan is mostly receiving: it answers the question of #138 (Wi-Fi and Matter at the same time) only in part, so that item stays open until the firmware runs with Wi-Fi and Matter.
- **RGB LED of the board:** it sits on GPIO48, next to matrix B (E237). It should stay dark. If it lights while the matrix runs, note it in the [connection table](../../../hardware_design/connection_table.md), group C: then the swap of GPIO38 and GPIO48 comes back.
- **Start:** does a row flash briefly at power-on or after a restart with `s`, `c`, `g` or `z`? The firmware must not do that (FW-H05). The library hands OE to the DMA output before the stream runs, so it may.
- **Row register:** at start, does a second row light up for a moment? An old “1” in the row register is shifted out within the first image ([data sheet](../../../hardware_design/display_and_controls/houkem_p125_panel.md#drive), “Clear the row register at start”).
- **Current:** images 0, 1, 9 and 1 with `l`, measured in the +5 V line of the matrix. Note the clock with every value: up to 10 MHz OE lights 24 of 32 clocks per row, from 16 MHz only 16 (longer latch blanking), so the current differs. Neither the firmware (E234) nor the sketch caps the current: it measures what the panel draws.

Results under the Arduino core 3.x (ESP-IDF 5.x) do not carry over to the firmware (ESP-IDF 6.0.2) without checking: the library has its own code paths for ESP-IDF 6. Note the versions with the results in #138.
