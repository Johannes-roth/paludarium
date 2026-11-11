---
type: topic
status: current
description: Water level with two optical sensors DFRobot SEN0205 at two level points, with principle, arrangement, mounting location and maintenance.
decisions: [E31, E92, E160, E161, E185]
---
# Water level

## Decision: the classic, two optical sensors at different heights (E31)

Target level + overfill protection, plus run-time limits. Arrangement and logic are [below](#arrangement-two-level-points-instead-of-two-identical-sensors) and in [control](../../software_design/firmware/control.md). Proven, cheap, digital, nothing to calibrate. Alternatives that are rather experimental are not pursued further.

## Chosen: DFRobot SEN0205

[Gravity: Photoelectric High Accuracy Liquid Level Sensor (SEN0205, type FS-IR02)](https://www.dfrobot.com/product-1470.html), as of 18 October 2026:

| Property | Value | Meaning for us |
|---|---|---|
| Principle | Optical (prism, IR), no moving parts | Fits “no moving parts” |
| Supply | 5 V | Operation at 5 V |
| Output | Digital level: low < 0.1 V, high > 4.6 V (at 5 V), up to 12 mA. **High in water, Low in air** | Not directly to 3.3 V inputs. Adapted via Schottky diode and pull-up at the MCP23017, a cable that has come off then reads “wet” (E92, [connection table](../connection_table.md)) |
| Accuracy | ±0.5 mm switching point | More than enough |
| Form factor | 28 × 28 mm, PC housing, 45 cm cable, converter board included | Print the holder ourselves |
| Temperature | −25 to 105 °C | Not critical |
| Service life | According to the manufacturer 50,000 h | About 5.7 years of continuous operation |
| Price | $6.90 | Two pieces plus a spare cost almost nothing |

**Keep in mind:**
- **Stray light:** The manufacturer warns against bright light and direct sun. The tank lamp shines directly onto the water → the sensors sit shaded in the filter chamber (mounting location below). Test on the prototype with the light on and off.
- **Biofilm** on the prism: see [below](#maintenance-biofilm-on-the-prism-tip) (plausibility rule, wipe monthly).
- **Splash water and condensation** on the tip could fake “wet”, above all at the overfill sensor above the waterline while the fogger runs. Check on the prototype.

An ultrasonic sensor for a continuous level is rejected (V23), the research on it is in the [archive](../../archive/09_sensorik_recherche.md#verworfen-ultraschall-v23).

## Water level and ATO

### Principle of the optical sensors

Small plastic or stainless steel bodies (about the size of a thumbnail, with M8/M12 thread or adhesive holder) with a transparent prism tip. Inside sit an IR LED and a phototransistor. If the tip is in air, the light is reflected internally; if it dips into water, the light refracts out and the signal flips digitally.

### Arrangement: two level points instead of two identical sensors

| Sensor | Height | Function |
|---|---|---|
| **Sensor 1** | Target level | Reports “water has dropped” → peristaltic pump runs until the sensor is wet again |
| **Sensor 2** | Somewhat higher | **Overfill protection.** If it ever gets wet, something has gone wrong → pump hard off, alarm |

On top of that come in software a **maximum pump run time per refill operation and per day** and physically the **limited reservoir**. For the safety-critical direction (overfilling) there are thus four independent layers of protection: target-level sensor, overfill sensor, run-time monitor, reservoir volume.

**Role decided (E160):** It stays as in the table: sensor 1 starts and stops, sensor 2 is only the overfill protection. Starting from the target level costs several small refill operations a day instead of 1–3 large ones, but keeps the overfill sensor as a layer of protection of its own (V88).

The sensors sit in a **stilling tube** (against waves, from the pump research). The firmware additionally debounces their signals over time: “dry” counts only after a long time without a break, “wet” after a short one ([FW-C06](../../software_design/requirements/firmware.md#fw-c06), E160, [control](../../software_design/firmware/control.md)).

**Mounting location (E185):** in filter chamber 3 of the Terra 30, next to the pump. The chamber is always covered by the filter lid and dark (no stray light). K1 is ruled out, the Mistflow splashes there. Whether the level in K3 differs from the front tank while the pump runs is open ([open_questions](../../project/open_questions.md), “Level difference between front tank and K3”). The level must also suit the Mistflow: its sensor should be approx. 1 cm below the surface, and the pump must always stay under water ([paludarium](../../industrial_design/paludarium.md)).

### Maintenance: biofilm on the prism tip

Algae or biofilm can at some point fake “permanently wet”. Then the system never refills and the level drops unnoticed. Countermeasures:
- Briefly wipe the tip once a month along with the weekly pH measurement.
- Plausibility rule in software: **“No single refill operation for a long time → warning”** ([FW-S50](../../software_design/requirements/firmware.md#fw-s50)). In an open tank with a fogger, “no evaporation” is physically impossible.
