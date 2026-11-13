# Unit tests of the firmware logic on the computer, with GoogleTest (E225).
# Build and run: cmake -S . -B build && cmake --build build && ctest --test-dir build
cmake_minimum_required(VERSION 3.22)
project(firmware_tests CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest REQUIRED)
enable_testing()

add_subdirectory(../components/logic logic)

add_executable(logic_tests console_line_test.cpp)
target_link_libraries(logic_tests PRIVATE logic GTest::gtest_main)
target_compile_options(logic_tests PRIVATE -Wall -Wextra -Werror)

include(GoogleTest)
gtest_discover_tests(logic_tests)
