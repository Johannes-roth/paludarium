#include "wd_logic.h"

/* The times must fit their counters. */
_Static_assert(WD_RESET_AFTER_TICKS < UINT32_MAX, "since_heartbeat");
_Static_assert(WD_PULSE_MAX_TICKS < UINT16_MAX, "pulse_ticks");
_Static_assert(WD_RESET_PULSE_TICKS > 0 && WD_RESET_PULSE_TICKS <= UINT16_MAX,
               "reset_ticks");
_Static_assert(WD_LOCKOUT_WINDOW_TICKS == 24ull * 3600 * 1000000 / WD_TICK_US,
               "24 h must not overflow 32 bits");
_Static_assert(WD_LOCKOUT_WINDOW_TICKS < UINT32_MAX, "since_intervention");
_Static_assert(WD_CLEAR_MAX_TICKS < UINT16_MAX, "clear_ticks");

static void count_up32(uint32_t *ticks) {
  if (*ticks < UINT32_MAX) (*ticks)++;
}

static void count_up16(uint16_t *ticks) {
  if (*ticks < UINT16_MAX) (*ticks)++;
}

/* WD-04, WD-05: after the own start and after a reset of the ESP32 the
 * count starts again and the times run from here. A pulse that is still
 * High here began before and does not count (WD-03). */
static void start_watching(wd_state_t *state) {
  state->since_heartbeat = 0;
  state->since_valid = 0;
  state->pulse_ticks = 0;
  state->valid_in_row = 0;
  state->pulse_active = false;
  state->pulse_invalid = false;
  state->outage_counted = false;
}

/* WD-08, E199, E245: the counter of interventions is zero. */
static void forget_interventions(wd_state_t *state) {
  for (uint8_t i = 0; i < WD_LOCKOUT_INTERVENTIONS; i++) {
    state->since_intervention[i] = UINT32_MAX;
  }
}

void wd_init(wd_state_t *state, uint8_t eeprom) {
  /* WD-10: no enable and no reset from the start. */
  state->outputs.enable = false;
  state->outputs.reset_esp = false;
  state->reset_ticks = 0;
  /* WD-07: the lockout survives a power outage, the counter does not. A
   * value that only a cut-off write leaves is a lockout (wd_logic.h). */
  state->lockout = eeprom != WD_EEPROM_NO_LOCKOUT;
  state->lockout_stored = state->lockout;
  forget_interventions(state);
  /* WD-08: nobody knows how long a High at the start has lasted already, so
   * it counts as too long. A Low sets this to 0 with the first tick. */
  state->clear_ticks = UINT16_MAX;
  /* WD-10: external pull-down, the input idles Low. A High at the start is
   * no rising edge (WD-01: only changes count). */
  state->level = false;
  state->since_pulse_start = 0;
  state->had_pulse = false;
  start_watching(state);
}

/* WD-01, E240: every pulse is the previous one for the next, valid or not,
 * also one during the reset of the ESP32. */
static bool spacing_ok_and_restart(wd_state_t *state) {
  bool ok = !state->had_pulse ||
            state->since_pulse_start >= WD_SPACING_MIN_TICKS;
  state->had_pulse = true;
  state->since_pulse_start = 0;
  return ok;
}

static void pulse_starts(wd_state_t *state) {
  bool spacing_ok = spacing_ok_and_restart(state);
  state->pulse_active = true;
  state->pulse_ticks = 0;
  state->pulse_invalid = !spacing_ok;
}

/* WD-01: more changes than one edge in one tick is a pulse too short to
 * measure, i.e. interference. It is an invalid pulse (WD-04: the count
 * starts again) and the previous pulse for the next one (E240). If the
 * input is High after it, that High is part of it and cannot be valid. */
static void interference(wd_state_t *state, bool level) {
  (void)spacing_ok_and_restart(state);
  state->valid_in_row = 0;
  state->pulse_active = level;
  state->pulse_ticks = 0;
  state->pulse_invalid = true;
}

static void valid_heartbeat(wd_state_t *state) {
  /* WD-04: a gap of more than approx. 1 s starts the count again. */
  if (state->since_valid > WD_GAP_MAX_TICKS) state->valid_in_row = 0;
  state->since_valid = 0;
  if (state->valid_in_row < WD_HEARTBEATS_TO_ENABLE) state->valid_in_row++;
  /* WD-05, E241: only a heartbeat that is at least the third in a row
   * restarts the times, and the next outage is a new one (WD-02). Single
   * valid pulses and two in a row do not. WD-04: the third one enables,
   * WD-06: but not during a lockout. */
  if (state->valid_in_row >= WD_HEARTBEATS_TO_ENABLE) {
    state->since_heartbeat = 0;
    state->outage_counted = false;
    state->outputs.enable = !state->lockout;
  }
}

