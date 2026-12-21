---
type: topic
status: current
description: Conductivity (EC) with the Atlas Scientific Mini Conductivity K 1.0 Kit, the findings on it, calibration with two points and care of the probe, the review of its connections (#229) and why there is only one probe.
decisions: [E35, E69, E179, E278]
---
# Conductivity (EC)

## Findings

- **Hardly drifts**, because it lacks the reference electrode. Needs only occasional cleaning. The worry about aging concerns practically only pH.
- **Cell constant K=1** is right for fresh water (tap water, aquaculture). K=10 is meant for seawater and brine.
- **Lab probes are not meant for continuous operation:** According to the DFRobot guide, the platinum black layer is damaged if they stay submerged for a long time. For 24/7 in the tank an **industrial probe** is needed.
- **Temperature compensation is mandatory:** Conductivity depends strongly on temperature. Either the probe has its own sensor, or the firmware calculates with the DS18B20 values.
- Conductivity is **not safety-critical:** No actuator depends on it, it only serves the water-change reminder and trends.
- **Galvanic isolation** (sensor and controller without a conductive connection, the signal runs e.g. over an optocoupler): Mutual interference of conductivity and pH does not exist, because there is no pH probe and only one EC probe (E33, E35). The reason is a different one: pump, heater, fogger and later the pipes of the AQ-75C hang in the same water on the common ground (E43). Small leakage currents or interference via the ground could distort the values. The isolated carrier board from Atlas solves this without extra effort.
- **A large measuring range is no drawback:** The EZO-EC measures digitally with automatic range selection, the accuracy refers to the reading. At 200 µS/cm, ±2 % is about ±4 µS/cm. Our own tank water will be at approx. 150–300 µS/cm (user, 19.12.2026; limits in [alarms](../../ux_design/alarms.md)).

## Chosen: Atlas Scientific Mini Conductivity K 1.0 Kit (E69)

[Mini Conductivity K 1.0 Kit](https://atlas-scientific.com/kits/mini-conductivity-k-1-0-kit/), as of 26 October 2026. Values of the probe from the datasheet (Mini Conductivity Probe K 1.0, Gen 3):

| Property | Value | Meaning for us |
|---|---|---|
| Parts | Bought singly since the kit is no longer sold (user, 19.12.2026): EZO-EC circuit, mini conductivity probe K 1.0 (ENV-20-EC-K1.0, approx. 1 m cable with male SMA per Atlas, older datasheets 45 cm), Electrically Isolated EZO Carrier Board **Gen 2** (56.2 × 32 mm, female SMA, four standoffs 11 mm and screws #4-40, a 5-pin header and a 5-pin jumper cable included, datasheet V1.6). No SMA extension | No extra module, no adapter: the probe screws directly onto the carrier board. SMA is a screw-on coaxial connector. The old carrier board (63.1 × 18.4 mm) is not the one meant |
| Measuring range | 5–200,000 µS/cm | Safely covers our own water (approx. 150–300 µS/cm) |
| Accuracy | ±2 % of reading | At 500 µS/cm about ±10 µS/cm, more than enough for trends |
| Probe | Graphite electrodes, service life approx. 10 years | |
| Continuous operation | According to the datasheet permanently and fully submersible in fresh or salt water, up to the SMA connector. The connector itself must stay dry (the kit page lacks this note) | Fits 24/7 in the tank. The SMA connector sits on the carrier board inside the enclosure ([enclosure](../../industrial_design/enclosure.md), R5-02) |
| Temperature | No built-in sensor | Compensation via DS18B20 no. 1, as a substitute no. 2 (E70). The firmware sends the value by command ([control](../../software_design/firmware/control.md)) |
| Interface | I²C, default address 0x64 (check during assembly), alternatively UART | Finished value, no conversion in the firmware (E34). On the second I²C bus (E108), no address conflict with the other modules there. **Ships in UART mode** and is switched to I²C once before it is connected to the bus ([connection table](../connection_table.md), F06) |
| Supply | **3.3 V** | The I²C levels of the EZO board follow its supply, and the ESP32 does not tolerate 5 V on its pins |
| Galvanic isolation | Through the isolated carrier board | Protects against interference via the common ground (see Findings) |
| Calibration | Stored by the EZO board itself, also after a power loss. The dry calibration always comes first (`Cal,dry`, needed only once), then either a single point (`Cal,n`) or two points (`Cal,low,n`, `Cal,high,n`), each with any value. The temperature compensation is 25 °C by default and is not kept after a power loss. If the solution is not within 5 °C of 25 °C, calibrate to the value from the table on the bottle ([Sources](#sources)) | Dry, then two points, 84 and 1413 µS/cm (E278), see [Calibration and care](#calibration-and-care) |
| Price | EZO-EC €67.45 and probe €128.93 at DigiKey, both without VAT, carrier board €32.95 at sensorsandprobes.com ([order Prio 5 and 6](../procurement/order_prio5_6.md)) | |

**Fallback,** if the Atlas parts are no longer available: SEN0451 + ADS1115 module DFR0553 + analog isolator DFR0504 (prices and note on the 5.0 V supply of the isolator in V49). The PT1000 of the probe does not have to be used then.

The rejected DFRobot solution (V49), the EC sensors looked at and the comparison between Atlas and DFRobot are in the [archive](../../archive/09_sensorik_recherche.md#leitwert-ec).

## Calibration and care

**Calibration with two points** (E278), guided in the web app (E54, E179). The two values enclose the tank water (approx. 150–300 µS/cm):

1. `Cal,dry`: the probe dry, in air.
2. `Cal,low,84`: the probe in the 84 µS/cm solution. The reading does **not** change after this command, that is normal (EZO-EC datasheet, page 11).
3. `Cal,high,1413`: the probe in the 1413 µS/cm solution. Only now does the reading change, the calibration is complete.

- **Rinse and dry the probe between the two solutions.** The low one first: a trace of the 1413 solution in the 84 solution would shift its value clearly, the other way round hardly.
- **Before each point, tap the probe** lightly: an air bubble between the two graphite plates distorts the value (probe datasheet, page 8). Then wait until the reading is stable. Before the calibration it may be off by 1–40 % (EZO-EC datasheet, page 11).
- During the calibration the firmware sends no water temperature, after it and after every start it sends it again ([FW-O11](../../software_design/requirements/firmware.md#fw-o11), [FW-C07](../../software_design/requirements/firmware.md#fw-c07)).
- **Solutions:** the set 84 and 1413 µS/cm is ordered ([order Prio 5 and 6](../procurement/order_prio5_6.md)).

**Recalibration is not routinely necessary:** according to the probe datasheet (page 6) the graphite plates do not change. **Cleaning,** because deposits distort the value (pages 8–9): brush soft ones such as biofilm off lightly around the measuring area, hard ones need a chemical cleaner (Atlas sells one). Clean the probe outside the tank, so that no cleaner gets into the water, and rinse it well before it goes back.

## Review of the connections (#229)

Steps 3 and 4 of the technical review ([review](../../project/review.md), “When steps are repeated”) for F06, X11 and U10, caught up on 19.12.2026 before the order (issue [#229](https://github.com/Johannes-roth/paludarium/issues/229)). The failures are FF12 and FF16–FF20 in the [failure analysis](../failure_analysis.md). Basis: datasheet of the carrier board Gen 2 V1.6 and the product pages of Atlas ([Sources](#sources)). **No part is missing from the order.**

| No. | Finding | Rating |
|---|---|---|
| R5-01 | **Low level of the isolator.** The carrier board isolates the bus with an ADM3260 and has 4.7 kΩ pull-ups on both sides. Isolators of this family pull the line on one side only to approx. 0.6–0.9 V Low (values from parts databases and sibling parts, the datasheet of the ADM3260 could not be loaded on 19.12.2026); the ESP32-S3 guarantees a Low only up to 0.25 × 3.3 V ≈ 0.83 V. Which side of the chip faces our bus is not clear: the schematic of Atlas (page 5) labels the pins on our side SDA2/SCL2, which would be the side with the normal Low level, but in this family side 1 is usually the primary side, so the labels may be arbitrary. In practice the threshold of the ESP32 lies higher, and only the bytes the EZO sends are affected (FF19) | open, test in issue [#165](https://github.com/Johannes-roth/paludarium/issues/165): after switching to I²C, with all modules on the second bus, 1000 readings without an I²C error. Not safety-critical (E35) |
| R5-02 | **Probe cable without extension.** The probe has approx. 1 m cable. Path: from the filter chamber (water approx. 12 cm high in the 40 cm tank) up over the rim, through the bridge, down at the back to the plate of the sensors, plus a drip loop. That fits if the plate of the sensors sits at most approx. 30 cm below the tank rim. The male SMA plug (thread 6.2 mm, nut approx. 8 mm) has to go through the lead-through into the enclosure, which must still seal on the thin cable. The cable hangs directly on the SMA connector soldered to the board edge: lifting the probe out for cleaning would pull on it (second look) | fixed: length, lead-through (split grommet or slit insert) and strain relief before the SMA connector as constraints in [enclosure](../../industrial_design/enclosure.md). Cable length when unpacking: issue [#204](https://github.com/Johannes-roth/paludarium/issues/204) |
| R5-03 | **The cable X11 is not 1:1:** 4-pin JST-XH on board C (GND, `+3V3`, SDA, SCL), 5-pin at the carrier board (RX/SCL, TX/SDA, GND, OFF, VCC; pins on the board in the order VCC, OFF, GND, TX, RX, datasheet page 4). A crimping error, or the 5-pin header soldered in turned round, can put `+3V3` on a data line or on GND. So far the pins had no numbers (second look) | fixed: pin table of X11 with the direction of the header ([connection table](../connection_table.md), “Connectors”), the cable checked pin by pin before switching on for the first time (“Checks during assembly”) |
| R5-04 | **X11 plugged in while powered:** the 10 µF at the input of the carrier board can pull the 3.3 V down for a moment, the ESP32 may restart once | accepted (FF20): plug X11 only unpowered |
| R5-05 | **Switching the EZO to I²C** needs either a UART connection for the command or a wire TX–PGND at power-up. PGND is on the isolated side and not on the header of the carrier board (second look) | fixed: switch it on the breadboard before it goes into the carrier board, with the wire TX–PGND at 3.3 V (the LED changes from green to blue), no extra part (issue [#165](https://github.com/Johannes-roth/paludarium/issues/165)) |
| R5-06 | **The 97 mA are without a probe** (datasheet page 3). The isolated supply of the ADM3260 gives at most 150 mW (page 5): with the probe in conductive water the current rises, the reserve at 3.3 V is not known. Too little gives a restart of the EZO or wrong values (FF17, FF12) | open, measure current and 3.3 V with the probe in the calibration solution (issue [#352](https://github.com/Johannes-roth/paludarium/issues/352)). Not safety-critical |

**Step 4** (second look from outside, a Claude without prior knowledge, 19.12.2026): no must-fix, R5-02 to R5-06 completed from it. Accepted from it: OFF stays open on the 1 MΩ pull-up, although moisture could pull it Low (then only FF16). The standoffs are #4-40, not M3: when unpacking, check whether screws for the plate side are included.

**Checked without a finding:** OFF may stay open, it has a 1 MΩ pull-up to VCC on the board (datasheet page 4 and 5). Supply 3.0–5.0 V, at 3.3 V with the EZO-EC 97 mA (datasheet page 3, within the 80–100 mA of A10; the load on the regulator is issue [#352](https://github.com/Johannes-roth/paludarium/issues/352)). Isolated side with its own 3.9 V, its ground never connected to GND (F06), an isolation fault is found by the measurement of issue [#155](https://github.com/Johannes-roth/paludarium/issues/155) (FF18). A restart of the EZO alone resets its temperature compensation, the firmware sends the temperature before every reading (FW-C07, FF17). An EZO in UART mode or a hung EZO holds the second bus: warning, the loads keep running (FC12, FF16). Address 0x64 free on the second bus (C04). The cable X11 stays inside the enclosure, a short there acts like a failure of the 3.3 V regulator (FF20). Interference on the probe cable in the bundle with the fogger cable only gives wrong values (FF12). Availability: EZO-EC and probe at DigiKey and sensorsandprobes.com, the carrier board at sensorsandprobes.com and at Atlas, the fallback is V49.

## Decision: only one EC probe (E35)

There is **one** probe, not two:
- For reasons of money and space only one is possible.
- Conductivity is not safety-critical, no actuator depends on it. Redundancy pays off above all for temperature.
- The probe hardly drifts.
- Two EC probes in the same water could interfere with each other (both send alternating current through the water).

Plausibility instead: an impossibly fast jump is detected (plausibility rule), and the trend can be cross-checked now and then with a low-cost handheld meter.

## Sources

- [EZO-EC datasheet V5.4](https://cdn.sparkfun.com/assets/d/9/1/8/6/EC_EZO_Datasheet_v54.pdf) (Atlas Scientific, revised 23.10.2018, copy at SparkFun, as of 10.11.2026): calibration on pages 10–11, 27 and 52 (dry calibration first and only once, single point `Cal,n` with any value, two points `Cal,low,n` and `Cal,high,n`, calibration kept after a power loss), temperature compensation on pages 11, 30 and 55 (default 25 °C, not kept after a power loss, solution more than 5 °C away from 25 °C: calibrate to the value from the table on the bottle, e.g. 1278 µS/cm at 20 °C for the 1413 solution). Basis for E179 and E278 (read again on 19.12.2026).
- [Mini Conductivity Probe K 1.0, datasheet V2.5](https://files.atlas-scientific.com/Mini_EC_K_1.0_probe.pdf) (Atlas Scientific, revised 10/2025, read on 19.12.2026): range 5–200,000 µS/cm, cable 1 m, male SMA (page 5), recalibration (page 6), air bubbles and cleaning (pages 8–9).
- [Electrically Isolated EZO Carrier Board Gen 2, datasheet V1.6](https://files.atlas-scientific.com/electrically-isolated-ezo-carrier-board.pdf) (Atlas Scientific, as of 19.12.2026): female SMA, supply 3.0–5.0 V, 97 mA at 3.3 V with the EZO-EC, standoffs and screws #4-40 (pages 1–3), pin order and OFF pin (page 4), isolator ADM3260 with 4.7 kΩ pull-ups on both sides and 1 MΩ pull-up at OFF (page 5). Scope of delivery from the [product page](https://atlas-scientific.com/carrier-boards/electrically-isolated-ezo-carrier-board-gen-2/). Basis for the review of the connections.
- [Mini E.C. Probe K 1.0](https://atlas-scientific.com/probes/mini-e-c-probe-k-1-0/) (Atlas Scientific, product page, as of 19.12.2026): cable 1 m, male SMA.
