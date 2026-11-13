// The clock of the prototype (step 5): the time the simulated device, the
// navigation and every transition run on. It follows the clock of the
// browser, but can run slower (slow motion), stand still (pause) and move on
// by exactly one frame of the panel (single frames), so that a transition of
// 200 ms can be judged frame by frame.
//
// Everything in the prototype asks HMI.clock.now() instead of
// performance.now(). The frame loop (app.js) draws a new frame whenever the
// clock has moved on by 1/fps, so in slow motion every frame of the panel is
// held longer, and the browser still shows no frame the panel could not show.
// The time lapse of step 6 does not use it: it runs only the simulated
// device (device_sim.js), the navigation and the motion stay on this clock.
"use strict";

HMI.clock = (function () {
  const real = () => (typeof performance !== "undefined" ? performance.now() : 0);
  let base = real();   // real time of the last change of speed or pause
  let at = base;       // clock time at that moment
  let speed = 1;
  let paused = false;
  const listeners = [];

  function now() { return paused ? at : at + (real() - base) * speed; }
  function rebase() { at = now(); base = real(); }
  function emit() { for (const f of listeners) f(); }

  return {
    SPEEDS: [1, 0.5, 0.25, 0.1],
    now,
    // Frames per second of the panel, set by the emulator (app.js). Used for
    // the single frame and for “= 12 frames” next to a duration.
    fps: 60,
    setFps(f) { this.fps = f; emit(); },
    get speed() { return speed; },
    setSpeed(s) { rebase(); speed = s; emit(); },
    get paused() { return paused; },
    setPaused(p) { rebase(); paused = !!p; emit(); },
    // One frame of the panel further, only while paused.
    step() { if (!paused) return; at += 1000 / this.fps; emit(); },
    onChange: (f) => listeners.push(f),
    // How many frames of the panel a duration gets at the current frame rate.
    frames(ms) { return Math.max(0, Math.round((ms * this.fps) / 1000)); },
  };
})();
