# Unit tests of the firmware logic on the computer, with GoogleTest (E225).
# Build and run: cmake -S . -B build && cmake --build build && ctest --test-dir build
cmake_minimum_required(VERSION 3.22)
project(firmware_tests CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest REQUIRED)
enable_testing()

add_subdirectory(../components/logic logic)

add_executable(logic_tests co2_feedback_test.cpp console_line_test.cpp control_loop_test.cpp day_plan_test.cpp encoder_test.cpp local_time_test.cpp locks_test.cpp main_switch_test.cpp
                           matrix_test.cpp
                           mcp23017_supervisor_test.cpp mcp23017_test.cpp re_enable_test.cpp restart_notice_test.cpp rtc_test.cpp
                           update_test.cpp update_receiver_test.cpp)
target_link_libraries(logic_tests PRIVATE logic GTest::gtest_main)
target_compile_options(logic_tests PRIVATE -Wall -Wextra -Werror)

include(GoogleTest)
gtest_discover_tests(logic_tests)

# #446: the logic of the pulse meter, a breadboard sketch that measures the
# heartbeat. It lives next to its sketch, the CI has GoogleTest only here.
add_executable(pulse_meter_tests pulse_meter_test.cpp)
target_include_directories(pulse_meter_tests PRIVATE ../../breadboard/pulse_meter)
target_link_libraries(pulse_meter_tests PRIVATE GTest::gtest_main)
target_compile_options(pulse_meter_tests PRIVATE -Wall -Wextra -Werror)
gtest_discover_tests(pulse_meter_tests)

# Issue #237: components/pins/include/pins.h is generated from the netlist.
# pins_header_current fails when it is not current, pins_header_compiles
# checks that it is valid C++.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_test(NAME pins_header_current
         COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/gen_pins.py --check)
# Issue #291: the fonts of the text test are generated from the click
# prototype; text_fonts_current fails when the header is not current.
add_test(NAME text_fonts_current
         COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/gen_text_fonts.py --check)
add_executable(pins_header_compiles pins_header_compiles.cpp)
target_include_directories(pins_header_compiles PRIVATE ../components/pins/include)
target_compile_options(pins_header_compiles PRIVATE -Wall -Wextra -Werror)
add_test(NAME pins_header_compiles COMMAND pins_header_compiles)
# The header against the connection rows, the names against their functions,
# and the generator on small netlists (pins_header_test.py).
add_test(NAME pins_header_test
         COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/pins_header_test.py)
# FW-S60, #301: the check of the panic hook after every firmware build, on
# small disassemblies (check_panic_hook_test.py).
add_test(NAME check_panic_hook_test
         COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/check_panic_hook_test.py)
# #315: the check of the configuration (FW-S09, FW-S18, FW-H02) in every
# firmware build, on small firmware folders (check_config_test.py).
add_test(NAME check_config_test
         COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/check_config_test.py)
# #389: the heartbeat output in main/control_loop.cpp, read as text: one
# transaction in the queue of the RMT channel, opened in the task of the loop
# (heartbeat_rmt_test.py).
add_test(NAME heartbeat_rmt_test
         COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/heartbeat_rmt_test.py)
