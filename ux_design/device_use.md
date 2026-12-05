---
type: topic
status: current
description: "Operation on the device following Calm Tech: what you can do on the device, the three states of the display, the status pixels and the LED matrix."
decisions: [E12, E13, E14, E38, E50, E51, E53, E64, E116, E176, E180, E186, E233]
---
# Operation on the device

## Calm Tech as the overriding design principle

Applies to the whole system, not just alarms:

- Technology demands **as little attention as possible**.
- It informs through the **periphery** (an LED at the corner of the eye) instead of the center (sound, screen).
- It becomes **louder only when really necessary**.
- It stays understandable even during failures.

The device stands in the bedroom: **Dark and quiet is the normal state.**

## Local operation on the device

Everything here works without Wi-Fi and without internet.

### What you can do on the device (E51)

On the device there is only what you need on site. In daily use the web app is the control center ([platform](../software_design/platform.md)). What makes sense without standing in front of the device can also be done there. **Only on the device** is what only makes sense when you stand in front of it and look: clearing the watchdog lockout and the component test (E50).

| Function | Notes | Where in the interaction concept |
|---|---|---|
| **Status at a glance** | Traffic light, sensor values, what is running right now | Status pages in the carousel |
| **Info page** | Wi-Fi, cloud and Matter status, firmware version, uptime, reason for the last restart (watchdog, voltage dip, crash), error code to write down when debugging | Menu → Info |
| **Read and acknowledge alarms and errors** | Acknowledging means “known, as long as it does not get worse” (see [alarms](alarms.md)) | Alarm page, button “Seen” (E63) |
| **Actions** | With built-in logic and protection, e.g. fog now (one fog session), refill now (runs until the sensor, with the limit per refill operation, [FW-S46](../software_design/requirements/firmware.md#fw-s46)), fertilize now (one daily dose, E165, [FW-O09](../software_design/requirements/firmware.md#fw-o09)). **A running action can be stopped**, also an automatic fog session (E57) | Start in the menu, stop on the action page |
| **Maintenance mode** on and off | With an expiry time (E17). Advance warning shortly before the end, extend or end (E56, [FW-O08](../software_design/requirements/firmware.md#fw-o08)). When it ends, a push notification arrives, on the phone you enter what was done (E55) | Start in the menu, everything else on the maintenance page |
| **Component test** | Single parts raw on and off, the protective cut-offs stay active (E176). **Only in maintenance mode**, ends with it. **Only on the device** (E50): Switching a part on raw without seeing what happens makes no sense | Maintenance page → Test (E65) |
| **Clear the watchdog lockout** | **Only on the device** (E53). Whoever clears a safety lockout should stand in front of it and see whether something smokes, drips or smells | Lockout page, button “Re-enable” |
| **Clear an ATO error** | On the device and in the web app (E53). A timeout usually means reservoir empty or sensor dirty, this can also be cleared remotely | Error page, button “Re-enable” |

**Deliberately not on the device** (V36, V39):
- **Calibration** of pumps, conductivity probe and the offset of the temperature probes: guided in the web app, the device only carries it out (E54, E179).
- **Entries** such as reservoir filled, sensors cleaned, water change: on the phone (E55).
- **Test alarm:** button in the web app (E27).
- Trigger and reset the **day start** and **end the day early**: web app, additionally the shortcuts on the iPhone (E18, E50, E180, E209).
- **Limits and all other settings:** web app (E52).
- **Restart:** The watchdog does that itself when there are problems. Otherwise you stand in front of it and pull the plug.
- **Factory reset, pairing mode, account linking:** Setup via Apple Home, reset via USB on the laptop (see “Setup” in [apple_home](../software_design/apple_home.md)).
- **Light on briefly, feeding pause:** Light via Apple Home, for feeding maintenance mode is enough (V39).

### Three states of the display

1. **Idle** (99 % of the time): Everything is dark, only a few pixels of the matrix breathe faintly. During maintenance the maintenance page is on instead (E64).
2. **A glance in passing:** The status pixels show the traffic light. A short turn wakes the matrix and shows the most important page, without moving or triggering anything (E62).
3. **Operating:** Browse through pages, trigger actions (e.g. fog), start maintenance.

### Status pixels: dark must not be ambiguous

“Everything dark” could also mean “device dead”. Therefore:
- **A few pixels of the matrix breathe very faintly** (like the LED on MacBooks used to), also in the quiet hours, their brightness follows the ambient light sensor (E186). Breathing means “I am alive”.
- Since the breathing is produced by the firmware, it stops at a crash. **Standstill means “something is not right”.**
- Color as traffic light: green/neutral = ok, yellow = warning, red = alarm, also in the quiet hours (E218).

**No separate status LED** next to the matrix, for design reasons (E12). **Deliberately accepted:** If the matrix itself fails (panel, cable, driver), the device shows nothing at all locally any more and does not notice it either. Then push and the piezo (sounder, [sound_design](sound_design.md)) remain, and the alive-signal monitor in the cloud notices when the whole device goes silent. For debugging with the enclosure open, the RGB LED on the ESP32 board is enough.

**Matrix when the firmware crashes:** The matrix goes dark. On every crash (panic) the firmware first drives OE (*Output Enable*, the signal that turns on the LEDs of the matrix) to “off”, before the ESP32 halts and waits for the restart by the watchdog (E233, [FW-S60](../software_design/requirements/firmware.md#fw-s60), [WD-03](../software_design/requirements/watchdog.md#wd-03)). Without it, one row lit brightly until the restart (breadboard, issue [#176](https://github.com/Johannes-roth/paludarium/issues/176), [led_matrix](../hardware_design/display_and_controls/led_matrix.md#safe-state-on-crash)).

**Matrix without 3.3 V (E116):** If the 3.3 V regulator of the DevKitC fails or the DevKitC is pulled while powered, one row can light up permanently. This is deliberately accepted. **Operating note:** If one row is bright and nothing moves, briefly disconnect the device from power, open the enclosure, pull the matrix connector X5 and plug the device in again. The circulation pump then keeps running, the matrix stays dark until the repair.

### LED matrix

- **Lights up only when there is something to report or when the encoder is used.** Exception: During maintenance the maintenance page stays on (E64).
- Automatic dimming via ambient light sensor (LED matrices are often still bright at the lowest level). If the sensor does not answer, the brightest step (E186).
- Quiet hours: off except the breathing pixels in their traffic-light color (E186, E218), wake up via encoder.
- **Own symbol language:** Few own icons (drop, thermometer, fog cloud, wave) plus numbers instead of scrolling text. **In addition short text labels** for everything a press triggers (E61). With a small pixel font about 10–12 characters fit in a line, so the labels must stay short.
- **RGB** (E38): Houkem P1.25, 64 × 32 pixels, visible area 80 × 40 mm. Details in [led_matrix](../hardware_design/display_and_controls/led_matrix.md).
