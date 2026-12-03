# Firmware of the ESP32-S3 (ESP-IDF, E221). Build with: idf.py build
cmake_minimum_required(VERSION 3.22)

set(PROJECT_VER "0.1.0")

# A file sdkconfig.local, not in Git, adds settings of one computer, e.g. the
# display test with its Wi-Fi credentials (README "Display test"). Like
# sdkconfig.defaults it is read only when sdkconfig is generated anew.
set(SDKCONFIG_DEFAULTS "${CMAKE_CURRENT_LIST_DIR}/sdkconfig.defaults")
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/sdkconfig.local")
  list(APPEND SDKCONFIG_DEFAULTS "${CMAKE_CURRENT_LIST_DIR}/sdkconfig.local")
endif()

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(paludarium)
