---
type: topic
status: current
description: Power supply with the external PSU, current demand of the 12 V rail and fusing of every branch with values, form factor and interaction with the PSU.
decisions: [E48, E49, E73, E80, E81, E87, E103, E112, E231, E234, E270, E272]
---
# Power supply

## Power supply unit (PSU)

### Why external

An open industrial power supply (e.g. Meanwell LRS-200-12) would be the biggest part in the device. It has bare 230 V screw terminals and would have to be built in touch-safe, which effectively costs even more space. A closed desktop power supply (“laptop brick”) of the Meanwell GST series offers the same quality:

- no enclosure building, no exposed mains voltage in the device
- lies out of sight behind the cabinet, only a thin 12 V cable arrives at the tank
- replaceable without tools if it fails

| Model | Power | Dimensions (approx.) | When |
|---|---|---|---|
| GST160A12 | 12 V / 11.5 A | 168 × 62 × 36 mm (about half the volume of the LRS-200) | Only with load management (fogger ⟷ Peltier interlocked) |
| **GST220A12 (chosen)** | 12 V / 15 A | 200 × 98 × 39 mm | Without load management, full reserve for all cases |

**Not smaller** than 160 W (such as the very compact 100 W adapters): the Peltier alone draws 6.5 A, and a power supply that runs permanently at its load limit gets hot and ages quickly.

### Load management

Not needed: the GST220A12 carries even the worst case (see “Current demand” below). There is no fogger ⟷ Peltier interlock, not even in reserve (E198).

### Keep in mind

