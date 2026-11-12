---
type: topic
status: current
description: "What the piezo can do for sound design and which sound comes when: interaction sounds, advance-warning tone of the maintenance and alarm tone."
decisions: [E12, E56, E66]
---
# Sounder and sound design

A sounder for emergencies and as a sound design task (navigation sounds, confirmation sounds, advance warning, alarm). It is a passive **piezo**: a small plate that vibrates under alternating voltage and thus produces sounds (hardware in [buzzer](../hardware_design/display_and_controls/buzzer.md)). In the operation files it is simply called “piezo”.

**What the piezo can do for sound design:** Tones of any pitch, melodies, glissandi (sliding pitch), rhythms, trills, pauses. Volume via the duty cycle. Tones between approx. 2 and 5 kHz sound best, below that it gets quieter. Fading in and out works only roughly. Sound design therefore lives more on tone sequences and rhythm than on timbre.

- **Interaction sounds** (navigation sounds according to E66, confirmations) come also in the quiet hours and can be switched off (E218).
- **Exception: the advance-warning tone before the end of maintenance** (E56). It is soft like an interaction sound, but always comes.
- **The alarm tone** follows neither the quiet hours nor the switch-off.
- The alarm tone is clearly different from all other sounds, so that even when half asleep it is never mistaken for a confirmation sound.

How the individual sounds sound is designed in the HMI work package ([project_plan](../project/project_plan.md#hmi-work-package)), whether the alarm on 5 V is loud enough is a test in the enclosure (both in [open_questions](../project/open_questions.md): “Sound design” under “Operation on the device” and “Piezo driver”).
