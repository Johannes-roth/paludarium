---
type: topic
status: current
description: Encoder Elma E33-VT6C2-M45T with datasheet values, installation in the enclosure and connection.
decisions: [E59, E67, E68, E91, E117, E120, E248]
---
# Encoder

*All values from the Elma E33 datasheet, edition 05|21, unless marked otherwise.*

The encoder (rotary encoder) is the only control on the device: turn with detents, press as a push button. How it is operated is in [interaction_concept](../../ux_design/interaction_concept.md) (E59–E66). It sits on the top of the enclosure (E67), for examples see [16](../../archive/16_vorbilder_drehbedienung.md) in the archive, the test of the direction of rotation is issue [#151](https://github.com/Johannes-roth/paludarium/issues/151). Here is which part it is and how it is installed and connected.

## Chosen: Elma E33-VT6C2-M45T (E120)

Ordered is the VT6C2 with 32 detents (E68, E120).

| Order code | Meaning |
|---|---|
| E33 | Series E33, mechanical encoder |
| V | THT vertical (through-hole, shaft perpendicular to the board) |
| T | Central mounting with M7 × 0.75 × 6 mm thread, nut included |
| 6 | Push button with 6 N actuation force |
| C | 32 detents, 16 PPR, detent torque 1.5 Ncm (E120) |
| 2 | Shaft and front-panel seal to IP68 (O-ring is fitted) |
| M | Shaft fitted |
| 45 | Shaft type 45: stainless steel, short, with M2 internal thread |
| T | Blister packaging |

**Source:** ordered at RS, order number 241-2358 (30.10.2026, E120). Other shafts of the series with their availability are in the [archive](../../archive/17_encoder_achsen.md), but they apply to the VT652 with 16 detents.

**For the breadboard build**, the E33 is used right away, it is ordered with the first order (E117). For that it goes directly onto its breakout board (see below), because jumper wires do not fit reliably onto the flat pins. A KY-040 (EC11 encoder) remains a fallback if the E33 is not available. The firmware is practically the same. Differences: usually 20 detents, pull-ups often already on the module, no sealing. Labeling there: CLK = A, DT = B, SW = push button.

## Why this model

What we looked for was an encoder with detents (one detent = one step, E60), a push button that switches cleanly already on pressing down (E59), a protection class against the Mistflow's fog and against dripping water from above (location on the top, E67), simple installation and a small form factor.

- **Mechanical instead of optical:** passive, no supply, directly at 3.3 V. The advantage of optical encoders (no contact wear) does not count here: at a few dozen detents a day the lifetime lasts for decades (V47).
- **32 detents at 16 PPR (E120):** half a signal cycle per detent, 11.25° per detent. “Hard left” (E60) therefore needs a whole revolution, or the firmware converts it. Whether 32 detents under the small knob can be counted well blind is shown by the prototype (issue [#208](https://github.com/Johannes-roth/paludarium/issues/208)). Why it is 32 detents is in E120.
- **1.5 Ncm detent torque:** the knob will be small (1–2 cm diameter). The force at the edge is the detent torque divided by the radius: approx. 1.5 N for a 2 cm knob, approx. 3 N for 1 cm. At 2.5 Ncm it would be 2.5 and 5 N respectively, which feels stiff and coarse with a small knob. The O-ring of the seal increases the torque slightly further according to the datasheet. Side effect: at 1.5 Ncm it lasts over 1 million revolutions instead of 300,000.
- **IP68 at the shaft and front panel**, gold-plated contacts. The front-panel seal is exactly what the cutout on the top needs against dripping water. Cheap encoders (€2–3) usually only have IP40 and oxidize in humid air (V48).
- **Shaft type 45:** only 5 mm long, fits under a knob of at most 10 mm height without shortening.

## Technical data

### Mechanics

| | |
|---|---|
| Housing | 11.5 × 12.3 × 4.9 mm, metal (nickel-plated zinc die-cast, glass-fiber-reinforced polyamide) |
| Detents | 32 per revolution (11.25°), E120 |
| Detent torque | 1.5 Ncm ± 30% when new, O-ring increases it slightly |
| Rotational lifetime | > 1,000,000 revolutions (at 1.5 Ncm, room temperature) |
| Speed | < 60 rpm per the datasheet (see issue [#208](https://github.com/Johannes-roth/paludarium/issues/208)) |
| Permissible shaft load | 50 N push, 50 N pull, 50 N lateral (static, 20 mm above the mounting surface) |
| Nut tightening torque | < 100 Ncm |
| Shaft electrically isolated | > 500 V DC to the contact system |

### Shaft type 45

Stainless steel 1.4305. Length 5 mm from the top edge of the thread. At the end a driver: a square of 4.5 × 4.5 mm, 4.5 mm high, with chamfered (beveled) corners (checked on the part by the user, 11.12.2026), with **M2 internal thread, at least 4 mm deep**. The knob is pushed on and can be secured from above with an M2 screw.

### Push button

| | |
|---|---|
| Actuation force | 6 N ± 30% (new condition) |
| Travel | 0.5 ± 0.2 mm, snap disc made of stainless steel, gold-plated |
| Lifetime | > 200,000 actuations |
| Bounce | < 2 ms (at 2 Hz) |

### Electrics (rotation and push button the same)

| | |
|---|---|
| Switching voltage | < 15 V DC (resistive load) |
| Switching current | < 10 mA (resistive load). With a 10 kΩ pull-up at 3.3 V, 0.33 mA flows |
| Contact resistance | < 10 Ω over the entire lifetime |
| Signal | 2-bit quadrature, 16 PPR per channel, **A before B clockwise** (viewed from above onto the shaft) |
| Phase shift | 90° ± 70° |
| Rotational bounce | < 2 ms (at 60 rpm) |
| Dielectric strength | 500 V DC for 60 s |

*Quadrature:* two contacts A and B switch offset from each other. The firmware detects the direction of rotation from the order. *PPR:* pulses per revolution and channel.

### Environment

| | |
|---|---|
| Operating temperature | −40 to +85 °C |
| Humidity | < 93% relative humidity (MIL-STD-202G, method 103B) |
| Protection rating against the front panel | **IP68** with central mounting, shaft and front-panel seal (tested at 2 bar, 1 h). Without the seal only IP60 |
| Seal | O-ring made of NBR (nitrile rubber), 70 Shore A, sits at the bottom of the thread |

Important: the front seal only works if the O-ring is squeezed between the encoder housing and the enclosure lid. **No washers between the encoder and the wall**, otherwise the front seal is ineffective.

## Installation in the enclosure

**Cutout in the top of the enclosure (E67):** Ø 7 mm (+0.04 / +0.13 mm) with a **flat that reduces it to 6.2 mm** (+0.04 / +0.13 mm). The flat prevents the encoder from turning along. For 3D printing, add some clearance depending on the printer.

**Nut:** M7 × 0.75, nickel-plated brass, 10 mm across flats, 2 mm thick. Replacement: Elma 4516-40.

**Wall thickness:** the thread is 6 mm long, the nut needs 2 mm of that. So the top must be at most about 4 mm thick at this spot. 3–4 mm is ideal: then only the nut sticks out. If the wall is thinner, print a reinforcement on the inside at this spot, **do not** compensate with washers (seal, see above).

**Height above the top:** with a 4 mm wall, approx. 2 mm of thread (= nut) plus 5 mm of shaft stick out, together approx. 7 mm. That fits under a knob of at most 10 mm height.

**Knob:** diameter 1.5–2 cm recommended (at 1 cm, gripping becomes fiddly and the detent force at the edge doubles). Printed ourselves: driver hole matching the shaft (4.5 mm, with clearance), room for the nut on the inside, secured with an M2 screw or a tight fit.

## Connection

### Pinout

Five pins in a row, pitch 2.54 mm, order **B · S · S · C · A**. Pins flat, 0.23 × 0.8 mm.

| Pin | Function |
|---|---|
| A | Contact A of the rotation |
| B | Contact B of the rotation |
| C | common contact of the rotation |
| S, S | the two contacts of the push button |

**Female jumper wires do not fit reliably** on the flat pins (jumper sockets are built for 0.64 mm square pins), breadboards fit just as poorly.

### Breakout board

The encoder is soldered onto a small piece of perfboard (approx. 2 × 2 cm), as with ready-made encoder modules, on the breadboard and in the device (E117, E248). Underneath it a straight **5-pin header** (2.54 mm) passes the five encoder pins through one to one, in their order B · S · S · C · A (built by the user, 11.12.2026). **On the breadboard** the board plugs directly into the breadboard, C and one S go to GND there, jumper wires run from A, B and the other S to the ESP32. **In the device** it plugs into a 5-pin socket header (female, 2.54 mm) on the HMI board E in the bridge, so that it can be swapped without soldering. Board E connects C and the S next to B (pins 4 and 2 of the header) to GND, and A, B and the other S run over the board connector X6 to the controller board (E229, pins in the [connection table](../connection_table.md#boards-and-board-connectors-e229)). A pulled plug reads “not operated”, pulling or plugging it can give phantom steps, never a press.

- Board thickness per the datasheet 1 to 1.5 mm.
- The five pins fit into the grid of the perfboard, the two retaining clips of the housing are too wide for its holes (checked on the part by the user, 11.12.2026): drill out the holes for the clips (drilling plan on page 3 of the datasheet). Solder the clips in too, they hold the encoder mechanically.
- Hand soldering: at most 300 °C for 3 s per pin.
- **C and one of the two S pins go to GND,** not on the breakout board but where it is plugged in (breadboard or board E).

In the enclosure, the encoder sits with the nut in the top, its breakout board underneath it on the inside.

### Circuit on the controller board

| Connection | Encoder pin | to | Circuit |
|---|---|---|---|
| GND | C + one S | GND | |
| A | A | ESP32 GPIO10 ([connection table](../connection_table.md), E02) | 10 kΩ pull-up to 3.3 V, RC filter 10 kΩ / 10 nF |
| B | B | ESP32 GPIO11 | 10 kΩ pull-up to 3.3 V, RC filter 10 kΩ / 10 nF |
| SW | other S | ESP32 GPIO12 | 10 kΩ pull-up to 3.3 V, RC filter 10 kΩ / 10 nF |

This matches the interface recommended by Elma, without the Schmitt trigger (74HC14) it specifies: the inputs of the ESP32-S3 have their own hysteresis. The RC element (time constant 0.1 ms) smooths bounce without noticeably delaying the push button. Pull-ups and filter sit on the controller board close to the ESP32, so the encoder needs no 3.3 V line, and a pulled X6 reads “not operated”.

Signals are **active low**: closed contact = 0 V.

### Notes for the firmware

- Evaluate the rotation via the **PCNT** hardware counter of the ESP32-S3, with its glitch filter against bounce.
- 16 PPR at 32 detents: **one detent = half a quadrature cycle = 2 edges** (E120). One step of operation is therefore 2 counted edges (with four-fold decoding). In the rest positions, A and B are alternately both open or both closed (not measured on the part, the count and the rest position are checked by the breadboard test of [FW-H04](../../software_design/requirements/firmware.md#fw-h04), issue [#341](https://github.com/Johannes-roth/paludarium/issues/341)). The [connection table](../connection_table.md), “Firmware implications”, is authoritative.
- A before B = clockwise (viewed from above). Which direction of rotation means “forward” is still open (issue [#151](https://github.com/Johannes-roth/paludarium/issues/151), E67), so keep it switchable in the firmware.
- Push button: trigger on the falling edge (pressing down), not on release (E59), one event per press ([FW-H06](../../software_design/requirements/firmware.md#fw-h06)).
