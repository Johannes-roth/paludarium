/* Program of the external watchdog, ATtiny85 (E222).
 *
 * Only this file touches registers, the logic is in logic/ (E225): every
 * WD_TICK_US the main loop hands the level at PB2, the number of changes
 * there and the level at PB0 to wd_tick(), writes its outputs to PB3 and PB4,
 * stores the lockout in the EEPROM when it has changed and feeds the
 * watchdog timer of the ATtiny (WD-13). */

#include <avr/eeprom.h>
#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/sleep.h>
#include <avr/wdt.h>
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

/* WD-13, E242: the watchdog timer of the ATtiny resets it after approx.
 * 250 ms (WDP2, nominal) without being fed, with a reset and never with its
 * interrupt (WDIE 0). The fuse WDTON keeps it on from every start (WD-09),
 * WDE 1 switches it on even if the fuse was forgotten. Changing the time
 * needs the timed sequence of the datasheet: WDCE and WDE together, then
 * within 4 cycles the new value without WDCE. Written here instead of
 * wdt_enable() of avr-libc, which also feeds the timer: the program feeds it
 * at one place only, in the main loop. Interrupts are still off after the
 * start, the asm keeps both writes 1 cycle apart. */
static void set_watchdog_time(void) {
  __asm__ __volatile__(
      "out %[wdtcr], %[change]\n\t"
      "out %[wdtcr], %[value]\n\t"
      :
      : [wdtcr] "I"(_SFR_IO_ADDR(WDTCR)),
        [change] "r"((uint8_t)(_BV(WDCE) | _BV(WDE))),
        [value] "r"((uint8_t)(_BV(WDE) | _BV(WDP2))));
}

static void write_outputs(const wd_outputs_t *outputs) {
  uint8_t port = 0; /* WD-10: no internal pull-ups, PB1 Low */
  if (outputs->enable) port |= _BV(PIN_ENABLE);
  if (outputs->reset_esp) port |= _BV(PIN_RESET_ESP);
  PORTB = port;
}

#ifdef WD_TEST_HANG
/* Only in the test builds of WD-13 for the breadboard (make hang-test), never
 * in build/watchdog.hex: the program hangs on purpose in the first tick in
 * which PB0 is High after it was Low since the start, while PB3 or PB4 is
 * High or the watchdog is locked out. The watchdog timer must then reset it.
 * A High at PB0 that is already there at the start does not hang it again. */
#define WD_HANG_LOOP 1  /* endless loop, the interrupts run on */
#define WD_HANG_SLEEP 2 /* timer 0 stops, the main loop sleeps on */
#if WD_TEST_HANG != WD_HANG_LOOP && WD_TEST_HANG != WD_HANG_SLEEP
#error "WD_TEST_HANG is 1 (loop) or 2 (sleep)"
#endif
static void test_hang(const wd_state_t *state) {
  static bool pb0_was_low;
  bool pb0 = (PINB & _BV(PIN_CLEAR_LOCKOUT)) != 0;
  if (!pb0) {
    pb0_was_low = true;
    return;
  }
  if (!pb0_was_low) return;
  if (!state->outputs.enable && !state->outputs.reset_esp && !state->lockout)
    return;
#if WD_TEST_HANG == WD_HANG_LOOP
  for (;;) {
  }
#else
  TCCR0B = 0;
  cli();
  ticks_due = 0;
  sei();
#endif
}
#endif

int main(void) {
  /* WD-13: the time of the watchdog timer before everything else. With
   * WDTON the timer runs with 16 ms from every reset on, the start code of
   * avr-libc before main() needs a few us of it. */
  set_watchdog_time();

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

#ifdef WD_TEST_HANG
    test_hang(&state);
#endif

    /* WD-13: the only place that feeds the watchdog timer: once per tick,
     * after the logic and the outputs. Waiting for the next tick above
     * does not feed it, so a stopped time base resets the ATtiny too. */
    wdt_reset();
  }
}
