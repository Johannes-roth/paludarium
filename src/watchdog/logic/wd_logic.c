#include "wd_logic.h"

/* The times must fit their counters. */
_Static_assert(WD_RESET_AFTER_TICKS < UINT32_MAX, "since_heartbeat");
_Static_assert(WD_PULSE_MAX_TICKS < UINT16_MAX, "pulse_ticks");
_Static_assert(WD_RESET_PULSE_TICKS > 0 && WD_RESET_PULSE_TICKS <= UINT16_MAX,
               "reset_ticks");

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

void wd_init(wd_state_t *state) {
  /* WD-10: no enable and no reset from the start. */
  state->outputs.enable = false;
  state->outputs.reset_esp = false;
  state->reset_ticks = 0;
  state->interventions = 0;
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
   * valid pulses and two in a row do not. WD-04: the third one enables. */
  if (state->valid_in_row >= WD_HEARTBEATS_TO_ENABLE) {
    state->since_heartbeat = 0;
    state->outage_counted = false;
    state->outputs.enable = true;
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

void wd_tick(wd_state_t *state, bool level, uint8_t changes) {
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
      if (state->interventions < UINT8_MAX) state->interventions++;
    }
  }

  /* WD-03: reset of the ESP32 after approx. 30 s without a valid heartbeat
   * in a row. */
  if (state->since_heartbeat >= WD_RESET_AFTER_TICKS) {
    state->outputs.enable = false;
    state->outputs.reset_esp = true;
    state->reset_ticks = WD_RESET_PULSE_TICKS;
  }
}
