---
type: topic
status: current
description: "What the piezo can do for sound design and which sound comes when: interaction sounds, advance-warning tone of the maintenance and alarm tone."
decisions: [E12, E56, E66, E218]
---
# Sounder and sound design

A sounder for emergencies and as a sound design task (navigation sounds, confirmation sounds, advance warning, alarm). It is a passive **piezo**: a small plate that vibrates under alternating voltage and thus produces sounds (hardware in [buzzer](../hardware_design/display_and_controls/buzzer.md)). In the operation files it is simply called “piezo”.

**What the piezo can do for sound design:** Tones of any pitch, melodies, glissandi (sliding pitch), rhythms, trills, pauses. Volume via the duty cycle. Tones between approx. 2 and 5 kHz sound best, below that it gets quieter (measured on the piezo of the project: loudest at 2800–3200 Hz, see [buzzer](../hardware_design/display_and_controls/buzzer.md)). Fading in and out works only roughly. Sound design therefore lives more on tone sequences and rhythm than on timbre.

- **Interaction sounds** (navigation sounds according to E66, confirmations) always come, also in the quiet hours, and cannot be switched off (E218).
- **The advance-warning tone before the end of maintenance** (E56) is soft like an interaction sound and always comes too.
- **The alarm tone** does not follow the quiet hours.
- The alarm tone is clearly different from all other sounds, so that even when half asleep it is never mistaken for a confirmation sound.

How the individual sounds sound is designed in the HMI work package ([project_plan](../project/project_plan.md#hmi-work-package)), whether the alarm on 5 V is loud enough is a test in the enclosure (“Sound design” in [open_questions](../project/open_questions.md) under “Operation on the device”, the test in issue [#211](https://github.com/Johannes-roth/paludarium/issues/211)).
