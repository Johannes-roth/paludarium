---
type: topic
status: current
description: ATO pump and fertilizer pump DFRobot DFR0523, with the requirement, volume, choice and implementation.
decisions: [E36, E42, E96, E108, E112]
---
# Dosing pumps: ATO and fertilizer

How the device refills (ATO, *auto top-off*) and fertilizes: both pumps are a DFRobot DFR0523. This is what the research found, which pump was chosen and how it is installed. The pumps that were reviewed are in the [archive](../../archive/10_aktorik_recherche.md), the compact parts list in [hardware_design/overview](../overview.md), the level sensors in [water_level](../sensors/water_level.md).

## Requirement

| Quantity | Value |
|---|---|
| Water surface | approx. **595 cm²** in the front tank, plus the filter chambers. What counts is in [paludarium](../../industrial_design/paludarium.md#water-level-and-pump), “Water surface” |
| Distance between the level sensors | 3 mm = 0.3 cm |
| **Volume between the sensors** | **approx. 180 ml** |
| Evaporation (**assumption**, not yet measured) | approx. 2 l per week ≈ 285 ml per day |
| From that | under 10 minutes running time per day, in several small refill operations, because sensor 1 starts and stops (E160) |

- Evaporation of 2 l per week corresponds to just under 5 mm of water level per day. That is set rather high (fogger, open tank). Measure it in operation, the platform shows the real value anyway as the RO water pumped per day ([WA-V04](../../software_design/requirements/web_app.md#wa-v04)).
- Further requirements: control via the ESP32 (no ready-made device), as quiet as possible (bedroom), as compact as possible.

## Finding: volume

- **Manufacturer figures are not comparable.** Measurement distance, speed and surface are not stated. Example: Whadda Mini “< 40 dB”, Kamoer KPCS200 “≤ 60 dB”. Mathematically that would be a factor of 100 in sound power, but is very likely an artifact of the measurement methods.
- **Stepper motors are not automatically quiet.** Detent noise, resonances and, depending on the driver, chopper whine (A4988 markedly worse than TMC2209).
- **The loudest source is often not the motor at all,** but the tube being squeezed and springing back. With three rollers and 40 rpm that gives a low-frequency clacking that no motor change removes.
- **Most effective lever: decoupling.** Do not screw the pump directly onto furniture wood, but onto Sorbothane or foam rubber, or into a damped box. The difference is usually bigger than the one between the motor concepts.
- **Second lever: run slowly.** Choose the slowest setting that delivers the amount in an acceptable time.

The comparison between DC gear motor and stepper motor, and the pumps that were reviewed (V24), are in the [archive](../../archive/10_aktorik_recherche.md).

## Decision: DFRobot Gravity DFR0523 (E36)

Probably a Kamoer NKP with a control board added on top. Listen: [video from approx. 8:50](https://youtu.be/UEL9NR2Z5BY?si=3E7uF7G9SHNlNVuG&t=534).

1. **Simplest drive.** The driver sits on the pump. Protocol like a servo: 50 Hz (see “Sources”), 500–1400 µs forward (500 µs = maximum), 1400–1600 µs stop, 1600–2500 µs reverse. One GPIO plus `ESP32Servo`, no driver board, no Vref, no reverse-polarity trap.
2. **Matching flow rate.** At least 45 ml/min, so approx. 4 minutes for 180 ml. Fast enough, without overshoot risk.
3. **Continuously adjustable.** The most important noise lever (running slowly) stays available, even though it is a DC motor.
4. **BPT tubing from the factory** (Bio-Pharmaceutical Tubing). Markedly more fatigue-resistant than silicone (manufacturer figures elsewhere: 1000 h instead of 200 h). At approx. 50 h running time per year, practically not a limiting factor. Also more gas-tight than silicone → less algae in the standing reservoir water.
5. **Three rollers, low pulsation:** favorable by design for quiet running (impression from the video, with reservation).
6. **Value for money:** a third of the stepper-motor variant's price, with markedly less integration effort.

**Deliberately accepted:** the flow is not countable. Dosing is time-based, the level sensors remain the authoritative reference. This makes the remaining-amount counter (see [diagnostics](../../software_design/firmware/diagnostics.md)) less accurate. Can optionally be backed up with a **load cell (HX711) under the reservoir**, which also warns of an empty canister.

## Implementation in the concept

**Electrics**
- Supply 5–6 V, at least 2 A (pump approx. 5 W). Driver: 1.8 A continuous, 2.5 A peak, < 1 mA quiescent current.
- **Its own buck converter 12 → 6 V for both pumps (Pololu D36V50F6), behind the main switch.** Each pump additionally has its own switch in the **positive line** (P-channel MOSFET SUP53P06-20-E3, E96, E112). The switch is driven by the MCP23017, the servo signal comes directly from the ESP32 (E108). So a pump runs only if both signals are right. Reasons:
  - The 5 V buck already carries the ESP32, sensors, circulation pump and matrix. 1.8 A continuous and 2.5 A peak no longer fit in there.
  - The ATO pump is a **critical load** (flooding). It must be able to become unpowered when the watchdog or the firmware demands it, instead of relying only on a stop signal (the principle “safe states in hardware”, E5).
  - **Switch the positive line, not ground:** signal and ground sit on the same plug. If the ground were disconnected, current would flow into the ESP32 via the servo line (V64).
- Electrolytic capacitor 1000 µF at the output of the pump buck against voltage dips at start-up.
- Ground of the pump and the ESP32 stays permanently connected. Connector Gravity PH2.0-3P, an adapter cable is included. Connections and values in the [connection table](../connection_table.md), group G.
- No flyback diode needed, the driver is integrated.
- **The firmware never sends pulses in the reverse range** and hard-limits the value ([FW-S51](../../software_design/requirements/firmware.md#fw-s51)). Reverse would pump tank water into the reservoir.

**Calibration**
- Start at approx. 1150–1200 µs, determine ml/min with the included measuring cylinder, choose the slowest acceptable setting.
- Factor in the tube content: 1 m with 2.5–3 mm inner diameter ≈ 5–7 ml of overrun (the DFRobot pages give 2.5 mm or 3 mm, see “Sources”: measure the tube in use).

**Control logic:** debouncing, plausibility, a timeout with an error state, the wait time and no automatic refilling during the quiet hours are in [control](../../software_design/firmware/control.md), “ATO (refilling)”. The research assumed fixed clock times for the quiet hours (22–8 via NTP), the device instead uses its quiet-hours mode with the time from the RTC (E8, offline, [operation](../../software_design/firmware/operation.md)).

**Mechanics**
- Mount the pump decoupled (foam rubber or Sorbothane), do not pull tubes and cables taut.
- **Label both pumps, their cables and hoses** “ATO” and “FERT” (E211). Same pump, same connector, same hose: swapped, a refill operation would pump fertilizer into the tank, and nobody would notice it ([failure analysis](../failure_analysis.md), FG39, FG40).
- Enclosing it is possible, since the on-time is minimal and no cooling is needed.

**Maintenance**
- Visually inspect the BPT tube in the pump head yearly. Replace on permanent flattening or declining flow. Keep a replacement in stock.
- The supplied silicone tube is meant for the inlet and outlet lines, not as a replacement for the pump head.

## Fertilizer pump: also a DFR0523 (E42)

One pump type, one spare tube, the same drive. For the small amounts (a few ml) it is calibrated at a slow speed. Both pumps hang on a shared buck, each with its own switch, so that each can become unpowered individually ([hardware_design/overview](../overview.md)). The switch is a P-channel MOSFET in the positive line (E96).

## Open

How big the reservoir may be is in [open_questions](../../project/open_questions.md) under “ATO”. The role of the level sensors is decided: target level and overfill protection as in E31 (E160), not start and stop as in the research (V88).

## Sources

DFRobot publishes no datasheet and no schematic of the DFR0523, only the wiki, the product page and the library (read on 21.12.2026, issue [#356](https://github.com/Johannes-roth/paludarium/issues/356)). The driver chip is not named either.

- [DFRobot wiki DFR0523](https://wiki.dfrobot.com/Gravity__Digital_Peristaltic_Pump_SKU__DFR0523) (no date) and its page [Reference](https://wiki.dfrobot.com/dfr0523/docs/19702) (last revision 05.01.2026): supply 5–6 V, motor 6 V and 5 W, driver 1.8 A continuous and 2.5 A peak, quiescent current under 1 mA “No PPM Signal Input”, pulse 500–2500 µs in steps of 1 µs (500–1400 µs forward, 1400–1600 µs stop, 1600–2500 µs reverse), connector Gravity PH2.0-3P (D, +, −), 0–40 °C. The wiki gives 500 Hz, 85 ml/min and a tube of 3 × 5 mm, the product page 50 Hz, at least 45 ml/min and 2.5 × 4.5 mm: the concept uses 50 Hz (standard servo; pulses up to 2500 µs do not fit into the 2 ms period of 500 Hz, so the wiki has a typo) and 45 ml/min, the tube is measured at the calibration.
- [DFRobot product page DFR0523](https://www.dfrobot.com/product-1698.html) (V1, as of 21.12.2026): the same values, plus the selection guide against the successor V2: **logic voltage of the V1 “5–6V”**, of the V2 (DFR1261) “3.3–5V (native support for Arduino & ESP32)”. So the manufacturer does not promise that the DFR0523 detects 3.3 V. The test stays ([#161](https://github.com/Johannes-roth/paludarium/issues/161)). The V2 ([product page](https://www.dfrobot.com/product-3170.html)) takes 12 V for the motor and is larger (34 × 27.5 mm), so it would not be a drop-in replacement.
- [DFRobot GravityPump library](https://github.com/DFRobot/GravityPump) (README): the same values as the product page.
- **Not stated anywhere:** the input threshold and the resistors of the signal input, what the driver does without a signal or while the ESP32 boots ([#170](https://github.com/Johannes-roth/paludarium/issues/170), the quiescent current without a signal only hints that it stands still), the inrush current ([#173](https://github.com/Johannes-roth/paludarium/issues/173)). These stay for the breadboard test.
