# Unit tests of the watchdog logic on the computer, with GoogleTest (E225).
# Run with: make test (in src/watchdog)
cmake_minimum_required(VERSION 3.22)
project(watchdog_tests C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)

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
