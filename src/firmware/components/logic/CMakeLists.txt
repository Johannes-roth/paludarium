# The logic of the firmware: plain C++ without ESP-IDF, so that it also builds
# on the computer for the unit tests in test/ (E225).
# pins.h, generated from the connection table, is plain C++ too: the MCP23017
# takes its directions from it.
set(PINS_DIR ${CMAKE_CURRENT_LIST_DIR}/../../main/include)
set(LOGIC_SOURCES src/console_line.cpp src/matrix_frame.cpp src/matrix_power.cpp
                  src/matrix_test_images.cpp src/mcp23017.cpp)

if(ESP_PLATFORM)
  idf_component_register(SRCS ${LOGIC_SOURCES} INCLUDE_DIRS include
                         PRIV_INCLUDE_DIRS ${PINS_DIR})
  target_compile_options(${COMPONENT_LIB} PRIVATE -Wall -Wextra -Werror)
else()
  add_library(logic STATIC ${LOGIC_SOURCES})
  target_include_directories(logic PUBLIC include PRIVATE ${PINS_DIR})
  target_compile_features(logic PUBLIC cxx_std_17)
  target_compile_options(logic PRIVATE -Wall -Wextra -Werror)
endif()
