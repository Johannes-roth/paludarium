---
type: topic
status: current
description: "The LED matrix Houkem P1.25 64 × 32 in the paludarium: output on the ESP32-S3 with DMA, the library in the firmware, the breadboard tests with level shifters (sketch and firmware), level shifters, supply, safe state, Calm Tech, installation and the checklist on the module. The module itself is in its data sheet."
decisions: [E13, E38, E90, E108, E116, E182, E228, E231, E232, E233, E234, E235, E238]
---
# LED matrix (Houkem P1.25 64×32)

The local display will be an RGB matrix (E38). Here is what that means for the drive, supply and enclosure of the paludarium. When the matrix lights up and what it shows is in [device_use](../../ux_design/device_use.md).

**What the module is and how it is driven** (chips, HUB75 pinout, pixel order, settings of the library, currents, ghosting, what is not checked) is in its project-independent [data sheet](houkem_p125_panel.md), with the tags for the sources (`[test]` = bit-banging test on the module, 02. and 03.11.2026). Here is only what the paludarium does with it. `[breadboard]` = test by the user on the breadboard with the level shifters and the DMA output (“Breadboard test with DMA output”), `[estimate]` = our own derivation.

## Drive

How the panel is driven (shift, latch, row register, pixel order) is in the [data sheet](houkem_p125_panel.md#drive).

### For the finished device

- **All signals as one DMA data stream.** Not just data and clock, LAT, OE and the row signals also have to switch exactly in time, 64 times per image and bit plane. If the CPU drives them via interrupt, it comes too late under Wi-Fi and Matter load, and at 1/64 scan that is immediately visible as flickering. So output all lines via the parallel LCD peripheral of the **ESP32-S3** (E4) as an endlessly running DMA stream (direct memory access: the hardware reads the data itself, without the CPU). ESP32-HUB75-MatrixPanel-DMA works the same way `[estimate]`. In the test the lines were switched one after another by the program (bit-banging with `digitalWrite`), which is enough for still images only.
- **Clock budget:** 32 clocks × 64 rows × 8 bit planes × 200 Hz ≈ 3.3 MHz per data line, plus the row clock. Below what the drivers and the ESP32 can handle `[estimate]`.
- **Refresh rate more like 200 Hz than 100 Hz.** At 1/64 scan each row only lights briefly, at 100 Hz you can see flicker in the corner of your eye `[estimate]`.
- **Separate graphics and output.** Write icons, numbers and the framebuffer independently of the output layer. Then the graphics can already be developed beforehand (e.g. on the computer), and only the output layer depends on the module.
- **Resources on the S3:** 9 GPIOs (R1, G1, B1, A, B, C, CLK, LAT, OE, E182), plus level shifters, permanently the LCD peripheral with DMA. The output buffer needs roughly 50–100 KB of RAM, depending on the bit width and the number of bit planes `[estimate]`.

### Ready-made library?

ESP32-HUB75-MatrixPanel-DMA drives the panel with 32 × 128, `SM5368`, `SHIFTREG`, `clkphase = false` and 10 MHz, settings and why in the [data sheet](houkem_p125_panel.md#with-esp32-hub75-matrixpanel-dma). The firmware converts the pixel order before `drawPixel`, as `setPixel()` of the sketch [`src/breadboard/display_test/`](../../src/breadboard/display_test/README.md) does. What the paludarium adds:

- **OE stays with the firmware at start** (FW-H05): the library would hand OE to the DMA output before its stream runs, then the row last latched lights for a moment. So OE is not given to the library. The firmware holds it High as a GPIO, starts the stream with a black image and connects OE to the stream only after 50 ms, at least 10 whole images: by then every row has shifted black column bits and the row register has had 64 pulses `[estimate]`. A rest of the boot text on R1 (GPIO43) or of the image before a reset is gone before OE goes Low (#154). Before a software restart the firmware puts OE back to the GPIO, High: the restart resets the DMA, but neither the LCD peripheral nor the routing of GPIO40, so OE could otherwise stay Low on the stopped output.

The firmware uses the library with these settings in its output layer ([firmware README](../../src/firmware/README.md#layout), issue [#261](https://github.com/Johannes-roth/paludarium/issues/261)), with 8 bits per color (E235) and a white balance (E228).

### Breadboard test with DMA output

**Setup** `[breadboard]`: group D of the [connection table](../connection_table.md) on the breadboard, both 74HCT245 and R20, the pins of the connection table. The matrix on its own 5 V power supply (3 A, USB-C → screw terminal → Dupont → JST), the breadboard on a second 5 V power supply (3.5 A), the ESP32 over USB. Sketch [`src/breadboard/display_test/`](../../src/breadboard/display_test/README.md) with the Arduino core esp32 3.3.12, ESP32-HUB75-MatrixPanel-DMA 3.1.3 and Adafruit GFX 2.0.0. Whether the results hold under ESP-IDF 6.0.2: “With the firmware” below.

**First attempt:** a stable image only while the breadboard was pressed (loose contacts), and line C (GPIO2) had no cable. The all-white image did not prove the row addressing then: with C open, all rows can light at once. After C was connected and the chips were pressed in again, all checks below ran.

| Check | Result |
|---|---|
| Image 6, frame with colored corners | correct after switching the clock phase to `false` (“Ready-made library?”). Red corner at the IN connector on the side of the red core, as in the pixel order of the [data sheet](houkem_p125_panel.md#drive) |
| Image 7, grayscale ramps at 4 bits (transition bit 0) | no step darker than its neighbor, no wrong color. The four darkest steps are black (correction for the eye in the library), the bright steps differ little to the eye at brightness 128 |
| Image 8, running column and row | always exactly one line: row register and line C work |
| Images 1, 5, 9 and Wi-Fi scan (`w`) | no flicker, no wrong pixels |
| Start, 10 × reset | once a blue row flashed briefly. Probably the library hands OE to the DMA output before the first image `[estimate]`. Also possible: the boot text on GPIO43 (R1, blue) is still in the column register when OE is released (issue [#154](https://github.com/Johannes-roth/paludarium/issues/154)). The firmware covers both (“Ready-made library?”, FW-H05) |
| HUB75 cable off, then matrix supply on | stays dark (AA-12, issue [#197](https://github.com/Johannes-roth/paludarium/issues/197)) |
| Lowest brightness (`l`, typical image) in the dark bedroom | good (user) |

At 10 MHz the transition bit of the library is 4 at 8 bits, 2 at 6 bits and 0 at 4 bits. The firmware uses 8 bits (E235), until 06.12.2026 4 bits (E228).

**With the firmware** `[breadboard]` (04.12.2026, issue [#261](https://github.com/Johannes-roth/paludarium/issues/261)): the same setup, the display test of the firmware (ESP-IDF 6.0.2, 4 bits, 10 MHz) instead of the sketch, no ATtiny on the breadboard.

| Check | Result |
|---|---|
| Images 6, 7, 8 | as with the sketch. In image 7 the white ramp shows groups of columns that are alternately bluish and reddish, probably because with red scaled by the white balance the three colors jump to their next of 16 steps at different places `[estimate]`. Only gradients show it |
| Start after flashing; 10 × restart (`q`) and 10 × reset (EN), each from full white at the maximum window, EN held for 3 s | dark until the first image, no flash. The firmware keeps OE High until the stream runs (FW-H05) |
| Images 1, 5, 8, 9 at 1 and 24 OE clocks with the load of `w` (Wi-Fi connected, about 100 UDP packets/s, BLE advertising and scanning, one NVS write/s), a stand-in for Matter, the real Matter in [#264](https://github.com/Johannes-roth/paludarium/issues/264) | no flicker, no wrong pixels. Image 5: a very faint green in the dark pixels, maybe light of the lit neighbors. Image 8: when the line turns from column to row the old one seems to stay a moment, maybe the eye. The ghosting test (“Latch blanking” below) found no ghosting |
| White balance by eye (image 1 at 12 OE clocks) | neutral, slightly cool, at red 210 of 255, green and blue 255 (E228). The three UI values 255 / 194 / 122 (`s`) all look neutral, the steps between them small (issue [#269](https://github.com/Johannes-roth/paludarium/issues/269)) |
| Current of full white at the maximum window | the firmware cuts it to 22 of 24 clocks (estimate 998 mA), measured **0.75 A** with red at 230 |
| Power-on of the ESP32 (USB plugged in last) and unplugging it last, one round | a few pixels light when USB is plugged in and when it is unplugged. On the breadboard the ESP32 runs on USB and the level shifters on their own supply, so for a moment one has power and the other not (“Switching off” below). Whether the device, where both hang on the same +5 V, stays dark is not shown by this: the light at plug-in can also come from the start of the ESP32. With one supply it stays dark (“8 bits and one supply” below) |

**Currents and voltages** of these tests (02.12.2026 with the sketch, 05.12.2026 with the firmware) are in the [data sheet](houkem_p125_panel.md#supply).

**Latch blanking** `[breadboard]` (05.12.2026, issue [#263](https://github.com/Johannes-roth/paludarium/issues/263)): with the key `k` of the display test at 4, 2 and 1 clocks: no ghosting at any of them (running line, frame, checkerboard at the highest and lowest brightness), the faint glow in the checkerboard of 04.12.2026 the same at 4 and 1. At 1 OE lights up to 30 of 32 clocks, full white 0.891 A instead of 0.72 A at 24 (4 bits, red 210). Since PR #294 the firmware uses 1 (E232, issue [#290](https://github.com/Johannes-roth/paludarium/issues/290)).

**Night and color depth** `[breadboard]` (05.12.2026, issue [#269](https://github.com/Johannes-roth/paludarium/issues/269)): the firmware from `main` after PR #294, start line `latch_blanking=1 max_oe_clocks=30`, full white (image 1, 4 bits) at 30 clocks 0.89 A, as with `k` = 1 above (#290). Image `s` (4 bits) at 1 OE clock in the dark bedroom: the dimmest UI state (122, “disabled”) is well visible. The fade test (image `f`: white, orange 255 / 128 / 0 and blue, each as a ramp and as a fade to black in 2 s) at 1 and 30 OE clocks:

| Color depth | 1 OE clock (night) | 30 OE clocks (full) |
|---|---|---|
| 4 bits | steps clearly visible. Blue good. Orange: the ramp looks shorter, red at its bright (left) end, greenish in between. White changes its hue with the brightness. The fade is smooth while bright, gets jerkier toward dark and seems to stop on the darkest step before it jumps to black | the same |
| 6 bits | the fade maybe a bit smoother at the dark end, still stops briefly before black. Otherwise as at 4 bits | better than 4 bits, finer steps in the ramps at the dark and the bright end |
| 8 bits | hardly different from 6 bits | good: no jerking, only about the darkest 10 % with odd hues |

So the finer steps help at full brightness, at night (1 clock) neither 6 nor 8 bits remove the stop before black. Probably the library shortens the lowest bit planes so much at 1 clock that the darkest steps drop out (since E235 the firmware uses 8 bits) `[estimate]`. Not checked: image 7 at 6 bits (at 8 bits: “8 bits and one supply” below), the fade test at 2 and 3 OE clocks, and the comparison with the fade preview of the click prototype (left out by the user, no added value).

**8 bits and one supply** `[breadboard]` (08.12.2026, issues [#309](https://github.com/Johannes-roth/paludarium/issues/309), [#313](https://github.com/Johannes-roth/paludarium/issues/313), [#301](https://github.com/Johannes-roth/paludarium/issues/301)): the display test of the firmware after PR #318 and PR #317, start line `depth_bits=8 latch_blanking=1 max_oe_clocks=30 transition_bit=4 refresh_hz=256`, no ATtiny. First as before (matrix, level shifters and ESP32 on USB each on their own supply), then all three on one 5 V supply, the DevKitC over its 5 V pin, USB unplugged.

| Check | Result |
|---|---|
| White balance (image 1 at 12 OE clocks) | red 210 stays (E228): at 205 too blue, at 215 too red, steps of 5 are the finest that make sense by eye. White looks bluer at low and redder at high brightness, also at 1 OE clock clearly blue (open question “White balance per brightness” in [open_questions](../../project/open_questions.md)) |
| Dim UI states (image `s` at 1 OE clock, dark bedroom) | all three (255 / 194 / 122) well visible and clearly different |
| Image 7 at 1, 2, 3 and 30 OE clocks | no step darker than its neighbor. At the dark end white has an orange or turquoise tint, less than at 4 and 6 bits |
| Full white at 30 OE clocks | 0.74 A (red 205), below the 0.89 A at 4 bits: the library shortens the four lowest bit planes, so 8 bits is about as much darker at the same window `[estimate]` ([data sheet](houkem_p125_panel.md#supply)) |
| Load `w` at 8 bits, images 1, 5, 8, 9 at 1 and 30 OE clocks | no flicker, no wrong pixels, `matrix start ok=1` |
| Internal RAM | the library takes 82 072 bytes at its start (65 536 of them its DMA buffers, about twice the 32 KB at 4 bits `[estimate]`), 224 504 bytes are free after it. With the load `w` (Wi-Fi, BLE, NVS) for about 100 s: free 80 to 130 KB, lowest 78 520 bytes, largest free block 37 to 86 KB: the margin for Matter ([#264](https://github.com/Johannes-roth/paludarium/issues/264)) |
| Panic (`p`), hanging task (`h`), hanging interrupt (`H`), each from white at 4 OE clocks (0.15 A) | dark, no wrong pixels, 0.014 / 0.023 / 0.014 A; that the ESP32 halts was not recorded ([FW-S60](../../software_design/requirements/firmware.md#fw-s60), with the hook deciding by the routing of OE since PR #317) |
| Power-on with one supply, 10 times | dark until the first image: no light while `+3V3` rises and the ESP32 starts |
| Power-off with one supply, 10 times | the image stays about 5 s (the supply holds the voltage), then in about 3 of 10 a few pixels light briefly, then dark. Accepted by the user (harmless for the panel) |

**Switching off:** with the matrix supply first, a few pixels flash briefly while its voltage drops, which is harmless. With the supply of the level shifters first while the matrix still has power, the whole panel lights dimly red/orange, less than full white: an unpowered 74HCT245 probably pulls OE Low through its protection diodes. The user accepts this case (issue [#260](https://github.com/Johannes-roth/paludarium/issues/260)). With the level shifters powered and the ESP32 without power, R20 has no +3V3 and nothing holds OE High (as in E116, row D14 of the [connection table](../connection_table.md)). The other way round, the ESP32 powered and the level shifters not, the outputs of the ESP32 feed level shifters and panel: with USB unplugged last, matrix and level shifters already off, a few pixels lit when USB was pulled `[breadboard]` (04.12.2026). On the breadboard, with three supplies, one of the two cases always occurs for a moment; order used: on matrix, level shifters, USB; off image black (`0`), matrix, level shifters, USB. With one supply for all, as in the device: “8 bits and one supply” above.

## Levels: level shifters

3.3 V from the ESP32 is marginal at the inputs of the panel ([data sheet](houkem_p125_panel.md#levels)). **Two 74HCT245** between the ESP32 and the matrix detect 3.3 V reliably as High and output 5 V (E38). With them the fast output with DMA runs without image errors `[breadboard]`. That the panel ran at 3.3 V by bit-banging is not an argument: marginal levels lead to sporadic image errors at the fast output.

## Supply

The manufacturer does not state a power figure. **Measured** (data sheet, [Supply](houkem_p125_panel.md#supply)): full white at 24 OE clocks draws 0.72 A (4 bits, red 210) to 0.91 A (8 bits, neutral), at the 30 clocks the firmware allows (E232) 0.89 A (4 bits, red 210) and 0.74 A with the firmware at 8 bits (E235, red 205), at all 32 clocks about 0.95 A `[estimate]`. The voltage at the screw terminal stays at 4.85 V. The library cannot light longer than 30 clocks, so with the white balance of the firmware (red 210) the panel stays below about 1 A in operation (measured at 4 bits and with the firmware at 8 bits; the first series, 0.91 A at 24 clocks with neutral white, probably ran with other settings of the library, see the [data sheet](houkem_p125_panel.md#supply)) and the firmware has no current limit (E234).

**Consequences for the 5 V circuit** ([power_supply](../power_supply.md)): the ESP32, sensors and the circulation pump (up to 0.6 A) also hang on the 5 V buck (5.5 A). Full white would work, but would by far be the biggest consumer in the 5 V circuit. In planned operation (mostly off, dimmed, few icons) the consumption is a fraction of that.

- **No current limit in the firmware** (E234, until 06.12.2026 E228 (3) and E231): the firmware estimated the current of every frame and shortened the OE window until the estimate was at most 1.5 A. The estimate never cut anything the library can light at 10 MHz, so it was removed. The fuse F8 (2.5 A) protects the cable to the matrix if a panel draws more.
- Power the matrix directly from the buck via the POWER1 socket, not via the ESP32 board. The 220 µF electrolytic capacitor on the board catches part of the scan current spikes.

## Safe state on crash

If the output freezes (crash, reset), a single row can stay on permanently. It then lights 64 times brighter than in operation, with the full load on those LEDs. In line with E5: pull OE to “off” via a resistor, so that the matrix is dark as long as the ESP32 is not actively driving it `[estimate]`. **Implemented (E90):** 10 kΩ pull-up at OE before the level shifter, OE on a pin without a strapping function ([connection table](../connection_table.md)). In the test the matrix stayed dark as long as the ESP32 did not drive it `[test]`, also with the level shifters, and with the HUB75 cable pulled `[breadboard]`. With the level shifters and the reset button held, OE at their output measured about 5 V, without the panel connected `[breadboard]`: that the matrix stays dark while reset is held was not observed. With the panel, 10 resets showed once a blue row flashing (“Breadboard test with DMA output”). A crash where the ESP32 actively holds OE Low lit one row: after a hanging task the ESP32 halted (FW-S18) and one row lit brightly at 1.2 A, against 0.062 A for white at 1 OE clock before `[breadboard]` (05.12.2026, issue [#176](https://github.com/Johannes-roth/paludarium/issues/176)). ESP-IDF resets the DMA before it halts, the output stops with OE Low. Only the watchdog restart would end it ([WD-03](../../software_design/requirements/watchdog.md#wd-03), approx. 30 s), after every crash again. The panel was fine afterwards. **Therefore (E233):** on every panic the firmware drives OE High by the GPIO first, before the core dump and the halt ([FW-S60](../../software_design/requirements/firmware.md#fw-s60)). With it, after `p`, `h` and `H` the ESP32 halted and the matrix looked completely dark, 0.023, 0.014 and 0.023 A at the matrix supply, against 0.057 A for white at 1 OE clock before `[breadboard]` (05.12.2026, display test, without the ATtiny). **With the core dump** in the flash (FW-S18, issue [#325](https://github.com/Johannes-roth/paludarium/issues/325)), which ESP-IDF now writes between the hook and the halt: after `p`, `h` and `H` the ESP32 halted, the matrix was dark at once after the panic, 0.028, 0.028 and 0.014 A, against 0.058 A for white at 1 OE clock before `[breadboard]` (11.12.2026, display test with the load of `w`, without the ATtiny, multimeter on its 10 A range in the plus wire of the matrix alone, so without the level shifters). After `h` the image (white at 1 OE clock) ran on unchanged for the approx. 5 s until the task watchdog, then the matrix went dark at once `[breadboard]`. The currents after the halt are 3.5 to 7 times the 0.004 A of a black image with the stream running ([data sheet](houkem_p125_panel.md#supply)). Where the difference comes from is not clear: LEDs that glow too faintly to see are a candidate, the level shifters are not, they were not in the measurement on 11.12.2026. Not excluded yet: the stream stops without a panic while the firmware keeps running and sends its heartbeats (e.g. a damaged DMA descriptor), then nothing ends a lit row ([open_questions](../../project/open_questions.md#firmware-and-operation)). **If the 3.3 V regulator fails,** the pull-up no longer holds OE high, and a row can light permanently. That is deliberately accepted, with an operating note (E116).

## Brightness and Calm Tech

- Each LED lights for only 1/64 of the time. A typical image at full brightness is bright in office room light but not dazzling `[breadboard]`; in the bedroom the moderate brightness is more of an advantage. **Not checked yet:** whether it is readable behind the enclosure wall (diffuser) with the tank light on from above, which needs the enclosure (issue [#291](https://github.com/Johannes-roth/paludarium/issues/291)). If it is too dark, the options with their pros and cons are in that issue. Until then the clock stays at 10 MHz (E238). The 10 kΩ pull-up at OE does not limit the brightness, OE is only a control input (approx. 0.3 mA through the resistor).
- What matters is the **lowest** brightness: it can be lowered very far via the BCM depth and the OE pulse width. With 8 bit and gamma correction, though, only a few steps remain right at the bottom. Remedy: lower the base brightness via the OE pulse width and use the bit planes only for color, or use more bit planes. The firmware does the first, since E235 with 8 bits. In the dark bedroom the lowest brightness of the test sketch (1 OE clock of 32) with a typical image is good `[breadboard]`.
- Color supplements the breathing status pixels and the text, but does not replace them ([device_use](../../ux_design/device_use.md)). There is no separate status LED (E12).

## Installation

- Board 80 × 60 × 9 mm with mounting holes, visible area 80 × 40 mm.
- The two box headers and the power socket stick out on the back. Plan room for the ribbon cable and connector.
- Power via the POWER1 socket, so pluggable. The supplied cable has the matching plug at the panel and unterminated wires at the other end (user, 28.10.2026). A JST-XH plug goes onto the cores (E99), socket X5 onto the power board ([connection table](../connection_table.md), D19, E229).

## Checklist on the module

Results of the checks on the module. What was still open moved to the firmware, issue [#261](https://github.com/Johannes-roth/paludarium/issues/261), and is checked there (“With the firmware” under “Breadboard test with DMA output”): color depth (E228), white balance red 210 by eye, no flicker with the load of `w` as a stand-in for Matter, dark at restart and reset. Power-on with one supply was checked later ([#313](https://github.com/Johannes-roth/paludarium/issues/313), “8 bits and one supply” above). Still open: flicker with the real Matter ([#264](https://github.com/Johannes-roth/paludarium/issues/264)).

- [x] V1.1 with HUB75: imprint P1.25-64x32-V1.1 on the back (user, 04.11.2026).
- [x] **Before the first connection:** measure HUB75 pin 8 against GND. If it is GND, the jumper JP1 for E stays open (E90). Result (28.10.2026): pin 8 is GND, JP1 stays open. Measured with an Arduino Leonardo (input with pull-up, panel unpowered, pin 4 at GND). Cross-check: pin 7 (a signal) shows HIGH, pin 8 again LOW.
- [x] Function of the HUB75 lines, pixel order and direction of the row chain: determined in the test, with counter-checks on modules 2 and 3 (03.11.2026, [data sheet](houkem_p125_panel.md#hub75-pinout)). Needed are R1, G1, B1, A, B, C, CLK, LAT, OE.
- [x] Pixel errors: modules 2 and 3 without errors, module 1 with dark pixels in the top left corner (03.11.2026, [data sheet](houkem_p125_panel.md#image)).
- [x] Determine the type of the POWER1 socket, get the mating connector. Result (28.10.2026): the mating connector is on the supplied cable, the other end gets JST-XH (E99).
- [x] Imprints of the chips: DP5125F, RT5960BSS, DP245D (02.12.2026, [data sheet](houkem_p125_panel.md#the-module)).
- [x] ESP32-HUB75-MatrixPanel-DMA fits with 32 × 128, `SM5368` and clock phase `false` (02.12.2026, “Ready-made library?”).
- [x] R-EXT: a different code per color, not measured (02.12.2026, [data sheet](houkem_p125_panel.md#supply)).
- [x] Current at black, full white, typical image and lowest brightness, voltage at the supply at full white (02.12.2026), current and voltage at 28 and 30 OE clocks, ghosting at latch blanking 4, 2 and 1 (05.12.2026, [data sheet](houkem_p125_panel.md#supply)).
- [ ] Readable behind the enclosure wall with the tank light on (needs the enclosure, [#291](https://github.com/Johannes-roth/paludarium/issues/291)).
- [x] Fast output with grayscale and DMA through the 74HCT245 on the pins of the connection table: the DP5125F runs without a start configuration, no flicker, no sporadic errors (02.12.2026).
- [x] Lowest brightness in the dark bedroom: good (02.12.2026).
- [x] Flicker during a Wi-Fi scan: none (02.12.2026). With the firmware and the load of Wi-Fi, BLE and NVS as a stand-in for Matter: none (04.12.2026). With the real Matter in #264.

## Sources

- TI SN74HCT245 (U6, U7), SCLS020H of 12/2022 (read on 11.12.2026): supply 4.5–5.5 V, High at the input from 2.0 V, Low up to 0.8 V, so 3.3 V is a safe High. Output High at least 3.84 V at 4.5 V supply and 6 mA, above the 3.5 V the panel needs. Delay at most 28 ns at 50 pF. DIR High = A → B, OE̅ Low = on, unused inputs to VCC or GND. Inputs and outputs have clamp diodes to VCC (at most 20 mA), which would explain the dim panel with unpowered level shifters (unchecked explanation, not a value of the datasheet) (“Switching off”). [ti.com](https://www.ti.com/lit/ds/symlink/sn74hct245.pdf)

The sources of the module (datasheets, manufacturer email, test protocols) are in the [data sheet](houkem_p125_panel.md#sources).
