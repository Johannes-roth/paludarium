---
type: topic
status: current
description: Conductivity (EC) with the Atlas Scientific Mini Conductivity K 1.0 Kit, the findings on it and why there is only one probe.
decisions: [E35, E69, E179]
---
# Conductivity (EC)

## Findings

- **Hardly drifts**, because it lacks the reference electrode. Needs only occasional cleaning. The worry about aging concerns practically only pH.
- **Cell constant K=1** is right for fresh water (tap water, aquaculture). K=10 is meant for seawater and brine.
- **Lab probes are not meant for continuous operation:** According to the DFRobot guide, the platinum black layer is damaged if they stay submerged for a long time. For 24/7 in the tank an **industrial probe** is needed.
- **Temperature compensation is mandatory:** Conductivity depends strongly on temperature. Either the probe has its own sensor, or the firmware calculates with the DS18B20 values.
- Conductivity is **not safety-critical:** No actuator depends on it, it only serves the water-change reminder and trends.
- **Galvanic isolation** (sensor and controller without a conductive connection, the signal runs e.g. over an optocoupler): Mutual interference of conductivity and pH does not exist, because there is no pH probe and only one EC probe (E33, E35). The reason is a different one: pump, heater, fogger and later the pipes of the AQ-75C hang in the same water on the common ground (E43). Small leakage currents or interference via the ground could distort the values. The isolated carrier board from Atlas solves this without extra effort.
- **A large measuring range is no drawback:** The EZO-EC measures digitally with automatic range selection, the accuracy refers to the reading. At 500 µS/cm, ±2 % is about ±10 µS/cm. Our own tank water is at approx. 200–1000 µS/cm, not below.

## Chosen: Atlas Scientific Mini Conductivity K 1.0 Kit (E69)

[Mini Conductivity K 1.0 Kit](https://atlas-scientific.com/kits/mini-conductivity-k-1-0-kit/), as of 26 October 2026. Values of the probe from the datasheet (Mini Conductivity Probe K 1.0, Gen 3):

| Property | Value | Meaning for us |
|---|---|---|
| Scope of delivery | EZO-EC circuit, mini conductivity probe K 1.0, 3 m SMA extension cable, electrically isolated EZO carrier board | Everything included, no extra module. SMA is a screw-on coaxial connector |
| Measuring range | 5–200,000 µS/cm | Safely covers our own water (approx. 200–1000 µS/cm) |
| Accuracy | ±2 % of reading | At 500 µS/cm about ±10 µS/cm, more than enough for trends |
| Probe | Graphite electrodes, service life approx. 10 years | |
| Continuous operation | According to the datasheet permanently and fully submersible in fresh or salt water, up to the SMA connector. The connector itself must stay dry (the kit page lacks this note) | Fits 24/7 in the tank. Route plug connections dry ([enclosure](../../industrial_design/enclosure.md)) |
| Temperature | No built-in sensor | Compensation via DS18B20 no. 1, as a substitute no. 2 (E70). The firmware sends the value by command ([control](../../software_design/firmware/control.md)) |
| Interface | I²C, default address 0x64 (check during assembly), alternatively UART | Finished value, no conversion in the firmware (E34). On the second I²C bus (E108), no address conflict with the other modules there. **Ships in UART mode** and is switched to I²C once before it is connected to the bus ([connection table](../connection_table.md), F06) |
| Supply | **3.3 V** | The I²C levels of the EZO board follow its supply, and the ESP32 does not tolerate 5 V on its pins |
| Galvanic isolation | Through the isolated carrier board | Protects against interference via the common ground (see Findings) |
| Calibration | Stored by the EZO board itself, also after a power loss. The dry calibration always comes first (`Cal,dry`, needed only once), then a single point with any value (`Cal,n`), two points (`Cal,low,n`, `Cal,high,n`) are possible. The temperature compensation is 25 °C by default and is not kept after a power loss. If the solution is not within 5 °C of 25 °C, calibrate to the value from the table on the bottle ([Sources](#sources)) | Dry, then one point with the value of the solution on hand, guided in the web app (E54, E179). During the calibration the firmware sends no water temperature, after every start it sends it again. A calibration solution is on hand ([order list](../procurement/order_list.md), “Already on hand”): that of the user's Milwaukee EC handheld meter, its value is read off the bottle (user, 19.12.2026) |
| Price | The kit is not available as a kit any more (user, 19.12.2026): the same parts singly, EZO-EC €67.45 and probe €128.93 at DigiKey, carrier board €32.95 at sensorsandprobes.com, without the 3 m SMA extension ([order Prio 5 and 6](../procurement/order_prio5_6.md)) | The probe has approx. 1 m cable per Atlas (older datasheets 45 cm) |

**Fallback,** if the Atlas parts are no longer available: SEN0451 + ADS1115 module DFR0553 + analog isolator DFR0504 (prices and note on the 5.0 V supply of the isolator in V49). The PT1000 of the probe does not have to be used then.

The rejected DFRobot solution (V49), the EC sensors looked at and the comparison between Atlas and DFRobot are in the [archive](../../archive/09_sensorik_recherche.md#leitwert-ec).

## Decision: only one EC probe (E35)

There is **one** probe, not two:
- For reasons of money and space only one is possible.
- Conductivity is not safety-critical, no actuator depends on it. Redundancy pays off above all for temperature.
- The probe hardly drifts.
- Two EC probes in the same water could interfere with each other (both send alternating current through the water).

Plausibility instead: an impossibly fast jump is detected (plausibility rule), and the trend can be cross-checked now and then with a low-cost handheld meter.

## Sources

- [EZO-EC datasheet V5.4](https://cdn.sparkfun.com/assets/d/9/1/8/6/EC_EZO_Datasheet_v54.pdf) (Atlas Scientific, revised 23.10.2018, copy at SparkFun, as of 10.11.2026): calibration on pages 10–11, 27 and 52 (dry calibration first and only once, single point `Cal,n` with any value, two points `Cal,low,n` and `Cal,high,n`, calibration kept after a power loss), temperature compensation on pages 11, 30 and 55 (default 25 °C, not kept after a power loss, solution more than 5 °C away from 25 °C: calibrate to the value from the table on the bottle, e.g. 1278 µS/cm at 20 °C for the 1413 solution). Basis for E179.
