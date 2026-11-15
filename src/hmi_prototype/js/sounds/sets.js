// The sound sets of the piezo (README, “Sound”), changed in the sound editor of
// the HMI prototype. Format: js/sounds.js. One tone per line: pitch in Hz
// (0 = pause), duration in ms, volume in %, 1 = glides to the next tone.
"use strict";

HMI.sounds.addSet({
  id: "a",
  label: "A · short ticks",
  note: "First draft by Claude: one short tick per detent, a lower tick at the end stop, a rising two-tone as confirmation, a siren-like glide as the alarm.",
  sounds: {
    detent: [
      [4000, 4, 50, 0],
    ],
    detent_back: [],
    end_stop: [
      [2000, 14, 60, 0],
    ],
    click: [
      [4200, 10, 70, 0],
    ],
    confirm: [
      [0, 30, 0, 0],
      [3000, 60, 60, 0],
      [0, 20, 0, 0],
      [4000, 90, 60, 0],
    ],
    start: [
      [2500, 80, 60, 0],
      [3000, 80, 60, 0],
      [3500, 80, 60, 0],
      [0, 40, 0, 0],
      [4500, 160, 60, 0],
    ],
    advance_warning: [
      [3000, 120, 40, 0],
      [0, 100, 0, 0],
      [3000, 120, 40, 0],
    ],
    warning: [
      [3500, 200, 60, 0],
      [0, 300, 0, 0],
      [3500, 200, 60, 0],
    ],
    alarm: [
      [2500, 250, 100, 1],
      [4500, 250, 100, 1],
      [2500, 250, 100, 1],
      [4500, 250, 100, 0],
      [0, 250, 0, 0],
    ],
  },
});

HMI.sounds.addSet({
  id: "b",
  label: "B · forward rises, back falls",
  note: "First draft by Claude after the idea of open_questions, “Sound design”: a detent forward rises, back falls; the alarm a fast pulsing tone instead of a glide.",
  sounds: {
    detent: [
      [3000, 4, 50, 1],
      [4500, 4, 50, 0],
    ],
    detent_back: [
      [4500, 4, 50, 1],
      [3000, 4, 50, 0],
    ],
    end_stop: [
      [2500, 8, 60, 0],
      [0, 15, 0, 0],
      [2500, 8, 60, 0],
    ],
    click: [
      [3500, 6, 70, 1],
      [5000, 8, 70, 0],
    ],
    confirm: [
      [0, 30, 0, 0],
      [3500, 70, 60, 1],
      [4500, 110, 60, 0],
    ],
    start: [
      [3000, 100, 60, 1],
      [4500, 200, 60, 0],
    ],
    advance_warning: [
      [4000, 80, 40, 1],
      [3000, 160, 40, 0],
    ],
    warning: [
      [3000, 150, 60, 0],
      [0, 150, 0, 0],
      [3000, 150, 60, 0],
      [0, 150, 0, 0],
      [3000, 150, 60, 0],
    ],
    alarm: [
      [4000, 100, 100, 0],
      [0, 60, 0, 0],
      [4000, 100, 100, 0],
      [0, 60, 0, 0],
      [4000, 100, 100, 0],
      [0, 400, 0, 0],
    ],
  },
});
