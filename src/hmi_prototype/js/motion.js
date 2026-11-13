// Transitions and animations (step 5). A transition is “picture A → picture B
// over time” (README, “Transitions and animations”): the page that was shown
// is kept as a picture, the new page is drawn live, and both are put onto the
// matrix with an offset and a brightness that follow an easing curve.
//
// Where the prototype moves, each a block with variants (variants.js, group
// “motion”):
//   page    a turn to the next page of a row: slide, shared axis, fade, cut
//   level   opening a row and “Back”: the same, but vertical, so that a
//           change of level looks different from a turn
//   focus   from one station of a page to the next: the frame or the line
//           glides, or jumps (cut)
//   bounce  the end stop (E60): the page moves the way a turn would move it
//           and springs back
//   wake    the display fades in on waking and out before dark (E64)
//   breath  the breathing of the status pixels
// The pagination fades in, holds and fades out in the navigator (its
// times are switches of the group “motion” as well).
//
// Only the page moves: the status bar, the pagination, the maintenance
// indicator and the status pixels stay where they are (drawChrome).
//
// No DOM here, so that the tests can run it without a browser.
"use strict";

HMI.motion = (function () {
  const W = HMI.config.WIDTH, H = HMI.config.HEIGHT;
  const clamp = (x, a = 0, b = 1) => Math.max(a, Math.min(b, x));

  // ---- easing curves: progress 0..1 -> 0..1 ---------------------------------
  // Spring overshoots by about 4 % and settles, the others stay in 0..1.
  const EASINGS = {
    linear: (t) => t,
    out: (t) => 1 - Math.pow(1 - t, 3),
    inout: (t) => (t < 0.5 ? 4 * t * t * t : 1 - Math.pow(-2 * t + 2, 3) / 2),
    expo: (t) => (t >= 1 ? 1 : 1 - Math.pow(2, -10 * t)),
    spring: (t) => (t >= 1 ? 1 : 1 - Math.exp(-8 * t) * Math.cos(2 * Math.PI * 1.05 * t)),
  };
  function ease(name, t) {
    if (t <= 0) return 0;
    if (t >= 1) return 1;
    return (EASINGS[name] || EASINGS.linear)(t);
  }

  // ---- end stop: offset of the page over the bounce, peak 1 ----------------
  // spring: out, back with an overshoot of about a third, settles exactly at 0
  // nudge: out and back once, no overshoot
  const springRaw = (p) => Math.exp(-3.5 * p) * Math.sin(3 * Math.PI * p);
  let springPeak = 0;
  for (let i = 0; i <= 200; i++) springPeak = Math.max(springPeak, springRaw(i / 200));
  function bounceShape(style, p) {
    if (p <= 0 || p >= 1) return 0;
    if (style === "spring") return springRaw(p) / springPeak;
    return p < 0.4 ? EASINGS.out(p / 0.4) : 1 - EASINGS.inout((p - 0.4) / 0.6);
  }

  // ---- breathing of the status pixels: 0..1 over one period ------------------
  // sine: in and out alike. breath: in 40 %, out 45 %, a rest of 15 % at the
  // bottom, like a sleeping person.
  function breath(t, periodMs, style) {
    const ph = ((t % periodMs) + periodMs) % periodMs / periodMs;
    if (style !== "breath") return 0.5 - 0.5 * Math.cos(ph * Math.PI * 2);
    if (ph < 0.4) return EASINGS.inout(ph / 0.4);
    if (ph < 0.85) return 1 - EASINGS.inout((ph - 0.4) / 0.45);
    return 0;
  }

  // ---- a picture of 64 × 32 RGB pixels ---------------------------------------
  class Layer {
    constructor() { this.w = W; this.h = H; this.buf = new Float32Array(W * H * 3); }
    clear() { this.buf.fill(0); }
    set(x, y, r, g, b) {
      x = Math.floor(x); y = Math.floor(y);
      if (x < 0 || y < 0 || x >= W || y >= H) return;
      const i = (y * W + x) * 3;
      this.buf[i] = r; this.buf[i + 1] = g; this.buf[i + 2] = b;
    }
    get(x, y) { const i = (y * W + x) * 3; return [this.buf[i], this.buf[i + 1], this.buf[i + 2]]; }
    copyFrom(o) { this.buf.set(o.buf); }
  }

  // Adds src onto dst, shifted by dx, dy and dimmed by a, only in the rows
  // y0..y1-1. sub: a shift between two LEDs shares the light of a pixel
  // between its neighbors (softer, but blurrier while moving); otherwise the
  // shift is rounded to whole LEDs.
  function blit(dst, src, dx, dy, a, sub, y0 = 0, y1 = H) {
    if (a <= 0) return;
    if (!sub) { dx = Math.round(dx); dy = Math.round(dy); }
    const ix = Math.floor(dx), iy = Math.floor(dy);
    const fx = dx - ix, fy = dy - iy;
    const taps = [[0, 0, (1 - fx) * (1 - fy)], [1, 0, fx * (1 - fy)], [0, 1, (1 - fx) * fy], [1, 1, fx * fy]].filter((q) => q[2] > 1e-4);
    const s = src.buf, d = dst.buf;
    for (let y = 0; y < H; y++) {
      for (let x = 0; x < W; x++) {
        const i = (y * W + x) * 3;
        if (s[i] === 0 && s[i + 1] === 0 && s[i + 2] === 0) continue;
        for (const [ox, oy, w] of taps) {
          const tx = x + ix + ox, ty = y + iy + oy;
          if (tx < 0 || tx >= W || ty < y0 || ty >= y1) continue;
          const j = (ty * W + tx) * 3, k = w * a;
          d[j] += s[i] * k; d[j + 1] += s[i + 1] * k; d[j + 2] += s[i + 2] * k;
        }
      }
    }
  }

  // ---- the transitions of one prototype ---------------------------------------
  // Per frame (prototype_scene.js):
  //   begin(t, key, move, o)   new move of the navigator? start what it moves
  //   gliding()                the focus glides: draw the page without its mark
  //   compose(m, t, o, info)   the page onto the matrix, returns the brightness
  //                            for what is on every page
  class Engine {
    constructor() {
      this.shown = new Layer();  // what the page area showed in the last frame
      this.from = new Layer();   // picture A of a running transition
      this.cur = new Layer();    // the current page, drawn live every frame (picture B)
      this.seq = -1;
      this.reset();
    }

    reset() {
      this.trans = null; this.glide = null; this.bounce = null; this.wake = null;
      this.key = null; this.rect = null; this.fade = null; this.level = 1;
      this.shown.clear();
    }

    // key: row and page shown. move: the last move of the navigator.
    begin(t, key, move, o) {
      const fresh = !!move && move.seq !== this.seq;
      if (move) this.seq = move.seq;
      const changed = this.key !== null && key !== this.key;
      if (fresh && (move.type === "page" || move.type === "open" || move.type === "back")) {
        const el = move.type === "page" ? "page" : "level";
        const style = o[el + "_style"];
        this.glide = null;
        if (changed && style !== "cut") {
          this.from.copyFrom(this.shown); // also a half finished transition goes on from where it is
          this.trans = {
            el, style, axis: el === "page" ? "x" : "y",
            dir: move.type === "page" ? move.dir : move.type === "open" ? 1 : -1,
            t0: move.t, ms: Number(o[el + "_ms"]), ease: o[el + "_ease"],
          };
        } else this.trans = null;
      } else if (fresh && move.type === "focus") {
        this.glide = o.focus_style === "glide" && this.rect && !changed
          ? { from: Object.assign({}, this.rect), t0: move.t, ms: Number(o.focus_ms), ease: o.focus_ease } : null;
      } else if (fresh && move.type === "endstop") {
        this.bounce = o.bounce_style === "off" ? null : { dir: move.dir, t0: move.t, ms: Number(o.bounce_ms), px: Number(o.bounce_px), style: o.bounce_style };
      } else if (fresh && move.type === "wake") {
        this.trans = null; this.glide = null;
        this.wake = { t0: move.t, ms: Number(o.wake_in_ms), ease: o.wake_ease };
      } else if (changed) {
        this.trans = null; this.glide = null; // a page came or went by itself: a cut (E63)
      }
      this.key = key;
      this.noMark = !!this.glide;
    }

    gliding() { return this.noMark; }

    // info: { zones, focusRect, brightness (fade-out of the navigator, linear),
    //         drawMark(layer, rect) }
    compose(m, t, o, info) {
      const sub = o.motion_px === "sub";
      const Z = info.zones;
      const y0 = Z.top.y, y1 = Z.pag.overlay ? H : Z.pag.y;

      // The focus glides from where it was shown to where it is now.
      let rect = info.focusRect;
      if (this.glide) {
        const p = (t - this.glide.t0) / this.glide.ms;
        if (p >= 1 || !rect || !(this.glide.ms > 0)) this.glide = null;
        else {
          const e = ease(this.glide.ease, p), a = this.glide.from;
          const lerp = (k) => Math.round(a[k] + (rect[k] - a[k]) * e);
          rect = { x: lerp("x"), y: lerp("y"), w: Math.max(1, lerp("w")), h: Math.max(1, lerp("h")), style: rect.style };
        }
      }
      if (this.noMark && rect) info.drawMark(this.cur, rect); // drawn without its mark: the mark at its place
      this.rect = rect ? Object.assign({}, rect) : null;

      // End stop: the page is pushed the way the turn would move it.
      let bx = 0;
      if (this.bounce) {
        const b = this.bounce, p = (t - b.t0) / b.ms;
        if (p >= 1 || !(b.ms > 0)) this.bounce = null;
        else bx = -b.dir * b.px * bounceShape(b.style, p);
      }

      this.shown.clear();
      const tr = this.trans;
      let p = tr ? (t - tr.t0) / tr.ms : 1;
      if (tr && (p >= 1 || !(tr.ms > 0))) { this.trans = null; p = 1; }
      if (this.trans) {
        const e = ease(tr.ease, p), d = tr.dir;
        const D = tr.axis === "x" ? W : y1 - y0;
        let off0 = 0, off1 = 0, a0 = 1, a1 = 1;
        if (tr.style === "slide") { off0 = -d * D * e; off1 = d * D * (1 - e); }
        else if (tr.style === "axis") {
          // shared axis: a short way of 10 (across) or 6 (down) LEDs, the old
          // page fades out in the first 40 %, the new one in from 25 %
          const S = tr.axis === "x" ? 10 : 6;
          off0 = -d * S * e; off1 = d * S * (1 - e);
          a0 = clamp(1 - e / 0.4); a1 = clamp((e - 0.25) / 0.75);
        } else { a0 = clamp(1 - e); a1 = clamp(e); } // fade
        const put = (src, off, a) => (tr.axis === "x" ? blit(this.shown, src, off + bx, 0, a, sub, y0, y1) : blit(this.shown, src, bx, off, a, sub, y0, y1));
        put(this.from, off0, a0);
        put(this.cur, off1, a1);
      } else {
        blit(this.shown, this.cur, bx, 0, 1, sub, y0, y1);
      }

      // Brightness: fading in after waking, fading out before dark.
      const b = info.brightness;
      // A press during the fade-out counts as awake (E62): back up from where it was.
      if (b >= 1 && this.fade !== null && !this.wake) this.wake = { t0: t, ms: Number(o.wake_in_ms), ease: o.wake_ease, from: this.level };
      let level = 1;
      if (this.wake) {
        const w = this.wake, q = w.ms > 0 ? (t - w.t0) / w.ms : 1, f = w.from || 0;
        if (q >= 1) this.wake = null; else level = clamp(f + (1 - f) * ease(w.ease, q));
      }
      this.fade = b < 1 ? 1 - b : null;
      if (b < 1) level *= clamp(1 - ease(o.wake_ease, 1 - b));

      const s = this.shown.buf;
      for (let y = y0; y < y1; y++) for (let x = 0; x < W; x++) {
        const i = (y * W + x) * 3;
        if (s[i] || s[i + 1] || s[i + 2]) m.set(x, y, s[i] * level, s[i + 1] * level, s[i + 2] * level);
      }
      this.level = level;
      return level;
    }

    // What moves right now, for the status line and the curves in the panel:
    // [{ el, p, frame, frames }], p the progress 0..1.
    active(t) {
      const out = [];
      const add = (el, t0, ms) => {
        if (!(ms > 0)) return;
        const p = clamp((t - t0) / ms);
        out.push({ el, p, frame: HMI.clock.frames(t - t0), frames: HMI.clock.frames(ms) });
      };
      if (this.trans) add(this.trans.el, this.trans.t0, this.trans.ms);
      if (this.glide) add("focus", this.glide.t0, this.glide.ms);
      if (this.bounce) add("bounce", this.bounce.t0, this.bounce.ms);
      if (this.wake) add("wake", this.wake.t0, this.wake.ms);
      if (this.fade !== null) out.push({ el: "wake", p: this.fade, frame: null, frames: null, out: true });
      return out;
    }
  }

  return { EASINGS, ease, bounceShape, breath, Layer, blit, Engine };
})();