- **DC plug and socket (E81):** Standard variant **GST220A12-R7B**, 4-pin power DIN plug with locking, cable 4 × 16 AWG (1 m), two cores per pole: on the plug pins 1 and 4 plus, pins 2 and 3 minus `[datasheet]`. On the device the panel-mount socket **Kycon KPJX-PM-4S** (7.5 A per contact, so 15 A per pole), from there one core of 2.5 mm² per pole to the screw terminals. The lump on the cable in front of the plug is a ferrite core against radio interference and stays on.
- **Plug and socket number their pins differently** `[datasheet]`: pins 1 and 4 for plus is the numbering of Meanwell for the plug. On the Kycon socket plus is on pins 2 and 4, minus on 1 and 3. Position of the solder cups and the measurement before soldering: “X1, pins and polarity” in the [connection table](connection_table.md#a--supply-and-fusing).
- **Minus is on protective earth:** According to the datasheet, −V is connected to the protective earth (FG) of the mains plug. The ground of the whole device is thus earthed, the [connection table](connection_table.md) notes this at the net `GND`.
- **Protection against mix-ups by labeling (E80):** CO2 valve, fogger and heater all end in a DC barrel connector, Mistflow and CO2 valve verifiably in the same one. Instead of different plug shapes, cables and connectors on the device are labeled unambiguously. If they were swapped, the CO2 valve would, for example, open as soon as heating starts.
- **Keep the cable short or choose a sufficient cross-section**, so that at 10 A there is no significant voltage drop.
- **No main fuse (E49):** The input socket, the cable up to the distribution, the main switch and the traces up to the branch fuses are therefore rated for the current limiting of the power supply, i.e. for **20 A** (e.g. 2.5 mm², soldered or screw terminal, no pin header). The fuses sit as described in the section “Fusing”.
- **Overload behavior:** The GST220A12 switches into **hiccup mode** at 105–135 % load and on a short circuit: it switches off briefly and then tries again. So it delivers at most approx. 16–20 A. Consequences see “Fusing”.

### Current demand (12 V rail)

*Assumptions: fogger behind the main switch (E46), dosing pumps DFR0523 (E36, E42), matrix in the 5 V circuit.*

Maximum values per branch, measured at the 12 V input:

| Branch | Load | Current | Fuse |
|---|---|---|---|
| F1 · 5 V circuit | ESP32 (peak 0.35 A when transmitting over Wi-Fi), matrix (measured at most 0.89 A at 4 bits, 0.74 A at the 8 bits of the firmware, approx. 0.95 A at all 32 OE clocks, no current limit in the firmware, E234; 2 A as the design value for a panel that draws more, [led_matrix](display_and_controls/led_matrix.md)), circulation pump (0.6 A), rest approx. 0.25 A (sensors, level shifter, watchdog, piezo). Together at 5 V: usually approx. 0.6 A, with the measured matrix up to approx. 2.2 A, with the design value up to 3.2 A. Efficiency of the buck approx. 90 % | usually 0.3 A, with the measured matrix approx. 1 A, with the design value 1.5 A | 3 A |
| F2 · Peltier + fan | AQ-75C (75 W according to the nameplate) + Noctua | 6.5 A | 10 A |
| F3 · Heater | one Nissō Super Mini 20 W (E71, E270) | 1.7 A | 3.15 A |
| F4 · Fogger | Mistflow 24 V / 1 A via boost, with converter loss approx. 27 W | 2.2 A | 4 A |
| F5 · Pump buck | DFR0523: motor 5 W at 6 V, driver up to 1.8 A (datasheet). Per pump usually approx. 0.5 A, at most 1.0 A | one 1.0 A, both 2.0 A | 3.15 A |
| F6 · CO2 valve | estimated, measured with the checklist in [co2](actuators/co2.md) | 0.45 A | 2 A |

| Scenario | What runs at the same time | Current at the power supply | of which through the main switch |
|---|---|---|---|
| **Summer, worst case** | Peltier, fogger, CO2, both pumps, 5 V circuit without cap | **approx. 12.7 A** (84 % of 15 A) | approx. 11.2 A |
| Summer, usual | Peltier, CO2, 5 V circuit with cap, fogger at times | approx. 8.2 A, with fogger 10.4 A | approx. 7.0 / 9.2 A |
| Winter, worst case | heater, fogger, CO2, both pumps, 5 V circuit without cap | approx. 7.9 A | approx. 6.4 A |

- **Heater and Peltier never run at the same time** (interlock, [control](../software_design/firmware/control.md)). Peltier heating (stage 4) draws as much as cooling.
- **The power supply is enough without load management:** Even the worst case stays below the rated current of 15 A (approx. 2.3 A reserve) and all the more below the overload limit of 105 % (15.75 A). It is also unlikely, because both dosing pumps rarely run at the same time as a fog session.
- **Main switch (SUP53P06-20-E3, E112):** Up to Prio 4 at most approx. 5 A flow, that is approx. 0.7 W, without a heat sink approx. 40 K above the enclosure air. At 11.2 A (from Prio 6, warm part approx. 30 mΩ) it would be approx. 3.7 W, which only works with a heat sink. Decide again before Prio 6 ([open_questions](../project/open_questions.md), [watchdog_main_switch](watchdog_main_switch.md)).
- **Cooling comes only later, but is planned in from the start:** power supply, input socket, fuses (10 A slot) and wiring are rated for the full build-out.
- **Confirmed by the nameplates** ([fogger](actuators/fogger.md), [circulation_pump](actuators/circulation_pump.md), [cooling](actuators/cooling.md)): Mistflow 24 V / at most 1 A, circulation pump 5 V / at most 3 W, AQ-75C 75 W. The Mistflow does not need to be measured (E73).
- **Measurements follow the checklists of the parts:** current of the matrix in [led_matrix](display_and_controls/led_matrix.md#checklist-on-the-module), coil current of the CO2 valve in [co2](actuators/co2.md#checks-on-the-set), current of the Peltier in [cooling](actuators/cooling.md#plan).

## Fusing

### What for

The main purpose is **fire protection:** on a short circuit so much current flows that a cable gets hot and the insulation melts. The fuse disconnects before that. It protects the wiring **behind** it, which is why it is normal for all fuses to sit in one place.

That the rest keeps running is a side effect. It helps with faults that are limited to one branch: a defective part (MOSFET, Peltier, blocked pump motor) or a wet or pinched cable **outside** the enclosure (CO2 valve, pumps, heater). This also applies to the 5 V outputs (E103): circulation pump and matrix have their own fuses (F7, F8), the sensors 47 Ω each in the supply. So a wet cable there does not take ESP32, watchdog and alarm down with it. If water runs into the enclosure itself, everything is affected anyway.

### Order

```
Input socket (wiring up to here and up to the branch fuses for 20 A)
   ├─ F1  3 A ──► 5 V buck (always on: ESP32, watchdog, sensors)
   │               ├─ F7 1 A F ──► U14 → D4184 (pull-up = default state on, E58) ► circulation pump
   │               └─ F8 2.5 A F ► matrix
   └─ Main switch SUP53P06-20-E3
         ├─ F2 10 A ──► D4184 (stage 3), BTS7960 (from stage 4) → Peltier + fan
         ├─ F3  3 A ──► D4184 → heater
         ├─ F4  4 A ──► U13 → D4184 → boost 24 V → fogger
         ├─ F5  3 A ──► pump buck → ATO / fertilizer
         └─ F6  2 A ──► D4184 → CO2 valve
```

The branch fuses must sit **behind** the main switch. A single switch cannot switch several separately fused branches without them running together again afterwards. The 5 V circuit always stays on and therefore gets its fuse in front of the main switch. There are two groups: F1 in front of the main switch, F2–F6 with a common feed behind it. U13 and U14 are the current sensors (E109), they sit behind their fuse.

**No main fuse (E49):** A main fuse (e.g. 15 A) at the input socket would practically never blow before the power supply cuts out and would only help against a failure of its protection circuit. 5 × 20 mm fuses only exist up to about 10 A, and introducing a second system for a single fuse is not worth it. Instead, everything in front of the branch fuses is rated for 20 A. **Consequence:** If a stronger power supply is connected later, a main fuse must be retrofitted.

### Values

| Fuse | Branch | Load | Value | Utilization |
|---|---|---|---|---|
| F1 | 5 V buck | usually approx. 0.3 A, with the measured matrix up to approx. 1 A, with the design value up to 1.5 A | 3 A (or 3.15 A) | up to 50 % |
| F2 | Peltier + fan | 6.5 A | 10 A | 65 % |
| F3 | Heater | 1.7 A | 3.15 A (E270) | 54 % |
| F4 | Fogger | approx. 2.2 A | 4 A | 55 % |
| F5 | Pump buck | one pump up to 1.0 A, both up to 2.0 A | 3 A (or 3.15 A) | up to 67 % |
| F6 | CO2 valve | approx. 0.45 A | 2 A (after measurement possibly 1 A) | |
| F7 | Circulation pump (5 V side) | up to 0.6 A | 1 A fast-acting | 60 % |
| F8 | Matrix (5 V side) | measured at most 0.89 A (4 bits), design value 2 A | 2.5 A fast-acting | 36 % measured, 80 % design value |

- **F1 has 3 A:** The buck is rated for 5.5 A, with a full matrix plus the rest 2 A would be too tight.
- **3 A or 3.15 A:** 5 × 20 mm fuses exist in both values, assortments mostly have 3.15 A. Both fit for F1 and F5.
- **F4 has 4 A instead of 3 A** because of the inrush current of the boost and the warm enclosure. Calculated with the full 1 A of the Mistflow, a measurement is not needed (E73).
- **Wiring to match the fuse in front of it:** 10 A with 1.5 mm², 2–5 A with 0.5–0.75 mm². Everything in front of the branch fuses for 20 A (see above).

### Form factor (E49)

- **5 × 20 mm fuses**, the small glass tubes, for all eight fuses. One single system, available everywhere (Reichelt, Conrad, Amazon, hardware store), spares as an assortment box. Deliberately no automotive blade fuse system.
- **Time-delay** variants (marking “T”), because converters, boost and motors briefly draw more current when switching on. A fast-acting fuse would blow for no reason.
- **PCB holders for soldering in, with a protective cap**, so that nothing is exposed. The fuse itself can be replaced without tools.
- **Pitch:** No 5 × 20 PCB holder sits exactly on the 2.54 mm pitch. They fit anyway, because the holes have some play. Photos of BLX-A holders on perfboard ([BC Robotics](https://bc-robotics.com/shop/5mm-x-20mm-breadboard-fuse-holder/)) confirm this. The smaller the deviation, the easier the holder fits.
- **Holder (E49): one type for all eight slots, 5 × 20 PCB mount, pitch 15 mm, 10 A, with cover.** Ordered is the **Würth WR-FSH 696106003002** with cover 696122003001 (according to Würth 20 A to UL, 6.3 A to VDE, [order list](procurement/order_list.md)). Substitute: [Wittko](https://wittko.eu/product-10-stueck-sicherungshalter-5x20mm-fuer-printmontage-rm-15-mm-10-a-250-v) (10 pieces for a few euros). 15 mm is only approx. 0.24 mm off 6 holes (15.24 mm), the smallest deviation of all holders found.
  - **Alternative:** **BLX-A** (pitch 22.3 mm, approx. 0.56 mm off 9 holes), with a snap-in cap, tried out on perfboard. Ratings contradict each other: manufacturer XFCN (via LCSC) 10 A, BC Robotics 6 A.
  - **About 10 A:** Under the European standard, 5 × 20 fuses only go up to 6.3 A, which is why holders often state “10 A, VDE 6.3 A”. The 10 A apply to UL. For F2 (Peltier, approx. 6.5 A continuous current) take a **10 A time-delay fuse to UL** (mostly ceramic). Whether the holder stays cool with it is checked in operation (issue [#202](https://github.com/Johannes-roth/paludarium/issues/202)).
  - F2 is only needed when the Peltier comes (before summer).
- A set of spare fuses in all values is kept in or on the device.

### Interaction with the power supply (hiccup mode)

The GST220A12 delivers at most approx. 16–20 A and then switches off briefly (see “Power supply unit (PSU)”). It follows:

- **Small branches (F3–F6, F1):** On a short circuit, 3 to 10 times the rated value flows. The time-delay fuses (ordered: Littelfuse 213) then need 0.15–3 s at 4 times the rated current and 0.02–0.3 s at 10 times. Measured on 14.12.2026 with the power supply alone (AA-01, issue [#190](https://github.com/Johannes-roth/paludarium/issues/190)): 2 A T and 3.15 A T blow only after the power supply has gone into hiccup mode, 2 A after approx. 1 s, 3.15 A after a few seconds, and the power supply recovers by itself. Expected from this in the device, for F3–F6: the ESP32 restarts in the first hiccup and the main switch opens before the fuse blows, so the short circuit is stopped by the lockout after failed starts (E141), the fuse stays the fire protection for an overload below the hiccup. A real short circuit behind the main switch is tested in issue [#193](https://github.com/Johannes-roth/paludarium/issues/193). F1 sits in front of the main switch: there the fuse itself ends the short circuit, after a few seconds of hiccup, the device is then off. Accepted, F5/F6 stay time-delay (E272).
- **Peltier branch (F2, 10 A):** Here only 1.5 to 2 times flows. The power supply probably goes into hiccup mode before the fuse blows. Then **the whole device** briefly restarts, including the 5 V circuit. That is harmless, because the main switch is off at the restart and the power supply recovers. Another power supply would hardly change this.
- **Firmware:** If the ESP32 enables again after the restart, a permanent short circuit comes back, and a loop arises that the watchdog does not count. The ESP32 has to detect it itself and lock out after a few attempts (E48, procedure in [watchdog_main_switch](watchdog_main_switch.md#special-case-restart-caused-by-a-short-circuit), test in the criterion of [FW-S19](../software_design/requirements/firmware.md#fw-s19)).

### Soft start of the main switch

Behind the main switch hang the input capacitors of the H-bridge, pump buck and boost. If the main switch turns on abruptly, they charge with a strong current surge that the power supply could take for a short circuit. That is why the main switch turns on **slowly** (capacitors at the gate, rise approx. 16 V per ms, E87). A bulk capacitor (1000 µF) on the 12 V rail sits **in front of** the main switch. Explanation in [watchdog_main_switch](watchdog_main_switch.md), values in the [connection table](connection_table.md).

## Sources

Read on 11.12.2026 (issue [#231](https://github.com/Johannes-roth/paludarium/issues/231)), except Littelfuse:

- Kycon KPJX-PM-4S (X1), drawing with data, rev. C2 of 08.01.2026: at most 7.5 A per pin at 48 V DC, contact resistance at most 30 mΩ, −40 to 75 °C, for the Kycon plug KPPX. Solder cups as half shells, 2.0 mm wide and 1.0 mm deep: a 2.5 mm² strand (approx. 2 mm thick) hardly fits into one (issue [#327](https://github.com/Johannes-roth/paludarium/issues/327)). Pin numbers seen from the front, keying notch on the left: 2 and 4 at the top, 1 and 3 at the bottom. Recommended PCB layout: the cups in two columns, 3.7 mm and 4.4 mm centre to centre (pins 2 and 1 in the wider one), two ground tabs 11.1 mm apart on the line of the mounting holes. [kycon.com](https://www.kycon.com/Pub_Eng_Draw/KPJX-PM-4S.pdf)
- Kycon KPPX-4P (plug for it), rev. A17: also 7.5 A per pin, numbers mirrored to the socket. [kycon.com](https://www.kycon.com/Pub_Eng_Draw/KPPX-4P.pdf)
- Meanwell GST220A, version of 03.04.2026, page 3: plug R7B “KYCON KPPX-4P equivalent”, pins 1 and 4 plus, 2 and 3 minus, −V at the protective earth. Numbers seen with the keying notch on the left: 2 and 3 at the top, 1 and 4 at the bottom. [meanwell.com](https://www.meanwell.com/Upload/PDF/GST220A/GST220A-SPEC.PDF)
- Phoenix Contact MKDS 3/2-5,08, order number 1711725 (X2), data sheet of 09.03.2016 from a retailer, the page of the manufacturer refuses automatic access: 24 A at 2.5 mm² according to IEC (UL 15 A), stranded wire 0.2–2.5 mm², also with a ferrule, strip 8 mm, **tighten with 0.5–0.6 Nm**, hole 1.3 mm. [farnell.com](https://www.farnell.com/datasheets/2138223.pdf). The derating curve is in the sheet of the 3-pin version (1711738, 27.10.2025) and applies to the whole series MKDS 3/…-5,08: the 24 A hold up to approx. 70 °C around the terminal. It also says to support the terminal while tightening, because the solder pins do not take the torque. [rs-online.com](https://docs.rs-online.com/e222/A700000014775895.pdf)
- Würth WR-FSH 696106003002 (fuse holder), data sheet rev. D: 20 A to UL, 6.3 A to VDE, to VDE at most 1.6 W of heat from the fuse (none stated to UL), contact resistance at most 10 mΩ, −30 to 120 °C, pitch 15 mm, hole 1.5 mm. [we-online.com](https://www.we-online.com/components/products/datasheet/696106003002.pdf)
- Würth 696122003001 (cover for it): for 5 × 20 mm, 24.4 × 9.4 mm like the holder, no electrical values. [we-online.com](https://www.we-online.com/components/products/datasheet/696122003001.pdf)
- Littelfuse 213 series, 5 × 20 mm time-delay (opening times at 150, 210, 275, 400 and 1000 % of the rated current, ordered for F1, F4, F5, F6): [littelfuse.com](https://www.littelfuse.com/products/fuses/cartridge-fuses/5x20mm-fuses/213.aspx)
