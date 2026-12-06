// Tests of the steps and the brightness of the panel (issue #267), on the
// computer without a browser:
//   node src/hmi_prototype/tests/panel_test.js
// The expected values come from the library (components/hub75_dma) and from
// the firmware tests of lit_share() and refresh_rate_hz() (matrix_test.cpp).
"use strict";

const fs = require("fs");
const path = require("path");
const vm = require("vm");
const assert = require("assert");

const root = path.join(__dirname, "..", "js");
const files = ["config.js", "ui.js", "panel_light.js", "matrix.js", "test_scene.js"];

function load() {
  // matrix.js makes canvases in its constructor: a stand-in is enough here.
  const ctx = { createImageData: (w, h) => ({ data: new Uint8ClampedArray(w * h * 4) }) };
  const document = { createElement: () => ({ getContext: () => ctx }) };
  const sandbox = { console, document, Math };
  sandbox.window = sandbox;
  vm.createContext(sandbox);
  for (const f of files) vm.runInContext(fs.readFileSync(path.join(root, f), "utf8"), sandbox, { filename: f });
  return sandbox.HMI;
}

const tests = [];
const test = (name, fn) => tests.push({ name, fn });
const near = (a, b, msg) => assert.ok(Math.abs(a - b) < 1e-9, (msg || "") + ": " + a + " != " + b);

test("the transition bit is the library's at 10 MHz: 0, 2 and 4 at 4, 6 and 8 bits", () => {
  const P = load().panelLight;
  assert.strictEqual(P.transitionBit(4), 0);
  assert.strictEqual(P.transitionBit(6), 2);
  assert.strictEqual(P.transitionBit(8), 4);
  assert.strictEqual(P.refreshHz(4, 0), 325); // as refresh_rate_hz() in the firmware
});

test("4 bits: the same steps as lit_share() of the firmware, the darkest values black", () => {
  const P = load().panelLight;
  const steps = [[0, 0], [17, 0], [34, 0], [51, 0], [54, 0], [55, 1], [68, 1], [128, 3], [194, 8], [230, 12], [254, 15], [255, 15]];
  for (const [v, s] of steps) assert.strictEqual(P.code(v, 4), s, "value " + v);
});

test("the steps are even in light, not in value: big jumps near black, small ones at the top", () => {
  const P = load().panelLight;
  const first = (c) => { for (let v = 0; v < 256; v++) if (P.code(v, 4) >= c) return v; return 256; };
  assert.ok(first(2) - first(1) > 3 * (first(15) - first(14)), "the step 1 to 2 is wider in value than 14 to 15");
  for (let v = 1; v < 256; v++) assert.ok(P.code(v, 4) >= P.code(v - 1, 4), "never darker for a higher value: " + v);
});

test("4 bits: brightness scales the light after the rounding, without losing steps", () => {
  const P = load().panelLight;
  for (const oe of [1, 3, 12]) {
    for (let v = 0; v < 256; v += 5) near(P.duty(v, 4, oe), P.duty(v, 4, 30) * oe / 30, "value " + v + " at " + oe + " clocks");
  }
  near(P.duty(255, 4, 30), 30 / 32, "full white lights 30 of 32 clocks");
});

test("8 bits at 1 OE clock: the four lowest bit planes do not keep their weights", () => {
  const P = load().panelLight;
  // window / 16, / 8, / 4, / 2 rounded: 0, 0, 0 and 1 clock instead of 1/16 .. 1/2
  assert.deepStrictEqual([0, 1, 2, 3, 4].map((p) => P.planeWindow(p, 4, 1)), [0, 0, 0, 1, 1]);
  assert.deepStrictEqual([0, 1, 2, 3].map((p) => P.planeWindow(p, 4, 30)), [2, 4, 8, 15]);
  // A code that uses only bit plane 0 is black at night, at day it lights.
  let v = 0; while (P.code(v, 8) !== 1) v++;
  assert.strictEqual(P.duty(v, 8, 1), 0);
  assert.ok(P.duty(v, 8, 30) > 0);
});

test("the screen shows full white at day at 4 bits as white and black as black, night much darker", () => {
  const P = load().panelLight;
  const day = P.table(4, 30, false), night = P.table(4, 1, false);
  near(day[255], 1, "day white"); near(day[0], 0, "black");
  // The table is a Float32Array: compare with the value rounded the same way.
  near(night[255], Math.fround(P.toSrgb(1 / 30)), "night white is 1/30 of the light");
  near(P.table(4, 1, true)[255], 1, "adapted eye: white at night shown as white");
  near(P.table(8, 30, true)[255], 1, "adapted eye at 8 bits");
  assert.ok(Math.abs(P.table(8, 30, false)[255] - P.toSrgb(0.84)) < 0.01, "8 bits: full white lights 0.84 of 4 bits");
  assert.ok(Math.abs(P.toSrgb(0.5) - 0.7354) < 1e-4, "sRGB of half the light");
  assert.ok(Math.abs(P.toSrgb(0.002) - 0.02584) < 1e-5, "sRGB in its linear part");
});

test("the matrix shows by default what the firmware would show: 8 bits (E235), 30 OE clocks (E232)", () => {
  const HMI = load();
  const m = new HMI.Matrix({ getContext: () => ({}) });
  assert.strictEqual(m.depthBits, 8);
  assert.strictEqual(m.oeClocks, 30);
  const mid = m.quantize(128 / 255);
  m.depthBits = 4;
  assert.notStrictEqual(m.quantize(128 / 255), mid, "the table follows the color depth");
  assert.strictEqual(m.quantize(54 / 255), 0, "at 4 bits the darkest values are black");
  near(m.quantize(1), 1);
  m.oeClocks = 1;
  assert.ok(m.quantize(1) < 0.3, "the table follows the brightness");
});

test("fade preview: white, orange and blue fade to black in 2 s, orange tips to red", () => {
  const HMI = load();
  const scene = new HMI.scenes.test();
  scene.view = "fades";
  const px = new Map();
  const m = { w: 64, h: 32, clear: () => px.clear(), set: (x, y, r, g, b) => px.set(x + "," + y, [r, g, b]) };
  const T = HMI.scenes.test;
  const fadeRow = (n) => 1 + n * 10 + 5;
  scene.draw(m, 0);
  assert.deepStrictEqual(px.get("0," + fadeRow(0)), [1, 1, 1], "white full before the fade");
  scene.draw(m, T.HOLD_MS + T.FADE_MS);
  assert.deepStrictEqual(px.get("0," + fadeRow(1)), [0, 0, 0], "black after 2 s");
  assert.strictEqual(T.FADE_MS, 2000);
  // Orange: somewhere in the fade green is already black on the panel while red still lights.
  const P = HMI.panelLight;
  let tipped = false;
  for (let t = T.HOLD_MS; t < T.HOLD_MS + T.FADE_MS; t += 20) {
    scene.draw(m, t);
    const [r, g] = px.get("0," + fadeRow(1));
    if (P.code(Math.round(r * 255), 4) > 0 && P.code(Math.round(g * 255), 4) === 0) tipped = true;
  }
  assert.ok(tipped, "orange turns red before black");
  scene.view = "image";
  scene.draw(m, 0);
  assert.deepStrictEqual(px.get("0,0"), [1, 0, 0], "the test image is still there");
});

let failed = 0;
for (const t of tests) {
  try { t.fn(); console.log("ok   " + t.name); }
  catch (e) { failed++; console.log("FAIL " + t.name + "\n     " + e.message); }
}
console.log(failed ? failed + " of " + tests.length + " failed" : "all " + tests.length + " passed");
process.exit(failed ? 1 : 0);