static void pulse_ends(wd_state_t *state) {
  state->pulse_active = false;
  /* WD-01: 2-20 ms long and far enough from the previous pulse. */
  bool valid = !state->pulse_invalid &&
               state->pulse_ticks >= WD_PULSE_MIN_TICKS &&
               state->pulse_ticks <= WD_PULSE_MAX_TICKS;
  if (valid) {
    valid_heartbeat(state);
  } else {
    state->valid_in_row = 0; /* WD-04 */
  }
}

uint8_t wd_interventions(const wd_state_t *state) {
  uint8_t count = 0;
  for (uint8_t i = 0; i < WD_LOCKOUT_INTERVENTIONS; i++) {
    if (state->since_intervention[i] <= WD_LOCKOUT_WINDOW_TICKS) count++;
  }
  return count;
}

/* WD-02, WD-05: an outage counts as an intervention. WD-06: the fifth within
 * 24 h locks out. */
static void intervention(wd_state_t *state) {
  for (uint8_t i = WD_LOCKOUT_INTERVENTIONS - 1; i > 0; i--) {
    state->since_intervention[i] = state->since_intervention[i - 1];
  }
  state->since_intervention[0] = 0;
  if (wd_interventions(state) >= WD_LOCKOUT_INTERVENTIONS) {
    state->lockout = true;
  }
}

/* WD-08, E245: the pattern has come. It always sets the counter of
 * interventions to zero. Without a lockout it changes nothing else. */
static void clear_lockout(wd_state_t *state) {
  forget_interventions(state);
  if (!state->lockout) return;
  state->lockout = false;
  /* WD-04: the enable comes only with the third valid heartbeat from here on.
   * A pulse that is still High began before and does not count. */
  state->valid_in_row = 0;
  state->pulse_active = false;
}

/* WD-08: PB0 High for 2.5-5 s, then Low. A High that stays never ends. */
static void watch_clear_pattern(wd_state_t *state, bool clear_level) {
  if (clear_level) {
    count_up16(&state->clear_ticks);
    return;
  }
  bool pattern = state->clear_ticks >= WD_CLEAR_MIN_TICKS &&
                 state->clear_ticks <= WD_CLEAR_MAX_TICKS;
  state->clear_ticks = 0;
  if (pattern) clear_lockout(state);
}

bool wd_eeprom_write_due(wd_state_t *state, bool ready, uint8_t *eeprom) {
  if (!ready || state->lockout == state->lockout_stored) return false;
  state->lockout_stored = state->lockout;
  *eeprom = state->lockout ? WD_EEPROM_LOCKOUT : WD_EEPROM_NO_LOCKOUT;
  return true;
}

void wd_tick(wd_state_t *state, bool level, uint8_t changes,
             bool clear_level) {
  /* WD-06, WD-08: these times run on during a reset of the ESP32. */
  for (uint8_t i = 0; i < WD_LOCKOUT_INTERVENTIONS; i++) {
    count_up32(&state->since_intervention[i]);
  }
  watch_clear_pattern(state, clear_level);

  count_up32(&state->since_pulse_start);

  if (state->reset_ticks > 0) {
    /* WD-03: pulses during the reset do not count as heartbeats, but every
     * change there is the previous pulse for the next (E240), also a falling
     * edge: stricter than start to start, in doubt too often. The level is
     * kept, so that a High that lasts beyond the reset is no rising edge. */
    if (changes != 0 || level != state->level) {
      (void)spacing_ok_and_restart(state);
    }
    state->level = level;
    state->reset_ticks--;
    if (state->reset_ticks == 0) {
      state->outputs.reset_esp = false;
      start_watching(state); /* WD-04, WD-05 */
    }
    return;
  }

  count_up32(&state->since_heartbeat);
  count_up32(&state->since_valid);
  if (state->pulse_active) count_up16(&state->pulse_ticks);

  /* WD-01: only changes at the input count. One change that turns the level
   * is an edge, anything else in one tick is interference. */
  bool edge = changes == 1 && level != state->level;
  bool quiet = changes == 0 && level == state->level;
  state->level = level;
  if (edge && level) {
    pulse_starts(state);
  } else if (edge) {
    if (state->pulse_active) pulse_ends(state);
  } else if (!quiet) {
    interference(state, level);
  }

  /* WD-02, WD-05: enable off after approx. 3 s without a valid heartbeat in
   * a row, and the outage counts once. WD-04: a row begun before the outage
   * starts again with it. Only once: a row that grows during the outage
   * must be able to end it (E241). */
  if (state->since_heartbeat >= WD_DISABLE_AFTER_TICKS) {
    state->outputs.enable = false;
    if (!state->outage_counted) {
      state->outage_counted = true;
      state->valid_in_row = 0;
      intervention(state);
    }
  }

  /* WD-03: reset of the ESP32 after approx. 30 s without a valid heartbeat
   * in a row, WD-12: also during a lockout. */
  if (state->since_heartbeat >= WD_RESET_AFTER_TICKS) {
    state->outputs.enable = false;
    state->outputs.reset_esp = true;
    state->reset_ticks = WD_RESET_PULSE_TICKS;
  }
}
