/* Program of the external watchdog, ATtiny85 (E222).
 *
 * Only this file touches registers, the logic is in logic/ (E225): every
 * WD_TICK_US the main loop hands the level at PB2, the number of changes
 * there and the level at PB0 to wd_tick(), writes its outputs to PB3 and PB4
 * and stores the lockout in the EEPROM when it has changed. */

#include <avr/eeprom.h>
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

/* WD-07: the only byte used in the EEPROM. Its values are in wd_logic.h, it
 * has no initial value here: the Makefile writes only the flash. */
static uint8_t EEMEM eeprom_lockout;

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
  /* WD-10: the levels first, then the directions, so that no output is
   * High for a moment. */
  static const wd_outputs_t outputs_off = {.enable = false, .reset_esp = false};
  write_outputs(&outputs_off);
  DDRB = _BV(PIN_ENABLE) | _BV(PIN_RESET_ESP) | _BV(PIN_UNUSED);

  /* WD-07. eeprom_read_byte() first waits for a write that a reset of the
   * ATtiny did not stop, a few ms with both outputs Low. */
  wd_state_t state;
  wd_init(&state, eeprom_read_byte(&eeprom_lockout));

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

    bool clear_level = (PINB & _BV(PIN_CLEAR_LOCKOUT)) != 0; /* WD-08 */

    wd_tick(&state, level, changes, clear_level);
    write_outputs(&state.outputs);

    /* WD-07: the write only starts here, after the outputs. It takes a few ms
     * and runs by itself, while timer, interrupt and main loop go on: no
     * heartbeat is lost (WD-01). Interrupts are off only for the few cycles
     * that start it, a change at PB2 in them is not lost, only read later. */
    uint8_t eeprom;
    if (wd_eeprom_write_due(&state, eeprom_is_ready(), &eeprom)) {
      eeprom_write_byte(&eeprom_lockout, eeprom);
    }
  }
}
