// The encoder in the browser: mouse wheel = one detent per step, click = press.
// Arrow keys left/right turn, Space or Enter presses.
// A mouse wheel sends one event per notch, which becomes exactly one detent.
// A trackpad sends many small events, they are summed up (may feel jumpy, accepted).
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
      if (e.button === 0) { e.preventDefault(); this.onPress(); }
    });

    window.addEventListener("keydown", (e) => {
      if (e.target && (e.target.tagName === "INPUT" || e.target.tagName === "SELECT")) return;
      if (e.key === "ArrowRight") { e.preventDefault(); this.onTurn(1); }
      else if (e.key === "ArrowLeft") { e.preventDefault(); this.onTurn(-1); }
      else if (e.key === " " || e.key === "Enter") { e.preventDefault(); this.onPress(); }
    });
  }
};
