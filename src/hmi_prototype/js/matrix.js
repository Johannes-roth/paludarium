// The matrix: a frame buffer of 64 x 32 RGB pixels and its drawing onto a canvas.
// Screens draw into the buffer with set(); render() shows it like the real LEDs:
// rounded to the steps of the panel, then dimmed by the OE window, as the
// firmware does it (panel_light.js).
"use strict";

HMI.Matrix = class {
  constructor(canvas) {
    const c = HMI.config;
    this.w = c.WIDTH;
    this.h = c.HEIGHT;
    this.buf = new Float32Array(this.w * this.h * 3); // r, g, b in 0..1
    this.canvas = canvas;
    this.ctx = canvas.getContext("2d");
    this.look = "led";           // "led" (round dots), "flat" (squares) or "diffused"
    // Diffused look: the panel behind a translucent white plastic. Placeholders
    // until a sample of the plastic is tried on the real matrix.
    this.diffusionMm = 0.5;      // how far the light of one LED spreads in the plastic
    this.roomLight = 0.1;        // 0..1, how bright the plastic looks lit from the room
    this.off = document.createElement("canvas"); // 64 x 32, one pixel per LED
    this.off.width = this.w; this.off.height = this.h;
    this.offCtx = this.off.getContext("2d");
    this.offImg = this.offCtx.createImageData(this.w, this.h);
    this.sharp = document.createElement("canvas"); // the LEDs as sharp squares, full size
    this.sharpCtx = this.sharp.getContext("2d");
    this.depthBits = c.COLOR_DEPTH_BITS; // bits per color, 4, 6 or 8
    this.oeClocks = c.OE_CLOCKS;         // global brightness, 1..30 OE clocks per row
    this.adapted = false;                // eye adapted: full white at this setting shown as white
    this.lut = null; this.lutKey = "";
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

  // The screen value 0..1 of a channel value 0..1, as the panel shows it.
  quantize(v) {
    const key = this.depthBits + "/" + this.oeClocks + "/" + this.adapted;
    if (key !== this.lutKey) { this.lut = HMI.panelLight.table(this.depthBits, this.oeClocks, this.adapted); this.lutKey = key; }
    return this.lut[Math.round(Math.max(0, Math.min(1, v)) * 255)];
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
    if (this.look === "diffused") { this.renderDiffused(); return; }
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
          ctx.arc((x + 0.5) * cw, (y + 0.5) * ch, Math.min(cw, ch) * HMI.Matrix.LED_RADIUS, 0, Math.PI * 2);
          ctx.fill();
        } else {
          if (r === 0 && g === 0 && b === 0) continue;
          ctx.fillStyle = rgb(r, g, b);
          ctx.fillRect(Math.floor(x * cw), Math.floor(y * ch), Math.ceil(cw), Math.ceil(ch));
        }
      }
    }
  }

  // Light of every LED spreads in the plastic like a soft blur, a second wider
  // blur gives the halo. The plastic itself is milky white in the room light,
  // the LEDs add their light on top of it. An approximation to compare variants,
  // not a measurement.
  renderDiffused() {
    const ctx = this.ctx;
    const W = this.canvas.width, H = this.canvas.height;
    const d = this.offImg.data;
    for (let p = 0; p < this.w * this.h; p++) {
      d[p * 4] = Math.round(this.quantize(this.buf[p * 3]) * 255);
      d[p * 4 + 1] = Math.round(this.quantize(this.buf[p * 3 + 1]) * 255);
      d[p * 4 + 2] = Math.round(this.quantize(this.buf[p * 3 + 2]) * 255);
      d[p * 4 + 3] = 255;
    }
    this.offCtx.putImageData(this.offImg, 0, 0);

    const a = this.roomLight;
    ctx.save();
    ctx.filter = "none";
    ctx.globalAlpha = 1;
    ctx.globalCompositeOperation = "source-over";
    ctx.fillStyle = rgb(0.93 * a, 0.92 * a, 0.89 * a); // warm white plastic
    ctx.fillRect(0, 0, W, H);

    // First every LED as a round dot at full size, then this image blurred, so
    // that the light spreads from round sources as from the real LEDs and not
    // from squares (user, 13.11.2026). Blurring the small 64 x 32 image directly
    // would leave smoothing artifacts.
    if (this.sharp.width !== W || this.sharp.height !== H) { this.sharp.width = W; this.sharp.height = H; }
    const sc = this.sharpCtx;
    sc.clearRect(0, 0, W, H);
    const cw = W / this.w, ch = H / this.h;
    const dot = Math.min(cw, ch) * HMI.Matrix.LED_RADIUS;
    for (let y = 0; y < this.h; y++) {
      for (let x = 0; x < this.w; x++) {
        const p = (y * this.w + x) * 4;
        if (d[p] === 0 && d[p + 1] === 0 && d[p + 2] === 0) continue;
        sc.fillStyle = "rgb(" + d[p] + "," + d[p + 1] + "," + d[p + 2] + ")";
        sc.beginPath();
        sc.arc((x + 0.5) * cw, (y + 0.5) * ch, dot, 0, Math.PI * 2);
        sc.fill();
      }
    }

    const pxPerMm = cw / HMI.config.PITCH_MM; // device pixels per millimeter
    const r = this.diffusionMm * pxPerMm;
    // A round dot has less light than a full square. The more the plastic
    // spreads the light, the less the dot shape is seen and the more only the
    // amount of light counts: the gain rises from 1 (sharp dots) to the ratio
    // of the areas (light spread over the whole pitch).
    const areaRatio = (cw * ch) / (Math.PI * dot * dot);
    const spread = Math.min(1, r / (0.5 * Math.min(cw, ch)));
    let gain = 1 + (areaRatio - 1) * spread;
    ctx.globalCompositeOperation = "lighter";
    ctx.filter = r > 0 ? "blur(" + r.toFixed(2) + "px)" : "none";
    while (gain > 0.001) { // "lighter" adds up: draw once per whole step of the gain
      ctx.globalAlpha = Math.min(1, gain);
      ctx.drawImage(this.sharp, 0, 0);
      gain -= 1;
    }
    if (r > 0) {
      ctx.globalAlpha = 0.25 * areaRatio * spread; // faint halo around bright areas
      ctx.filter = "blur(" + (r * 4).toFixed(2) + "px)";
      ctx.drawImage(this.sharp, 0, 0);
    }
    ctx.restore();
  }
};

// Radius of one LED as a share of the pitch, in the LED look and as the light
// source of the diffused look. Placeholder until a look at the real panel.
HMI.Matrix.LED_RADIUS = 0.38;

function rgb(r, g, b) {
  return "rgb(" + Math.round(r * 255) + "," + Math.round(g * 255) + "," + Math.round(b * 255) + ")";
}
