// The encoder in the browser. Main way: the keyboard (user, 12.11.2026).
//   Arrow left/right = one detent, Enter or Space = press.
//   Click on the matrix = press.
//   Mouse wheel as an extra, in one of two modes:
//     "mouse"    every wheel event is exactly one detent. A mouse with notches
//                sends one event per notch in Chrome, but its size depends on
//                the system and on acceleration, so the size is ignored.
//     "trackpad" a trackpad sends a stream of small events, they are summed
//                up and every 100 pixels of scrolling are one detent.
// Keys work wherever the focus is, except in a slider being dragged; every
// control gives the focus back after a change (ui.js, app.js).
"use strict";

HMI.Input = class {
  constructor(target) {
    this.onTurn = () => {};   // called with +1 (right, clockwise) or -1 (left)
    this.onPress = () => {};
    this.wheelMode = "mouse";
    this.acc = 0;
    this.lastWheel = { deltaY: 0, deltaMode: 0 }; // shown in the status line

    target.addEventListener("wheel", (e) => {
      e.preventDefault();
      this.lastWheel = { deltaY: e.deltaY, deltaMode: e.deltaMode };
      if (e.deltaY === 0) return;
      const dir = e.deltaY > 0 ? 1 : -1;
      if (this.wheelMode === "mouse") { this.onTurn(dir); return; }
      if (Math.sign(this.acc) !== dir) this.acc = 0; // change of direction starts afresh
      this.acc += e.deltaMode === 0 ? e.deltaY : e.deltaY * 40;
      while (Math.abs(this.acc) >= 100) {
        this.acc -= dir * 100;
        this.onTurn(dir);
      }
    }, { passive: false });

    target.addEventListener("mousedown", (e) => {
      if (e.button === 0) { e.preventDefault(); this.onPress(); }
    });

    window.addEventListener("keydown", (e) => {
      const t = e.target;
      // Sliders and fields to type in need the arrow keys, Enter and Space
      // themselves (the own texts of the type tester). Everything else hands
      // them on.
      if (t && t.tagName === "INPUT" && ["range", "text", "number", "search"].includes(t.type)) return;
      if (t && t.tagName === "TEXTAREA") return;
      if (e.key === "ArrowRight") { e.preventDefault(); this.onTurn(1); }
      else if (e.key === "ArrowLeft") { e.preventDefault(); this.onTurn(-1); }
      else if (e.key === "Enter" || e.key === " ") {
        if (e.repeat) { e.preventDefault(); return; } // holding the key is one press
        e.preventDefault();
        this.onPress();
      }
    });
  }
};
