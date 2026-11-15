// Tests of the transitions and animations (step 5), on the computer without
// a browser:
//   node src/hmi_prototype/tests/motion_test.js
// The clock of the browser is replaced by one the test moves by hand, the
// matrix by a plain picture (motion.js, Layer).
"use strict";

const fs = require("fs");
const path = require("path");
const vm = require("vm");
const assert = require("assert");

const root = path.join(__dirname, "..", "js");
const files = ["config.js", "clock.js", "fonts.js", "fonts/placeholder_3x5.js", "fonts/fixed_4x6.js", "fonts/fixed_5x7.js", "fonts/fixed_5x8.js", "fonts/fixed_6x10.js", "icons.js", "icons/set.js", "variants.js", "layout.js", "motion.js", "blocks.js",
  "structures/variant_a.js", "structures/variant_b.js", "structures/variant_c.js", "device_sim.js", "navigator.js", "prototype_scene.js"];

function load() {
  const time = { now: 0 };
  const sandbox = { console, performance: { now: () => time.now } };
  sandbox.window = sandbox;
  vm.createContext(sandbox);
  for (const f of files) vm.runInContext(fs.readFileSync(path.join(root, f), "utf8"), sandbox, { filename: f });
  sandbox.HMI.time = time;
  return sandbox.HMI;
}

// The prototype with its scene, woken up, on the first status page.
function prototype(HMI, values = {}) {
  for (const [k, v] of Object.entries(values)) HMI.variants.set(k, v);
  const scene = new HMI.scenes.prototype();
  const m = new HMI.motion.Layer();
  let t = 1000;
  const frame = (ms = 1000 / 60) => { t += ms; scene.draw(m, t); return m; };
  const turn = (d) => { scene.nav.turn(d, t); };
  const press = () => { scene.nav.press(t); };
  scene.nav.turn(1, t); // wakes (E62)
  frame(500);
  return { scene, m, frame, turn, press, get t() { return t; } };
}

// The page alone, drawn without motion, for comparison.
function pageAlone(HMI, x) {
  const L = new HMI.motion.Layer();
  const o = HMI.variants.snapshot();
  HMI.scenes.prototype.drawView(L, x.scene.nav.view(x.t), x.scene.sim, o, x.t);
  return L;
}
const same = (a, b) => a.buf.every((v, i) => Math.abs(v - b.buf[i]) < 1e-6);
const lit = (L) => { let n = 0; for (let i = 0; i < L.buf.length; i += 3) if (L.buf[i] + L.buf[i + 1] + L.buf[i + 2] > 0.01) n++; return n; };
const copy = (HMI, L) => { const c = new HMI.motion.Layer(); c.copyFrom(L); return c; };

const tests = [];
const test = (name, fn) => tests.push({ name, fn });

test("easing curves start at 0 and end at 1, only Spring overshoots, by about 4 %", () => {
  const M = load().motion;
  for (const name of Object.keys(M.EASINGS)) {
    assert.strictEqual(M.ease(name, 0), 0, name);
    assert.strictEqual(M.ease(name, 1), 1, name);
    let max = 0, prev = 0, monotone = true;
    for (let i = 1; i <= 100; i++) { const v = M.ease(name, i / 100); max = Math.max(max, v); if (v < prev - 1e-9) monotone = false; prev = v; }
    if (name === "spring") assert.ok(max > 1.02 && max < 1.06, "spring overshoot " + max);
    else { assert.ok(max <= 1 + 1e-9, name); assert.ok(monotone, name + " only goes forward"); }
  }
});

test("end stop: the bounce starts and ends at rest, Spring overshoots, Nudge does not", () => {
  const M = load().motion;
  for (const style of ["spring", "nudge"]) {
    assert.strictEqual(M.bounceShape(style, 0), 0);
    assert.strictEqual(M.bounceShape(style, 1), 0);
    let max = -1, min = 1;
    for (let i = 0; i <= 200; i++) { const v = M.bounceShape(style, i / 200); max = Math.max(max, v); min = Math.min(min, v); }
    assert.ok(Math.abs(max - 1) < 0.01, style + " peak " + max);
    if (style === "spring") assert.ok(min < -0.2, "spring swings back over the rest"); else assert.ok(min >= 0, "nudge stays on one side");
  }
});

test("breathing stays in 0..1 and repeats with its period, Breath rests at the bottom", () => {
  const M = load().motion;
  for (const style of ["sine", "breath"]) {
    for (let t = 0; t < 8000; t += 37) {
      const v = M.breath(t, 4000, style);
      assert.ok(v >= 0 && v <= 1, style);
      assert.ok(Math.abs(v - M.breath(t + 4000, 4000, style)) < 1e-9, style + " period");
    }
  }
  assert.strictEqual(M.breath(3800, 4000, "breath"), 0, "the rest in the last 15 %");
});

