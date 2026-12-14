# The logic of the firmware: plain C++ without ESP-IDF, so that it also builds
# on the computer for the unit tests in test/ (E225).
set(LOGIC_SOURCES src/co2_feedback.cpp src/console_line.cpp src/control_loop.cpp src/day_plan.cpp src/encoder.cpp src/full_self_test.cpp src/local_time.cpp src/locks.cpp
                  src/matrix_frame.cpp
                  src/matrix_power.cpp src/matrix_test_images.cpp src/main_switch.cpp src/mcp23017.cpp
                  src/mcp23017_supervisor.cpp src/re_enable.cpp src/restart_notice.cpp src/rtc.cpp src/update.cpp
                  src/update_receiver.cpp)

if(ESP_PLATFORM)
  idf_component_register(SRCS ${LOGIC_SOURCES} INCLUDE_DIRS include
                         PRIV_REQUIRES pins)
  target_compile_options(${COMPONENT_LIB} PRIVATE -Wall -Wextra -Werror)
else()
  add_library(logic STATIC ${LOGIC_SOURCES})
  # pins.h is plain C++ too: the MCP23017 takes its directions from it.
  target_include_directories(logic PUBLIC include PRIVATE ../pins/include)
  target_compile_features(logic PUBLIC cxx_std_17)
  target_compile_options(logic PRIVATE -Wall -Wextra -Werror)
endif()
