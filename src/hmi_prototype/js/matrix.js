// The matrix: a frame buffer of 64 x 32 RGB pixels and its drawing onto a canvas.
// Screens draw into the buffer with set(); render() shows it like the real LEDs:
// global brightness first, then rounding to the available gray levels, so that
// dimming costs gray levels on screen as it does on the panel.
"use strict";

HMI.Matrix = class {
  constructor(canvas) {
    const c = HMI.config;
    this.w = c.WIDTH;
    this.h = c.HEIGHT;
    this.buf = new Float32Array(this.w * this.h * 3); // r, g, b in 0..1
    this.canvas = canvas;
    this.ctx = canvas.getContext("2d");
    this.look = "led";           // "led" (round dots with gaps) or "flat" (squares)
    this.grayBits = c.GRAY_BITS;
    this.brightness = c.BRIGHTNESS;
    this.cell = 10;              // CSS pixels per LED, set by setCellSize()
  }

  clear() { this.buf.fill(0); }

  // Sets one pixel. Coordinates outside the matrix are ignored (no wrap-around).
  set(x, y, r, g, b) {
    x = Math.floor(x); y = Math.floor(y);
    if (x < 0 || y < 0 || x >= this.w || y >= this.h) return;
    const i = (y * this.w + x) * 3;
    this.buf[i] = r; this.buf[i + 1] = g; this.buf[i + 2] = b;
  }

  get(x, y) {
    const i = (y * this.w + x) * 3;
    return [this.buf[i], this.buf[i + 1], this.buf[i + 2]];
  }

  // Rounds a channel value 0..1 to the gray levels of the panel.
  quantize(v) {
    const max = Math.pow(2, this.grayBits) - 1;
    const scaled = Math.max(0, Math.min(1, v * this.brightness));
    return Math.round(scaled * max) / max;
  }

  // CSS pixels per LED. The canvas gets device pixels so that it stays sharp.
  setCellSize(cssPx) {
    this.cell = cssPx;
    const dpr = window.devicePixelRatio || 1;
    this.canvas.style.width = (this.w * cssPx) + "px";
    this.canvas.style.height = (this.h * cssPx) + "px";
    this.canvas.width = Math.round(this.w * cssPx * dpr);
    this.canvas.height = Math.round(this.h * cssPx * dpr);
  }

  render() {
    const ctx = this.ctx;
    const cw = this.canvas.width / this.w;
    const ch = this.canvas.height / this.h;
    ctx.imageSmoothingEnabled = false;
    ctx.fillStyle = "#000";
    ctx.fillRect(0, 0, this.canvas.width, this.canvas.height);

    for (let y = 0; y < this.h; y++) {
      for (let x = 0; x < this.w; x++) {
        const i = (y * this.w + x) * 3;
        const r = this.quantize(this.buf[i]);
        const g = this.quantize(this.buf[i + 1]);
        const b = this.quantize(this.buf[i + 2]);
        if (this.look === "led") {
          // An LED that is off still shows as a dark dot, as on the real panel.
          const off = 0.08;
          ctx.fillStyle = rgb(Math.max(r, off * 0.5), Math.max(g, off * 0.5), Math.max(b, off * 0.5));
          ctx.beginPath();
          ctx.arc((x + 0.5) * cw, (y + 0.5) * ch, Math.min(cw, ch) * 0.38, 0, Math.PI * 2);
          ctx.fill();
        } else {
          if (r === 0 && g === 0 && b === 0) continue;
          ctx.fillStyle = rgb(r, g, b);
          ctx.fillRect(Math.floor(x * cw), Math.floor(y * ch), Math.ceil(cw), Math.ceil(ch));
        }
      }
    }
  }
};

function rgb(r, g, b) {
  return "rgb(" + Math.round(r * 255) + "," + Math.round(g * 255) + "," + Math.round(b * 255) + ")";
}
