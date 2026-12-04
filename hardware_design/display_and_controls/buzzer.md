---
type: topic
status: current
description: Sounder, piezo PUI Audio AT-2440-TWT-R, with the comparison to a loudspeaker, the volume and the plan with 5 V and an optional 12 V stage.
decisions: [E12, E85, E121, E229]
---
# Sounder

**Piezo, not a loudspeaker** (E12): ordered is the PUI Audio AT-2440-TWT-R (E121, [hardware_design/overview](../overview.md)). For context, the comparison:

| | Passive piezo + transistor | Small loudspeaker + I²S amplifier (e.g. MAX98357A) |
|---|---|---|
| Sound | Only tones, bright and somewhat shrill. Loudest near its resonant frequency (usually 2–4 kHz), low tones barely audible | Real sounds: soft tones with fade-in and fade-out, chords, short samples, synthesis in the firmware |
| Volume | Very loud at low current, good for alarms | Loud enough (up to approx. 3 W), adjustable in steps |
| Robustness | Indestructible, insensitive to moisture | Diaphragm needs protection from moisture and a small resonance chamber in the enclosure |
| Pins | 1 (PWM) | 3 (I²S), plus a cut-off for the amplifier so that it does not hiss at night |
| Space | Disc approx. 24 mm (PUI) | Loudspeaker approx. 20–30 mm plus amplifier board (approx. 18 × 18 mm) |

**Volume:** The datasheet figure (at least 80 dBA at 3 Vp-p, E121) applies at a distance of 10 cm. At 1 m distance it is already around 20 dB less, through the enclosure wall a bit less still. It can be made quieter in two ways:

| Way | Effect on the sound |
|---|---|
| **Duty cycle** (software) | Quieter, but the tone becomes thinner and more rasping, because the overtones become relatively stronger. Coarsely stepped, at very small values it tends to click instead |
| **Drive voltage** (hardware) | Quieter with **the same sound**. Hence two voltage stages: low for interaction sounds on the device, 12 V for alarms |

Plan (E85): **at first only 5 V.** The alarm runs at full duty cycle (cleanest sound), interaction sounds get quieter via the duty cycle. Test in the enclosure first: if the alarm is too quiet or sounds bad, the **12 V stage** is added (interaction sounds at 5 V, alarms at 12 V, switched via a pin reserved at the MCP23017, [hardware_design/overview](../overview.md)). The parts for it are ordered as well ([order list](../procurement/order_list.md)). The build and the wiring between the boards are planned for 5 V: with the 12 V stage, 12 V would run over the board connector X6, so the wiring is adapted when it is fitted (E229 (6)).
