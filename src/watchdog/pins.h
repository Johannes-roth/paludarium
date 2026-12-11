/* GENERATED FILE, do not edit by hand.
 * Made by src/firmware/tools/gen_pins.py from hardware_design/assembly_plan/connections.json
 * (issue #256). After a change to the table run build.py, then gen_pins.py, and commit both.
 *
 * WD-10: the pins of the ATtiny85 as bit numbers of port B, after the connection table,
 * group B, ATtiny85 pinout. Every constant names its connection rows, the pin of the
 * chip, its direction and its function. Directions, levels and pull-ups are set in main.c. */

#ifndef WATCHDOG_PINS_H
#define WATCHDOG_PINS_H

/* B11 · Pin 5 · PB0 · Input · Clear the lockout (B11) */
#define PIN_CLEAR_LOCKOUT 0
/* B18 · Pin 6 · PB1 · Output (Low) · free (B18) */
#define PIN_UNUSED 1
/* B10 · Pin 7 · PB2 · Input · Heartbeat (B10) */
#define PIN_HEARTBEAT 2
/* B08, B09 · Pin 2 · PB3 · Output · Enable main switch (B08) and feedback (B09) */
#define PIN_ENABLE 3
/* B12 · Pin 3 · PB4 · Output · Reset of the ESP32 (B12) */
#define PIN_RESET_ESP 4

/* Port pins without a connection, as the table says: */
/*   PB5 / RESET (pin 1): Reset, stays reset (otherwise no ISP on the Leonardo) */

#endif /* WATCHDOG_PINS_H */
