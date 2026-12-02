---
type: topic
status: current
description: "The library ESP32-HUB75-MatrixPanel-DMA copied into the firmware: version, source, what is left out and the one patch."
decisions: [E228]
---
# ESP32-HUB75-MatrixPanel-DMA in the firmware

The output of the LED matrix uses the library **ESP32-HUB75-MatrixPanel-DMA** by mrcodetastic (MIT, [`LICENSE.txt`](LICENSE.txt)), why and with which settings is in [led_matrix](../../../../hardware_design/display_and_controls/led_matrix.md#ready-made-library). The firmware uses it through `main/matrix.cpp` only.

- **Version:** tag 3.1.3, commit `4f0cb20b727cc5780857be44a80a8e2b379a0e45` of <https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA>, the same version as on the breadboard (02.12.2026).
- **Copied, not fetched:** the build needs no network and no component manager, and the version cannot change unseen.
- **Left out:** the platforms ESP32-S2 and ESP32-P4, pictures, documentation, examples and the library's `CMakeLists.txt`, `Kconfig.projbuild` and `idf_component.yml`. [`CMakeLists.txt`](CMakeLists.txt) here builds only the ESP32-S3 output without Adafruit GFX (`NO_GFX`).
- **Patch 1** (`src/platforms/esp32s3/gdma_lcd_parallel16.cpp`, marked “paludarium patch 1”): `on_descr_err = nullptr` in the callbacks of the DMA channel. Without it ESP-IDF 6.0.2 stops the build with the warning `missing-field-initializers`, which is an error in the firmware. The behavior does not change: an unset member is null anyway.

For a new version: copy `src/` again without the parts above, apply patch 1 if it is still needed, check the version here and run the breadboard tests of the matrix again ([firmware README](../../README.md#display-test)).
