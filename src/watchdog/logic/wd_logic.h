/* Logic of the watchdog: plain C without register access, so that it also
 * builds on the computer for the unit tests in test/ (E222, E225).
 * main.c reads the pins, calls this logic and writes its outputs.
 *
 * The logic runs in steps of WD_TICK_US: main.c calls wd_tick() once per
 * tick with the level at PB2 and the number of changes there since the last
 * tick. All times below are counted in ticks. */
#ifndef WD_LOGIC_H
#define WD_LOGIC_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* One tick. 250 us measure the pulse lengths of WD-01 finely enough: a
 * pulse of 1 ms stays below 2 ms even with the clock of the ATtiny 10 % off
 * (E202 (8)). */
#define WD_TICK_US 250u
#define WD_MS_TO_TICKS(ms) ((uint32_t)(ms) * 1000u / WD_TICK_US)

/* WD-01: a heartbeat is a pulse of 2-20 ms that starts at least 100 ms
 * after the start of the previous pulse of any kind (E240). */
#define WD_PULSE_MIN_TICKS WD_MS_TO_TICKS(2)
#define WD_PULSE_MAX_TICKS WD_MS_TO_TICKS(20)
#define WD_SPACING_MIN_TICKS WD_MS_TO_TICKS(100)

/* WD-04: enable with the third valid heartbeat in a row, a gap of more than
 * approx. 1 s starts the count again. */
#define WD_HEARTBEATS_TO_ENABLE 3u
#define WD_GAP_MAX_TICKS WD_MS_TO_TICKS(1000)

/* WD-02: enable off after approx. 3 s without a valid heartbeat in a row
 * (WD-05). */
#define WD_DISABLE_AFTER_TICKS WD_MS_TO_TICKS(3000)

/* WD-03: reset of the ESP32 after approx. 30 s without a valid heartbeat in
 * a row (WD-05), PB4 High for approx. 100 ms. */
#define WD_RESET_AFTER_TICKS WD_MS_TO_TICKS(30000)
#define WD_RESET_PULSE_TICKS WD_MS_TO_TICKS(100)

/* What the watchdog drives. */
typedef struct {
  bool enable;    /* PB3: enable of the main switch */
  bool reset_esp; /* PB4: reset of the ESP32 via Q4 */
} wd_outputs_t;

typedef struct {
  wd_outputs_t outputs;
  /* WD-05, E241: ticks since the last valid heartbeat that was at least the
   * third in a row (WD-04), or since the own start or the end of the reset
   * as long as no such row has come. */
  uint32_t since_heartbeat;
  /* WD-04: ticks since the last valid heartbeat of any place in a row, for
   * the gap of approx. 1 s. */
  uint32_t since_valid;
  /* WD-01, E240: ticks since the start of the previous pulse. */
  uint32_t since_pulse_start;
  uint16_t pulse_ticks;    /* length of the pulse in progress */
  uint16_t reset_ticks;    /* ticks left of the reset pulse, 0: no reset */
  uint8_t valid_in_row;    /* WD-04: valid heartbeats in a row */
  uint8_t interventions;   /* WD-02, WD-05: counter, the lockout uses it */
  bool level;              /* level at PB2 after the last tick */
  bool had_pulse;          /* a previous pulse exists (WD-01) */
  bool pulse_active;       /* a pulse is in progress */
  bool pulse_invalid;      /* the pulse in progress cannot be valid */
  bool outage_counted;     /* WD-02: this outage is already counted */
} wd_state_t;

/* Sets the state after the start of the ATtiny. */
void wd_init(wd_state_t *state);

/* One tick: changes is the number of changes at PB2 during it (a count
 * that stopped at 2 is enough), level the level of PB2 as read with the last
 * of them. After interference the level may be old: the next tick then sees
 * a level that changed without a change, which is interference again. */
void wd_tick(wd_state_t *state, bool level, uint8_t changes);

#ifdef __cplusplus
}
#endif

#endif /* WD_LOGIC_H */
