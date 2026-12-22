idf_component_register(SRCS "main.cpp" "matrix.cpp" "display_test.cpp" "test_load.cpp"
                            "mcp23017.cpp" "encoder.cpp" "rtc.cpp" "usb_console.cpp" "control_loop.cpp" "day_plan.cpp"
                            "net.cpp" "main_switch.cpp" "restart_note.cpp" "restart_notice.cpp" "update.cpp"
                            "full_self_test_note.cpp" "re_enable_page.cpp" "lock_store.cpp" "hardware_test.cpp"
                       PRIV_REQUIRES logic pins hub75_dma esp_timer esp_system esp_app_format
                                     esp_driver_gpio esp_driver_i2c esp_driver_pcnt esp_driver_rmt esp_rom
                                     esp_driver_usb_serial_jtag
                                     esp_wifi esp_netif esp_event nvs_flash lwip bt espcoredump spi_flash
                                     app_update esp_http_server bootloader_support)
target_compile_options(${COMPONENT_LIB} PRIVATE -Wall -Wextra -Werror)

# FW-S60 (E233): every call of esp_panic_handler goes first to
# __wrap_esp_panic_handler in matrix.cpp, which switches the matrix dark.
# -u keeps the wrapper in the link even if nothing calls it: without the
# --wrap its call of __real_esp_panic_handler is then undefined and the build
# fails, instead of dropping the hook without a word.
target_link_libraries(${COMPONENT_LIB} INTERFACE "-Wl,--wrap=esp_panic_handler"
                                                 "-Wl,-u,__wrap_esp_panic_handler")

# Issue #237: pins.h must match the connection table. This check runs in every
# build, also on the computer that builds the firmware to flash, and stops it
# when the header is not current (run src/firmware/tools/gen_pins.py).
idf_build_get_property(python PYTHON)
add_custom_target(pins_header_check ALL
                  COMMAND ${python} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/gen_pins.py --check
                  COMMENT "Checking that pins.h matches connections.json"
                  VERBATIM)
add_dependencies(${COMPONENT_LIB} pins_header_check)

# Issue #315: the check of the configuration of FW-S09, FW-S18 and FW-H02, on
# the generated sdkconfig (also with a sdkconfig.local). It runs in every
# build, before the firmware is compiled, and stops it when a setting, the
# core dump partition is missing or a PWM driver names GPIO15.
idf_build_get_property(sdkconfig SDKCONFIG)
add_custom_target(config_check ALL
                  COMMAND ${python} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/check_config.py
                          ${sdkconfig} ${CMAKE_CURRENT_SOURCE_DIR}/..
                  COMMENT "Checking the configuration (FW-S09, FW-S18, FW-H02)"
                  VERBATIM)
add_dependencies(${COMPONENT_LIB} config_check)
