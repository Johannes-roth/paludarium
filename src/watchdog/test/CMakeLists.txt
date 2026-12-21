# Unit tests of the watchdog logic on the computer, with GoogleTest (E225).
# Run with: make test (in src/watchdog)
cmake_minimum_required(VERSION 3.22)
project(watchdog_tests C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
# The tests of WD-06 simulate days in ticks of 250 us: optimized they take
# seconds instead of minutes.
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

find_package(GTest REQUIRED)
enable_testing()

add_library(wd_logic STATIC ../logic/wd_logic.c)
target_include_directories(wd_logic PUBLIC ../logic)
target_compile_options(wd_logic PRIVATE -Wall -Wextra -Werror)

add_executable(wd_logic_tests wd_logic_test.cpp)
target_link_libraries(wd_logic_tests PRIVATE wd_logic GTest::gtest_main)
target_compile_options(wd_logic_tests PRIVATE -Wall -Wextra -Werror)

include(GoogleTest)
gtest_discover_tests(wd_logic_tests)

# Issue #256: pins.h is generated from the netlist. WD_10_pins_header_current
# fails when it (or the pin header of the firmware) is not current,
# WD_10_pins_header_test checks it against the connection rows and the
# generator on small netlists.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_test(NAME WD_10_pins_header_current
         COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../../firmware/tools/gen_pins.py --check)
add_test(NAME WD_10_pins_header_test
         COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/pins_header_test.py)

# Issues #378, #383: the Makefile checks the built program and the fuses
# against WD-09 to WD-13 with tools/check_build.py. Its self-test runs it on
# small disassemblies with the breaks it must find (no wdr, two, one in an
# interrupt, another time, WDIE instead of WDE, a call or jump before the
# setup, a constructor or .init code before main(), #405), on wrong fuses and
# on rows without the values it reads, runs the script itself for its exit code and
# reads in the Makefile that the hex and the fuses wait for it.
add_test(NAME WD_09_to_13_check_build_self_test
         COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/check_build.py --self-test)
