/* Program of the external watchdog, ATtiny85 (E222).
 *
 * Only this file touches registers, the logic is in logic/ (E225). This
 * minimal program sets the pins and then sleeps: it never enables the main
 * switch and never resets the ESP32. The heartbeat, the lockout and the
 * reset (WD-01 to WD-08, WD-12) come with hardware Prio 2. */

#include <avr/io.h>
#include <avr/sleep.h>

#include "logic/wd_logic.h"

/* WD-10: pins after the connection table, group B. */
#define PIN_CLEAR_LOCKOUT PB0 /* input, external pull-down */
#define PIN_UNUSED PB1        /* unused, output Low */
#define PIN_HEARTBEAT PB2     /* input, external pull-down */
#define PIN_ENABLE PB3        /* output: enable of the main switch */
#define PIN_RESET_ESP PB4     /* output: reset of the ESP32 via Q4 */

static void write_outputs(const wd_outputs_t *outputs) {
  uint8_t port = 0; /* WD-10: no internal pull-ups, PB1 Low */
  if (outputs->enable) port |= _BV(PIN_ENABLE);
  if (outputs->reset_esp) port |= _BV(PIN_RESET_ESP);
  PORTB = port;
}

int main(void) {
  wd_state_t state;
  wd_init(&state);

  /* WD-10: the levels first, then the directions, so that no output is
   * High for a moment. */
  write_outputs(&state.outputs);
  DDRB = _BV(PIN_ENABLE) | _BV(PIN_RESET_ESP) | _BV(PIN_UNUSED);

  set_sleep_mode(SLEEP_MODE_IDLE);
  for (;;) {
    sleep_mode();
  }
}
