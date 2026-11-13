// Unit tests of the watchdog logic.
#include <gtest/gtest.h>

#include "wd_logic.h"

TEST(WdLogic, WD_10_no_enable_and_no_reset_at_start) {
  wd_state_t state;
  state.outputs.enable = true;  // whatever was in memory before
  state.outputs.reset_esp = true;
  wd_init(&state);
  EXPECT_FALSE(state.outputs.enable);
  EXPECT_FALSE(state.outputs.reset_esp);
}