test("the navigator reports every move: page, focus, end stop, open, back, wake", () => {
  const HMI = load();
  const sim = new HMI.DeviceSim();
  sim.setAlarm("leak"); // an alarm page with buttons first in the carousel
  const nav = new HMI.Navigator(HMI.structures.a, sim, 0);
  nav.turn(1, 10);
  assert.strictEqual(nav.move.type, "wake");
  nav.turn(-1, 20);
  assert.strictEqual(nav.move.type, "endstop", "the alarm page is first");
  assert.strictEqual(nav.move.dir, -1);
  nav.turn(1, 30);
  assert.strictEqual(nav.move.type, "focus", "to the first button of the alarm page");
  let guard = 0;
  while (nav.current().button && guard++ < 10) nav.turn(1, 40 + guard);
  assert.strictEqual(nav.move.type, "page", "from the last button to the next page");
  const seq = nav.move.seq;
  while (nav.current().page.id !== "menu" && guard++ < 30) nav.turn(1, 100 + guard);
  nav.press(200);
  assert.strictEqual(nav.move.type, "open");
  assert.ok(nav.move.seq > seq, "every move counts up");
  nav.turn(-1, 210);
  while (nav.current().page.kind !== "back" && guard++ < 50) nav.turn(-1, 220 + guard);
  nav.press(300);
  assert.strictEqual(nav.move.type, "back");
});

test("pagination: fades in only when it was gone, then holds and fades out", () => {
  const HMI = load();
  const nav = new HMI.Navigator(HMI.structures.a, new HMI.DeviceSim(), 0);
  nav.pagInMs = 100;
  nav.turn(1, 0); // wakes
  nav.turn(1, 1000);
  assert.strictEqual(nav.view(1000).paginationAlpha, 0, "starts dark");
  assert.ok(Math.abs(nav.view(1050).paginationAlpha - 0.5) < 1e-9, "half way in");
  nav.turn(-1, 1200);
  assert.strictEqual(nav.view(1200).paginationAlpha, 1, "a second turn while it is shown does not fade it in again");
  assert.strictEqual(nav.view(1200 + 1500 + 300).paginationAlpha, 0, "gone after hold and fade-out");
});

test("page change, Slide: starts with the old page, ends exactly on the new one, both in between", () => {
  const HMI = load();
  const x = prototype(HMI, { page_style: "slide", page_ms: 200, page_ease: "linear" });
  // The page area alone (motion.shown), without the pagination that changes at once.
  const before = copy(HMI, x.scene.motion.shown);
  x.turn(1);
  x.frame(0.001);
  assert.ok(same(x.scene.motion.shown, before), "the first moment still shows the old page");
  x.frame(100 - 0.001);
  const mid = copy(HMI, x.scene.motion.shown);
  const after = copy(HMI, x.scene.motion.cur);
  assert.ok(!same(mid, before) && !same(mid, after), "half way: neither page alone");
  x.frame(100);
  assert.ok(same(x.m, pageAlone(HMI, x)), "after 200 ms exactly the new page");
});

test("page change, Cut: the new page at once", () => {
  const HMI = load();
  const x = prototype(HMI, { page_style: "cut" });
  x.turn(1);
  x.frame(1);
  assert.ok(same(x.m, pageAlone(HMI, x)));
});

test("only the page moves: the status bar stays where it is during a slide", () => {
  const HMI = load();
  const x = prototype(HMI, { zones: "6-9-9-1", status_bar: "temp", page_style: "slide", page_ms: 200, page_ease: "linear" });
  const bar = (L) => Array.from(L.buf.slice(0, 64 * 6 * 3));
  const before = bar(x.m);
  x.turn(1);
  x.frame(100);
  assert.deepStrictEqual(bar(x.m), before, "the rows of the status bar are unchanged half way");
});

test("change of level moves vertically, a page change horizontally", () => {
  const HMI = load();
  const x = prototype(HMI, { page_style: "slide", level_style: "slide", page_ms: 200, level_ms: 200, page_ease: "linear", level_ease: "linear" });
  x.turn(1);
  x.frame(50);
  assert.strictEqual(x.scene.motion.trans.axis, "x");
  x.frame(300);
  let guard = 0;
  while (x.scene.nav.current().page.id !== "menu" && guard++ < 30) { x.turn(1); x.frame(300); }
  x.press();
  x.frame(50);
  assert.strictEqual(x.scene.motion.trans.el, "level");
  assert.strictEqual(x.scene.motion.trans.axis, "y");
  assert.strictEqual(x.scene.motion.trans.dir, 1, "down a level: the new page comes from below");
});

