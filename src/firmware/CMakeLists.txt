# Firmware of the ESP32-S3 (ESP-IDF, E221). Build with: idf.py build
cmake_minimum_required(VERSION 3.22)

set(PROJECT_VER "0.1.0")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(paludarium)
