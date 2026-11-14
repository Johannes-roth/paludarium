/* Logic of the watchdog: plain C without register access, so that it also
 * builds on the computer for the unit tests in test/ (E222, E225).
 * main.c reads the pins, calls this logic and writes its outputs. */
#ifndef WD_LOGIC_H
#define WD_LOGIC_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* What the watchdog drives. */
typedef struct {
  bool enable;    /* PB3: enable of the main switch */
  bool reset_esp; /* PB4: reset of the ESP32 via Q4 */
} wd_outputs_t;

typedef struct {
  wd_outputs_t outputs;
} wd_state_t;

/* Sets the state after the start of the ATtiny. */
void wd_init(wd_state_t *state);

#ifdef __cplusplus
}
#endif

#endif /* WD_LOGIC_H */