test("focus glide: the frame moves between the stations and lands on the button", () => {
  const HMI = load();
  HMI.variants.set("focus", "frame");
  const x = prototype(HMI, { focus_style: "glide", focus_ms: 100, focus_ease: "linear" });
  x.scene.sim.setAlarm("leak");
  x.frame(300);
  // to the alarm page, then from its first button to the second
  for (let i = 0; i < 6; i++) { x.turn(-1); x.frame(400); } // to the end stop: the alarm page itself
  assert.ok(!x.scene.nav.current().button, "on the alarm page");
  x.turn(1); x.frame(400);
  assert.ok(x.scene.nav.current().button, "on the first button");
  const a = Object.assign({}, x.scene.motion.rect);
  x.turn(1); x.frame(50);
  const mid = Object.assign({}, x.scene.motion.rect);
  x.frame(100);
  const b = Object.assign({}, x.scene.motion.rect);
  assert.ok(b.x > a.x, "the second button is right of the first");
  assert.ok(mid.x > a.x && mid.x < b.x, "half way the frame is between them: " + [a.x, mid.x, b.x]);
  assert.ok(same(x.m, pageAlone(HMI, x)), "at the end exactly the page with its focus");
});

test("end stop: the page moves the way of the turn and comes back to rest", () => {
  const HMI = load();
  const x = prototype(HMI, { bounce_style: "nudge", bounce_px: 3, bounce_ms: 200 });
  const rest = copy(HMI, x.m);
  x.turn(-1); // the first page: end stop on the left
  assert.strictEqual(x.scene.nav.move.type, "endstop");
  x.frame(80);
  assert.ok(!same(x.m, rest), "moved");
  x.frame(200);
  assert.ok(same(x.m, rest), "back at rest");
});

test("waking fades in from dark, Cut (0 ms) is at once", () => {
  const HMI = load();
  const x = prototype(HMI, { wake_in_ms: 200, wake_ease: "linear" });
  assert.strictEqual(x.scene.motion.level, 1);
  x.scene.nav.display = "dark";
  x.frame();
  x.turn(1);
  x.frame(0.001);
  assert.ok(x.scene.motion.level < 0.01, "starts dark");
  x.frame(100);
  assert.ok(Math.abs(x.scene.motion.level - 0.5) < 0.02, "half way " + x.scene.motion.level);
  x.frame(150);
  assert.strictEqual(x.scene.motion.level, 1);
});

test("switches: Snappy is the start, every preset has valid values, numbers keep their steps", () => {
  const HMI = load();
  const V = HMI.variants;
  assert.strictEqual(V.motionPreset(), "snappy", "the starting values are the preset Snappy");
  for (const p of V.MOTION_PRESETS) {
    for (const [id, v] of Object.entries(p.set)) {
      assert.ok(id in V.values, p.value + ": " + id);
      V.set(id, v);
      assert.strictEqual(V.get(id), String(v), p.value + ": " + id + " = " + v);
    }
    assert.strictEqual(V.motionPreset(), p.value);
  }
  V.set("page_ms", 205);
  assert.notStrictEqual(V.get("page_ms"), "205", "off the 10 ms steps is refused");
  V.set("page_ms", 5000);
  assert.notStrictEqual(V.get("page_ms"), "5000", "above the maximum is refused");
  for (const s of V.SWITCHES.filter((x) => x.group === "motion")) {
    assert.ok(s.element === null || V.MOTION_ELEMENTS.some((e) => e.id === s.element), s.id);
    assert.ok(s.question, s.id + " names its item of open_questions");
  }
});

test("clock: slow motion, pause and single frames", () => {
  const HMI = load();
  const c = HMI.clock, T = HMI.time;
  const t0 = c.now();
  T.now += 100;
  assert.strictEqual(c.now() - t0, 100);
  c.setSpeed(0.25);
  const t1 = c.now();
  T.now += 100;
  assert.strictEqual(c.now() - t1, 25, "a quarter of the time");
  c.setPaused(true);
  const t2 = c.now();
  T.now += 1000;
  assert.strictEqual(c.now(), t2, "stands still");
  c.setFps(30);
  c.step();
  assert.ok(Math.abs(c.now() - t2 - 1000 / 30) < 1e-9, "one frame of the panel further");
  assert.strictEqual(c.frames(200), 6, "200 ms are 6 frames at 30 fps");
});

let failed = 0;
for (const t of tests) {
  try { t.fn(); console.log("ok   " + t.name); } catch (e) { failed++; console.log("FAIL " + t.name + "\n     " + e.message); }
}
console.log(failed ? failed + " of " + tests.length + " failed" : "all " + tests.length + " passed");
process.exit(failed ? 1 : 0);
