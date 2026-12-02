idf_component_register(SRCS "main.cpp" "matrix.cpp" "display_test.cpp" "test_load.cpp"
                       PRIV_INCLUDE_DIRS "include"
                       PRIV_REQUIRES logic hub75_dma esp_timer esp_system esp_app_format
                                     esp_driver_gpio esp_rom esp_driver_usb_serial_jtag
                                     esp_wifi esp_netif esp_event nvs_flash lwip bt)
target_compile_options(${COMPONENT_LIB} PRIVATE -Wall -Wextra -Werror)

# Issue #237: pins.h must match the connection table. This check runs in every
# build, also on the computer that builds the firmware to flash, and stops it
# when the header is not current (run src/firmware/tools/gen_pins.py).
idf_build_get_property(python PYTHON)
add_custom_target(pins_header_check ALL
                  COMMAND ${python} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/gen_pins.py --check
                  COMMENT "Checking that pins.h matches connections.json"
                  VERBATIM)
add_dependencies(${COMPONENT_LIB} pins_header_check)
