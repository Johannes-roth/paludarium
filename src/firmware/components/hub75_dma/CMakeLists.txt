# ESP32-HUB75-MatrixPanel-DMA 3.1.3 (MIT, LICENSE.txt), copied into the
# firmware (README.md). This file replaces the library's own CMakeLists.txt:
# only the ESP32-S3 output, without Adafruit GFX, without a Kconfig option.
idf_component_register(
  SRCS "src/ESP32-HUB75-MatrixPanel-I2S-DMA.cpp"
       "src/ESP32-HUB75-MatrixPanel-leddrivers.cpp"
       "src/platforms/esp32s3/gdma_lcd_parallel16.cpp"
  INCLUDE_DIRS "src"
  REQUIRES driver esp_lcd)
# NO_GFX: the firmware draws its own frames (logic/matrix_frame.h).
target_compile_definitions(${COMPONENT_LIB} PUBLIC NO_GFX)
