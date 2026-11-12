// The encoder in the browser (user, 12.11.2026):
//   left mouse button = one detent to the left, right mouse button = one to the right,
//   Enter or Space = press. Arrow keys left/right turn as well.
// The mouse wheel stays as an extra: one event per notch becomes one detent,
// the small events of a trackpad or a smooth-scrolling mouse are summed up and
// can lose detents. That is why the buttons are the main way.
"use strict";

HMI.Input = class {
  constructor(target) {
    this.onTurn = () => {};   // called with +1 (right, clockwise) or -1 (left)
    this.onPress = () => {};
    this.acc = 0;

    target.addEventListener("wheel", (e) => {
      e.preventDefault();
      const notch = e.deltaMode !== 0 || Math.abs(e.deltaY) >= 40;
      if (notch) {
        this.acc = 0;
        if (e.deltaY !== 0) this.onTurn(e.deltaY > 0 ? 1 : -1);
        return;
      }
      this.acc += e.deltaY;
      while (Math.abs(this.acc) >= 100) {
        const dir = this.acc > 0 ? 1 : -1;
        this.acc -= dir * 100;
        this.onTurn(dir);
      }
    }, { passive: false });

    target.addEventListener("mousedown", (e) => {
      if (e.button === 0) { e.preventDefault(); this.onTurn(-1); }
      else if (e.button === 2) { e.preventDefault(); this.onTurn(1); }
    });
    // The right button turns, so no context menu on the matrix.
    target.addEventListener("contextmenu", (e) => e.preventDefault());

    window.addEventListener("keydown", (e) => {
      if (e.target && ["INPUT", "SELECT", "BUTTON"].includes(e.target.tagName)) return;
      if (e.key === "ArrowRight") { e.preventDefault(); this.onTurn(1); }
      else if (e.key === "ArrowLeft") { e.preventDefault(); this.onTurn(-1); }
      else if (e.key === " " || e.key === "Enter") { e.preventDefault(); this.onPress(); }
    });
  }
};
