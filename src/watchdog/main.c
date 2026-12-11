/* Program of the external watchdog, ATtiny85 (E222).
 *
 * Only this file touches registers, the logic is in logic/ (E225). This
 * minimal program sets the pins and then sleeps: it never enables the main
 * switch and never resets the ESP32. The heartbeat, the lockout and the
 * reset (WD-01 to WD-08, WD-12) come with hardware Prio 2. */

#include <avr/io.h>
#include <avr/sleep.h>

#include "logic/wd_logic.h"
/* WD-10: the pins, generated from the connection table, group B (#256).
 * PB0 clear the lockout and PB2 heartbeat are inputs with external
 * pull-downs, PB3 enable and PB4 reset of the ESP32 are outputs, PB1 is
 * unused and an output Low. */
#include "pins.h"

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
