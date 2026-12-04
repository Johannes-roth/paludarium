// Test image for step 1: frame, color bars, gray ramp, a breathing pixel and a
// dot that the encoder moves one position per detent. A press changes its color.
// It stays as a view of its own next to the prototype, to check the emulator
// and the hardware limits (frame rate, color depth, brightness). A second view
// shows fades, to see the steps of the panel and colors that tip (#267).
"use strict";

HMI.scenes = HMI.scenes || {};

HMI.scenes.test = class {
  static label = "Test image";

  constructor() {
    this.pos = 0;     // position of the dot, 0..WIDTH-4 along row 26
    this.pressed = 0; // number of presses
    this.view = "image"; // "image" or "fades"
  }

  turn(dir) {
    const max = HMI.config.WIDTH - 4; // the 2-pixel dot stays inside the frame
    // End stop instead of wrap-around (E60).
    this.pos = Math.max(0, Math.min(max, this.pos + dir));
  }

  press() { this.pressed++; }

  status() { return this.view === "fades" ? "fades" : "dot at x = " + (this.pos + 1); }

  // Left column of the tab “Test image”: what to look at.
  mountLeft(col) {
    const sec = HMI.ui.section("test_about", "What the test image shows", true);
    sec.body.innerHTML = `<ul class="plain">
      <li><b>Frame</b> along the edge: exactly 64 × 32 pixels are used. Corners: top left red, top right green, bottom left blue.</li>
      <li><b>Color bars</b> and a <b>gray ramp</b>: the steps of the color depth and the brightness under “Emulator” › “Hardware limits” in the top bar.</li>
      <li><b>Breathing pixel</b> on the right, period 4 s.</li>
      <li><b>Dot</b> at the bottom: one position per detent, end stop at both ends (E60). A press changes its color.</li>
    </ul>
    <p><b>Fades:</b> white, orange and blue, each as a ramp from full on the left to 0 on the right, and below it fading to black in ${HMI.scenes.test.FADE_MS / 1000} s. Look for visible steps and colors that tip: orange turns red where green reaches 0 before red. Color depth and brightness under “Emulator” › “Hardware limits”.</p>`;
    const sw = HMI.ui.segmented([
      { value: "image", label: "Test image" },
      { value: "fades", label: "Fades" },
    ], this.view, (v) => { this.view = v; });
    sec.body.insertBefore(HMI.ui.field("View", sw), sec.body.firstChild);
    col.appendChild(sec.el);
  }

  // Fades: per color a ramp in space (rows 1..4 of its band) and a fade in
  // time (rows 5..8), both linear in the value as the firmware would step it.
  drawFades(m, t) {
    m.clear();
    const T = HMI.scenes.test;
    const p = t % (T.FADE_MS + T.HOLD_MS * 2);
    // full for HOLD_MS, fading for FADE_MS, black for HOLD_MS
    const k = p < T.HOLD_MS ? 1 : p < T.HOLD_MS + T.FADE_MS ? 1 - (p - T.HOLD_MS) / T.FADE_MS : 0;
    T.FADE_COLORS.forEach((c, n) => {
      const y0 = 1 + n * 10;
      for (let x = 0; x < m.w; x++) {
        const v = 1 - x / (m.w - 1);
        for (let y = y0; y < y0 + 4; y++) m.set(x, y, c[0] * v, c[1] * v, c[2] * v);
        for (let y = y0 + 4; y < y0 + 8; y++) m.set(x, y, c[0] * k, c[1] * k, c[2] * k);
      }
    });
  }

  draw(m, t) {
    if (this.view === "fades") { this.drawFades(m, t); return; }
    const W = m.w, H = m.h;
    m.clear();

    // Frame along the edge: shows that exactly 64 x 32 pixels are used.
    for (let x = 0; x < W; x++) { m.set(x, 0, 0.4, 0.4, 0.4); m.set(x, H - 1, 0.4, 0.4, 0.4); }
    for (let y = 0; y < H; y++) { m.set(0, y, 0.4, 0.4, 0.4); m.set(W - 1, y, 0.4, 0.4, 0.4); }
    // Corner markers: top left red, top right green, bottom left blue (orientation).
    m.set(0, 0, 1, 0, 0); m.set(W - 1, 0, 0, 1, 0); m.set(0, H - 1, 0, 0, 1); m.set(W - 1, H - 1, 1, 1, 1);

    // Color bars, rows 3..8.
    const colors = [[1, 0, 0], [1, 1, 0], [0, 1, 0], [0, 1, 1], [0, 0, 1], [1, 0, 1], [1, 1, 1]];
    const bw = Math.floor((W - 4) / colors.length);
    colors.forEach((c, k) => {
      for (let x = 0; x < bw; x++) for (let y = 3; y < 9; y++) m.set(2 + k * bw + x, y, c[0], c[1], c[2]);
    });

    // Gray ramp, rows 11..16, linear in the value: shows the steps of the
    // panel and the brightness.
    for (let x = 2; x < W - 2; x++) {
      const v = (x - 2) / (W - 5);
      for (let y = 11; y < 17; y++) m.set(x, y, v, v, v);
    }

    // Breathing pixel (device_use: "I am alive"), period 4 s.
    const breath = 0.05 + 0.25 * (0.5 - 0.5 * Math.cos((t / 4000) * Math.PI * 2));
    m.set(W - 4, 20, breath, breath * 0.6, 0);

    // Track and dot moved by the encoder, rows 25..27.
    for (let x = 1; x < W - 1; x++) m.set(x, 26, 0.08, 0.08, 0.08);
    const col = this.pressed % 2 ? [1, 0.5, 0] : [0, 0.8, 1];
    for (let dx = 0; dx < 2; dx++) for (let dy = 0; dy < 3; dy++) m.set(1 + this.pos + dx, 25 + dy, col[0], col[1], col[2]);
  }
};

// The fade preview (#267): about 2 s to black, with a moment full and a
// moment black around it. Orange as 255 / 128 / 0.
HMI.scenes.test.FADE_MS = 2000;
HMI.scenes.test.HOLD_MS = 500;
HMI.scenes.test.FADE_COLORS = [[1, 1, 1], [1, 128 / 255, 0], [0, 0, 1]];
