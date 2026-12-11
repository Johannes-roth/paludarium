/* Program of the external watchdog, ATtiny85 (E222).
 *
 * Only this file touches registers, the logic is in logic/ (E225): every
 * WD_TICK_US the main loop hands the level at PB2 and the number of changes
 * there to wd_tick() and writes its outputs to PB3 and PB4. The lockout
 * (WD-06 to WD-08) follows in its own issue (#337). */

#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/sleep.h>
#include <stdbool.h>
#include <stdint.h>

#include "logic/wd_logic.h"
/* WD-10: the pins, generated from the connection table, group B (#256).
 * PB0 clear the lockout and PB2 heartbeat are inputs with external
 * pull-downs, PB3 enable and PB4 reset of the ESP32 are outputs, PB1 is
 * unused and an output Low. */
#include "pins.h"

/* Timer 0 in CTC mode at F_CPU / 8 counts 1 MHz: one compare every
 * WD_TICK_US. */
#define TIMER0_TOP ((F_CPU / 8UL / 1000000UL) * WD_TICK_US - 1UL)
_Static_assert(F_CPU == 8000000UL, "WD-09: internal oscillator at 8 MHz");
_Static_assert(TIMER0_TOP > 0 && TIMER0_TOP <= 255, "OCR0A is 8 bits");

/* Set by the interrupts, read by the main loop with interrupts off. */
static volatile uint8_t ticks_due;  /* ticks the logic has not seen yet */
static volatile uint8_t hb_changes; /* changes at PB2 since the last tick */
static volatile bool hb_level;      /* PB2 as read with the last change */

static bool read_heartbeat_pin(void) {
  return (PINB & _BV(PIN_HEARTBEAT)) != 0;
}

/* WD-01: a change at PB2. The level is read here, together with the count,
 * so that both always fit together. From the second change within one tick
 * on the interrupt switches itself off until the next tick: two changes in
 * one tick are interference already, and interference in the us range must
 * not take all the time of the CPU from the timer and the main loop (E145). */
ISR(PCINT0_vect) {
  hb_level = read_heartbeat_pin();
  if (hb_changes < UINT8_MAX) hb_changes++;
  if (hb_changes >= 2) PCMSK = 0;
}

ISR(TIMER0_COMPA_vect) {
  if (ticks_due < UINT8_MAX) ticks_due++;
}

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

  /* The tick. */
  TCCR0A = _BV(WGM01); /* CTC, TOP = OCR0A */
  OCR0A = (uint8_t)TIMER0_TOP;
  TCCR0B = _BV(CS01); /* F_CPU / 8 */
  TIMSK = _BV(OCIE0A);

  /* WD-01: every change at PB2. */
  hb_level = read_heartbeat_pin();
  PCMSK = _BV(PIN_HEARTBEAT);
  GIMSK = _BV(PCIE);

  set_sleep_mode(SLEEP_MODE_IDLE); /* the timer runs on in idle */
  sei();

  for (;;) {
    cli();
    if (ticks_due == 0) {
      /* Sleep until the next interrupt. sei right before sleep_cpu takes
       * effect only after it, so no tick is missed in between. */
      sleep_enable();
      sei();
      sleep_cpu();
      sleep_disable();
      continue;
    }
    ticks_due--;
    uint8_t changes = hb_changes;
    bool level = hb_level;
    hb_changes = 0;
    if (PCMSK == 0) {
      /* Interference switched the interrupt off: listen again from here.
       * While PCMSK is 0 a change sets no flag, so first the mask, then
       * clear an old flag, then read the level. A change after that sets
       * the flag and is counted in the next tick. One within these few
       * cycles is in the level without a count: the next tick sees a level
       * that changed without a count, i.e. interference (WD-01), or the
       * level of the next change does not differ, again interference.
       * Either way nothing counts as a heartbeat that was not one. */
      PCMSK = _BV(PIN_HEARTBEAT);
      GIFR = _BV(PCIF);
      hb_level = read_heartbeat_pin();
    }
    sei();

    wd_tick(&state, level, changes);
    write_outputs(&state.outputs);
  }
}
