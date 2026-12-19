---
type: topic
status: current
description: Sounder, piezo PUI Audio AT-2440-TWT-R, with the comparison to a loudspeaker, the volume, the decision for 5 V only (E276) and the result of the listening test.
decisions: [E12, E85, E121, E229, E276]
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
| **Drive voltage** (hardware) | Quieter with the same sound. Not used: a second voltage stage (12 V for alarms) was prepared and dropped again (E276) |

**Decision (E276): the piezo runs on 5 V only.** The alarm runs at full volume, which is 50 % duty cycle (cleanest sound), interaction sounds get quieter via the duty cycle. There is no 12 V stage and no pin reserved for it (GPA7 of the MCP23017 is a spare output).

**Listening test on the breadboard (19.12.2026, [#457](https://github.com/Johannes-roth/paludarium/issues/457), result in [#211](https://github.com/Johannes-roth/paludarium/issues/211)):**

- **Loudest at approx. 3000 Hz** (2800–3200 Hz about equally loud, 3400 Hz already quieter), not at 4000 Hz as in the datasheet. Measured free on the breadboard, without the enclosure. The sound design should use this range for the alarm.
- **5 V is loud enough for the alarm** (sets A and B at full volume, i.e. 50 % duty cycle): loud enough to wake the user, by the user's estimate (tested without the enclosure, the test in the enclosure is open, #211). 12 V was clearly louder (approx. +7 dB by calculation), but not needed.
- **The interaction sounds** (detent, end stop, click, confirm) sound fine at 5 V, loud and quiet (volume factor 15–100 %, where 100 % is the full 50 % duty cycle).
- **The masking label “Remove after washing” must come off:** it covers the sound hole, with it the piezo was clearly quieter.
- **Still open** ([#211](https://github.com/Johannes-roth/paludarium/issues/211)): the test in the real enclosure. It lets sound through anyway because of the ventilation slots for the Peltier.
