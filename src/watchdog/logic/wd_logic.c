#include "wd_logic.h"

void wd_init(wd_state_t *state) {
  /* WD-10: no enable and no reset from the start. */
  state->outputs.enable = false;
  state->outputs.reset_esp = false;
}
