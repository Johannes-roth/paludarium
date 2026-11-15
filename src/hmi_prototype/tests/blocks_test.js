// Tests of the zones, page templates and building blocks (step 4), on the
// computer without a browser:
//   node src/hmi_prototype/tests/blocks_test.js
// The matrix is replaced by a plain frame buffer, so no canvas is needed.
"use strict";

const fs = require("fs");
const path = require("path");
const vm = require("vm");
const assert = require("assert");

const root = path.join(__dirname, "..", "js");
const files = ["config.js", "clock.js", "fonts.js", "fonts/placeholder_3x5.js", "fonts/fixed_4x6.js", "fonts/fixed_5x7.js", "fonts/fixed_5x8.js", "fonts/fixed_6x10.js", "icons.js", "icons/set.js", "variants.js", "layout.js", "motion.js", "blocks.js",
  "structures/variant_a.js", "structures/variant_b.js", "structures/variant_c.js", "device_sim.js", "navigator.js", "prototype_scene.js"];

function load() {
  const sandbox = { console, performance: { now: () => 0 } };
  sandbox.window = sandbox;
  vm.createContext(sandbox);
  for (const f of files) vm.runInContext(fs.readFileSync(path.join(root, f), "utf8"), sandbox, { filename: f });
  return sandbox.HMI;
}

// 64 × 32 frame buffer with the methods drawView uses.
function buffer() {
  const px = new Float32Array(64 * 32 * 3);
  return {
    w: 64, h: 32, px,
    set(x, y, r, g, b) {
      if (x < 0 || y < 0 || x >= 64 || y >= 32) return;
      const i = (y * 64 + x) * 3; px[i] = r; px[i + 1] = g; px[i + 2] = b;
    },
    lit(x, y) { const i = (y * 64 + x) * 3; return px[i] + px[i + 1] + px[i + 2] > 0; },
    litRows() { const rows = new Set(); for (let y = 0; y < 32; y++) for (let x = 0; x < 64; x++) if (this.lit(x, y)) rows.add(y); return rows; },
  };
}

// Every page of structure A in the example state of the map.
function everyPage(HMI, o, fn) {
  const st = HMI.structures.a;
  const sim = HMI.DeviceSim.example(0);
  const nav = new HMI.Navigator(st, sim, 0);
  for (const rowId of Object.keys(st.rows)) {
    for (const page of st.rows[rowId].pages) {
      nav.openAt(rowId + "/" + page.id, 0);
      const m = buffer();
      const v = nav.view(0);
      v.paginationAlpha = 1;
      fn(rowId + "/" + page.id, HMI.scenes.prototype.drawView(m, v, sim, o, 0), m, v);
    }
  }
}

const tests = [];
const test = (name, fn) => tests.push({ name, fn });

test("every preset of the zone grid fills exactly 32 rows, the middle keeps rows", () => {
  const HMI = load();
  for (const p of HMI.variants.ZONE_PRESETS) {
    const z = HMI.layout.zones(p.value);
    const sum = ["bar", "top", "middle", "bottom"].reduce((s, k) => s + z[k].h, 0) + (z.pag.overlay ? 0 : z.pag.h);
    assert.strictEqual(sum, 32, p.label);
    assert.ok(z.middle.h >= 5, p.label + ": the middle holds a line of text");
  }
});

test("a zone grid that does not fit into 32 rows is refused", () => {
  const HMI = load();
  assert.strictEqual(HMI.variants.parseZones("10-20-10-1"), null);
  assert.strictEqual(HMI.variants.parseZones("0-14-9"), null);
  HMI.variants.set("zones", "10-20-10-1");
  assert.strictEqual(HMI.variants.get("zones"), "0-14-9-1", "the old value stays");
});

test("without a row of its own the pagination lies on the lowest row", () => {
  const HMI = load();
  const z = HMI.layout.zones("0-14-10-0");
  assert.strictEqual(z.pag.overlay, true);
  assert.strictEqual(z.pag.y, 31);
  assert.strictEqual(z.bottom.y + z.bottom.h, 32);
});

test("every template names blocks that exist, every page has a template", () => {
  const HMI = load();
  for (const [name, t] of Object.entries(HMI.layout.TEMPLATES)) {
    for (const zone of ["top", "middle", "bottom"]) assert.strictEqual(typeof HMI.blocks[t[zone]], "function", name + "." + zone);
  }
  for (const row of Object.values(HMI.structures.a.rows)) {
    for (const p of row.pages) assert.ok(HMI.layout.TEMPLATES[HMI.layout.templateOf(p)], p.id);
  }
});

test("every page draws in every variant of every switch", () => {
  const HMI = load();
  const base = HMI.variants.snapshot();
  const cases = [];
  for (const s of HMI.variants.SWITCHES) for (const opt of s.options || []) cases.push(Object.assign({}, base, { [s.id]: opt.value }));
  for (const p of HMI.variants.ZONE_PRESETS) cases.push(Object.assign({}, base, { zones: p.value }));
  cases.push(Object.assign({}, base, { zones: "0-14-10-0" }));
  for (const o of cases) {
    everyPage(HMI, o, (station, res, m) => {
      assert.ok(m.litRows().size > 0, station + " draws something with " + JSON.stringify(o));
    });
  }
});

test("starting values: only “Start maintenance” does not fit, its framed title needs two lines", () => {
  const HMI = load();
  const over = [];
  everyPage(HMI, HMI.variants.snapshot(), (station, res) => { if (Object.keys(res.overflow).length) over.push(station); });
  assert.strictEqual(JSON.stringify(over), JSON.stringify(["menu/start_maintenance"]));
});

test("a status bar shows the long titles that need two lines (open_questions, “Pixel font and labels”)", () => {
  const HMI = load();
  const o = Object.assign(HMI.variants.snapshot(), { zones: "8-9-9-1" });
  const over = [];
  everyPage(HMI, o, (station, res) => { if (res.overflow.top) over.push(station); });
  for (const s of ["menu/start_maintenance", "info/firmware", "test/circulation_pump"]) assert.ok(over.includes(s), s);
  assert.ok(!over.includes("carousel/temperature"));
});

test("blocks stay in their zones: nothing of a page is drawn in the status bar but the bar itself", () => {
  const HMI = load();
  const o = Object.assign(HMI.variants.snapshot(), { zones: "8-9-9-1", status_bar: "empty", maintenance: "dot", status_px: "off" });
  everyPage(HMI, o, (station, res, m) => {
    for (let y = 0; y < 8; y++) for (let x = 0; x < 63; x++) assert.ok(!m.lit(x, y), station + " lit at " + x + "," + y);
  });
});

test("large value: twice the height of the normal one", () => {
  const HMI = load();
  const rows = {};
  for (const value of ["normal", "large", "number"]) {
    const o = Object.assign(HMI.variants.snapshot(), { value, zones: "0-10-9-1" });
    everyPage(HMI, o, (station, res, m) => {
      if (station !== "carousel/temperature") return;
      rows[value] = [...m.litRows()].filter((y) => y >= 10 && y < 31).length;
    });
  }
  assert.strictEqual(rows.normal, 5);
  assert.strictEqual(rows.large, 10);
  assert.strictEqual(rows.number, 10, "the unit stands on the baseline of the number");
});

test("the large value fits every preset of the zone grid, also with the icon (user, 13.11.2026)", () => {
  const HMI = load();
  for (const p of HMI.variants.ZONE_PRESETS) {
    for (const extra of [{ value: "large" }, { value: "number", icon: "left" }, { value: "normal", icon: "left" }]) {
      const o = Object.assign(HMI.variants.snapshot(), { zones: p.value }, extra);
      everyPage(HMI, o, (station, res) => {
        if (!station.startsWith("carousel/temperature") && !station.startsWith("carousel/conductivity")) return;
        assert.deepStrictEqual(Object.keys(res.overflow), [], station + " " + p.label + " " + JSON.stringify(extra));
      });
    }
  }
  // Fully doubled with the icon, “412 uS/cm” is wider than 64 LEDs: shown, not hidden.
  const o = Object.assign(HMI.variants.snapshot(), { value: "large", icon: "left" });
  everyPage(HMI, o, (station, res) => { if (station === "carousel/conductivity") assert.ok(res.overflow.middle); });
});

test("a status page without buttons gives its value the bottom zone too, the zone grid names it", () => {
  const HMI = load();
  everyPage(HMI, HMI.variants.snapshot(), (station, res) => {
    if (station === "carousel/temperature") assert.strictEqual(res.blocks.bottom, "value (no buttons)");
    if (station === "carousel/alarm") assert.strictEqual(res.blocks.bottom, "buttons");
  });
});

test("countdown “both” fits a middle of 7 rows (Bar 6)", () => {
  const HMI = load();
  const o = Object.assign(HMI.variants.snapshot(), { zones: "6-9-9-1", countdown: "both" });
  everyPage(HMI, o, (station, res) => {
    if (station === "carousel/maintenance" || station === "carousel/action") assert.ok(!res.overflow.middle, station);
  });
});

test("the zone grid says why a zone overflows (user, 13.11.2026)", () => {
  const HMI = load();
  const why = {};
  everyPage(HMI, Object.assign(HMI.variants.snapshot(), { zones: "5-9-9-2" }), (station, res) => { why[station] = res.overflow.top; });
  assert.strictEqual(why["menu/start_maintenance"], "2 lines, room for 1");
  why.x = null;
  everyPage(HMI, HMI.variants.snapshot(), (station, res) => { if (station === "menu/start_maintenance") why.x = res.overflow.top; });
  assert.strictEqual(why.x, "no room for the focus mark", "No bar: both lines fit, the frame does not");
});

test("status bar “Where” names only the row, without a page count; inverted lights the whole bar", () => {
  const HMI = load();
  const o = Object.assign(HMI.variants.snapshot(), { zones: "6-9-9-1", status_bar: "where", maintenance: "dot", status_px: "off" });
  const bars = {};
  everyPage(HMI, o, (station, res, m) => {
    let s = ""; for (let y = 0; y < 6; y++) for (let x = 0; x < 63; x++) s += m.lit(x, y) ? "#" : ".";
    bars[station] = s;
  });
  assert.strictEqual(bars["menu/fog"], bars["menu/info"], "same bar on every page of a row");
  assert.notStrictEqual(bars["menu/fog"], bars["info/firmware"]);
  everyPage(HMI, Object.assign(o, { status_bar_look: "inverted" }), (station, res, m) => {
    if (station !== "menu/fog") return;
    assert.ok(m.lit(40, 0) && m.lit(40, 5), "the bar is lit over all 6 rows");
    assert.ok(!m.lit(3, 1), "the text is dark in it");
  });
});

test("pagination: the menu is a single dot, “Apart” moves it 3 LEDs away", () => {
  const HMI = load();
  const dots = {};
  for (const pag_menu of ["dot", "apart"]) {
    const o = Object.assign(HMI.variants.snapshot(), { pagination: "always", pag_menu, status_px: "off", maintenance: "dot" });
    everyPage(HMI, o, (station, res, m) => {
      if (station !== "carousel/temperature") return;
      dots[pag_menu] = []; for (let x = 0; x < 64; x++) if (m.lit(x, 31)) dots[pag_menu].push(x);
    });
  }
  const d = dots.dot, a = dots.apart;
  assert.strictEqual(d.length, 8, "8 pages, 8 single LEDs, no dash");
  for (let i = 1; i < d.length; i++) assert.strictEqual(d[i] - d[i - 1], 3);
  assert.strictEqual(a[a.length - 1] - a[a.length - 2], 6);
});

test("status color in the page: the temperature by its own state, pages without a state stay white", () => {
  const HMI = load();
  const o = Object.assign(HMI.variants.snapshot(), { status_color: "title" });
  const st = HMI.structures.a, sim = new HMI.DeviceSim(), nav = new HMI.Navigator(st, sim, 0);
  const colorAt = (station) => {
    nav.openAt(station, 0);
    const m = buffer();
    HMI.scenes.prototype.drawView(m, nav.view(0), sim, o, 0);
    for (let y = 0; y < 16; y++) for (let x = 0; x < 40; x++) if (m.lit(x, y)) { const i = (y * 64 + x) * 3; return [m.px[i], m.px[i + 1], m.px[i + 2]].map((q) => Math.round(q * 100) / 100).join(); }
    return null;
  };
  const green = colorAt("carousel/temperature");
  assert.ok(green.startsWith("0,"), "green: " + green);
  sim.setAlarm("warning");
  assert.ok(colorAt("carousel/temperature").startsWith("1,"), "yellow while “Temp. high”");
  assert.strictEqual(colorAt("carousel/conductivity"), green, "the warning is not about the conductivity");
  assert.strictEqual(colorAt("carousel/menu"), "0.85,0.85,0.85");
});

test("signs of a change of level point up and down, or left and right as before", () => {
  const HMI = load();
  const st = HMI.structures.a, sim = new HMI.DeviceSim(), nav = new HMI.Navigator(st, sim, 0);
  const rows = (o) => { nav.openAt("menu/back", 0); const m = buffer(); HMI.scenes.prototype.drawView(m, nav.view(0), sim, o, 0); return [m.lit(3, 3), m.lit(3, 4)]; };
  const base = Object.assign(HMI.variants.snapshot(), { zones: "0-14-9-1" });
  assert.deepStrictEqual(rows(Object.assign({}, base, { level_sign: "vertical" })), [true, false], "˄: the tip on row 1 of the glyph, open below");
  assert.deepStrictEqual(rows(Object.assign({}, base, { level_sign: "horizontal" })), [false, true], "‹: the middle column lit only on row 2, the tip");
});

test("decided marks keep their option, are not in the address, and “Show decided” restores them", () => {
  const HMI = load();
  const V = HMI.variants;
  V.set("focus", "underline");
  V.decide("focus", true);
  V.set("focus", "bright");
  assert.strictEqual(V.decidedValue("focus"), "underline");
  V.applyDecided();
  assert.strictEqual(V.get("focus"), "underline");
  V.decide("focus", false);
  assert.strictEqual(V.decidedValue("focus"), null);
  assert.strictEqual(V.decidedCount(), 0);
});

test("saved choices are restored, the timeout is a design value from 3 to 60 s", () => {
  const HMI = load();
  const V = HMI.variants;
  V.restore({ variants: { focus: "bright", timeout: "30", zones: "6-9-9-1", value: "nonsense" }, decided: { focus: "bright", nope: "x" } });
  assert.strictEqual(V.get("focus"), "bright");
  assert.strictEqual(V.get("timeout"), "30");
  assert.strictEqual(V.get("zones"), "6-9-9-1");
  assert.strictEqual(V.get("value"), "normal", "an unknown value keeps the starting value");
  assert.strictEqual(V.decidedValue("focus"), "bright");
  assert.strictEqual(V.decidedValue("nope"), null);
  V.set("timeout", 2);
  assert.strictEqual(V.get("timeout"), "30", "below 3 s is refused");
});

test("countdown bar: the share that is left, and it grows with +30 min", () => {
  const HMI = load();
  const sim = new HMI.DeviceSim();
  sim.command("start_maintenance", 0);
  let c = sim.countdown("maintenance", 10 * 60e3);
  assert.strictEqual(c.left, 20 * 60e3);
  assert.strictEqual(c.total, 30 * 60e3);
  sim.command("extend_maintenance", 10 * 60e3);
  c = sim.countdown("maintenance", 10 * 60e3);
  assert.strictEqual(c.total, 60 * 60e3);
  assert.strictEqual(sim.countdown("action", 0), null);
});

test("“‹ Destination” names the page that “Back” returns to", () => {
  const HMI = load();
  const sim = HMI.DeviceSim.example(0);
  const nav = new HMI.Navigator(HMI.structures.a, sim, 0);
  const expect = { "menu/back": "Menu", "info/back": "Info", "test/back": "Maintenance" };
  for (const [station, target] of Object.entries(expect)) {
    nav.openAt(station, 0);
    assert.strictEqual(nav.view(0).backTo, target, station);
  }
});

test("status pixels are drawn over the maintenance frame (E124)", () => {
  const HMI = load();
  const sim = HMI.DeviceSim.example(0); // with the leak alarm: red
  const nav = new HMI.Navigator(HMI.structures.a, sim, 0);
  nav.openAt("carousel/temperature", 0);
  const m = buffer();
  const o = Object.assign(HMI.variants.snapshot(), { maintenance: "frame", status_px: "corner" });
  HMI.scenes.prototype.drawView(m, nav.view(0), sim, o, 0);
  const i = (31 * 64 + 63) * 3;
  assert.ok(m.px[i] > 0.5 && m.px[i + 2] === 0, "the corner is red, not blue");
});

test("traffic light: red for an alarm, lockout and ATO error, yellow for a warning", () => {
  const HMI = load();
  const sim = new HMI.DeviceSim();
  assert.strictEqual(sim.trafficLight(), "green");
  sim.setAlarm("warning");
  assert.strictEqual(sim.trafficLight(), "yellow");
  sim.lockout = true;
  assert.strictEqual(sim.trafficLight(), "red");
  sim.setAlarm(""); sim.lockout = false; sim.setAlarm("leak");
  assert.strictEqual(sim.trafficLight(), "red");
});

// ---- feedback of 15.11.2026 --------------------------------------------------

// One page of structure A, drawn with the switches o on a fresh device.
function draw(HMI, o, station, prep, turns = 0) {
  const sim = new HMI.DeviceSim();
  const opt = Object.assign(HMI.variants.snapshot(), o);
  sim.alertOnValue = opt.alert_place === "value";
  if (prep) prep(sim);
  const nav = new HMI.Navigator(HMI.structures.a, sim, 0);
  nav.openAt(station, 0);
  let t = 0;
  for (let i = 0; i < turns; i++) nav.turn(1, t += 100);
  const m = buffer();
  const v = nav.view(t + 5000);
  const res = HMI.scenes.prototype.drawView(m, v, sim, opt, t + 5000);
  return { m, v, res, sim, nav };
}
const litCols = (m, y0, y1) => { const c = []; for (let x = 0; x < 64; x++) for (let y = y0; y < y1; y++) if (m.lit(x, y)) { c.push(x); break; } return c; };
const count = (m) => { let n = 0; for (let y = 0; y < 32; y++) for (let x = 0; x < 64; x++) if (m.lit(x, y)) n++; return n; };

test("switch “Value”: centered, the value has the same room on both sides", () => {
  const HMI = load();
  for (const o of [{}, { icon: "left" }, { value: "number", icon: "left" }]) {
    const l = litCols(draw(HMI, Object.assign({ value_align: "left" }, o), "carousel/temperature").m, 14, 31);
    const c = litCols(draw(HMI, Object.assign({ value_align: "center" }, o), "carousel/temperature").m, 14, 31);
    assert.strictEqual(l[0], 2, "left as before");
    assert.ok(Math.abs(c[0] - (63 - c[c.length - 1])) <= 1, JSON.stringify(o) + ": " + c[0] + " and " + (63 - c[c.length - 1]));
  }
});

test("switch “Chevrons”: at the edges only where a turn leads to a page, the page keeps 3 columns free", () => {
  const HMI = load();
  const edge = (m, x0) => { let n = 0; for (let x = x0; x < x0 + 3; x++) for (let y = 0; y < 31; y++) if (m.lit(x, y)) n++; return n; };
  const off = draw(HMI, {}, "carousel/conductivity").m;
  const mid = draw(HMI, { chevrons: "still" }, "carousel/conductivity");
  assert.strictEqual(edge(mid.m, 0), 5); assert.strictEqual(edge(mid.m, 61), 5);
  assert.strictEqual(mid.res.zones.top.x, 3); assert.strictEqual(mid.res.zones.top.w, 58);
  assert.strictEqual(mid.res.zones.pag.w, 64, "the pagination keeps the whole width");
  assert.strictEqual(litCols(off, 0, 14)[0], 2); assert.strictEqual(litCols(mid.m, 0, 12)[0], 5, "the title moved in");
  const first = draw(HMI, { chevrons: "still" }, "carousel/temperature").m;
  assert.strictEqual(edge(first, 0), 0, "none at the left end stop"); assert.strictEqual(edge(first, 61), 5);
  const last = draw(HMI, { chevrons: "still" }, "carousel/menu").m;
  assert.strictEqual(edge(last, 61), 0, "none at the right end stop");
});

test("chevrons with motion: after a turn the chevron of its direction lights up and moves, then rests", () => {
  const HMI = load();
  const sim = new HMI.DeviceSim(), nav = new HMI.Navigator(HMI.structures.a, sim, 0);
  nav.openAt("carousel/temperature", 0);
  nav.turn(1, 1000);
  const at = (t, mode) => { const m = buffer(); HMI.scenes.prototype.drawChrome(m, nav.view(t), sim, Object.assign(HMI.variants.snapshot(), { chevrons: mode }), t); return m; };
  const y = 15; // the middle of the page with the zones “No bar”
  const half = 1000 + HMI.blocks.CHEVRON_MS / 2;
  assert.ok(at(half, "motion").lit(62, y) && !at(half, "motion").lit(63, y), "pulled one LED along");
  assert.ok(at(half, "motion").px[(y * 64 + 62) * 3] > 0.8, "lit up");
  assert.ok(at(half, "still").lit(63, y), "“Still” never moves");
  const rest = at(1000 + HMI.blocks.CHEVRON_MS + 1, "motion");
  assert.ok(rest.lit(63, y) && rest.px[(y * 64 + 63) * 3] < 0.4, "back at rest");
  assert.ok(at(half, "motion").lit(0, y), "the other one stays");
});

test("switch “Buttons: Stacked”: one under the other, the list moves with the focus and says that there is more", () => {
  const HMI = load();
  const maint = (s) => s.command("start_maintenance", 0);
  const rowsOf = (m, y0) => { const r = new Set(); for (let y = y0; y < 31; y++) for (let x = 6; x < 50; x++) if (m.lit(x, y)) r.add(y); return r.size; };
  const row = draw(HMI, {}, "carousel/maintenance", maint);
  const st1 = draw(HMI, { buttons: "stack" }, "carousel/maintenance", maint);
  const z1 = st1.res.zones.bottom;
  assert.ok(st1.m.lit(z1.x + z1.w - 4, z1.y + z1.h - 2), "9 rows hold one button: more below");
  assert.strictEqual(JSON.stringify(st1.res.overflow), "{}", "nothing is cut off");
  const tall = draw(HMI, { buttons: "stack", zones: "0-7-18-1" }, "carousel/maintenance", maint);
  assert.ok(rowsOf(tall.m, 14) > rowsOf(row.m, 23), "two rows of text");
  // The third button with the focus: the list has moved, a sign at the top right.
  const third = draw(HMI, { buttons: "stack", zones: "0-7-18-1" }, "carousel/maintenance", maint, 3);
  assert.ok(third.v.buttons[2].focus);
  const z = third.res.zones.bottom;
  assert.ok(third.m.lit(z.x + z.w - 4, z.y + 1), "more above");
  assert.ok(!tall.m.lit(z.x + z.w - 4, z.y + 1) && tall.m.lit(z.x + z.w - 4, z.y + z.h - 2), "more below");
  // The focus “Bright” needs no frame: all three fit into 21 rows, no sign.
  const all = draw(HMI, { buttons: "stack", zones: "0-5-21-1", focus: "bright" }, "carousel/maintenance", maint);
  const za = all.res.zones.bottom;
  assert.ok(!all.m.lit(za.x + za.w - 4, za.y + za.h - 2) && !all.m.lit(za.x + za.w - 4, za.y + 1));
});

test("switch “What can be pressed”: every look marks buttons and pressed titles without the focus, never a text or a button that is done", () => {
  const HMI = load();
  const leak = (s) => s.setAlarm("leak", 0);
  const plain = count(draw(HMI, {}, "carousel/alarm", leak).m);
  for (const look of ["box", "brackets", "dotted"]) {
    assert.ok(count(draw(HMI, { press_look: look }, "carousel/alarm", leak).m) > plain, look + " on buttons");
    // A status page has nothing to press: it looks the same.
    assert.strictEqual(count(draw(HMI, { press_look: look }, "carousel/temperature").m), count(draw(HMI, {}, "carousel/temperature").m), look);
    // After “Seen” the button is done: only “Stop fogger” keeps the look.
    const acked = (s) => { s.setAlarm("warning", 0); s.command("acknowledge", 0); };
    assert.strictEqual(count(draw(HMI, { press_look: look }, "carousel/alarm", acked).m), count(draw(HMI, {}, "carousel/alarm", acked).m), look + " on a done button");
  }
  // Color: the buttons are no longer gray, the title of the alarm stays white.
  const c = draw(HMI, { press_look: "color" }, "carousel/alarm", leak).m;
  let blue = 0, white = 0;
  for (let y = 0; y < 31; y++) for (let x = 0; x < 64; x++) { const i = (y * 64 + x) * 3; if (c.px[i + 2] > c.px[i] * 2 && c.px[i + 2] > 0.2) blue++; if (y < 14 && c.px[i] > 0.8) white++; }
  assert.ok(blue > 20 && white > 20);
  // The focus “Line” on a box lights only the line, not the box.
  const maint = (s) => s.command("start_maintenance", 0);
  const b = draw(HMI, { press_look: "box", focus: "underline" }, "carousel/maintenance", maint, 1).m;
  const zb = HMI.layout.zones("0-14-9-1").bottom;
  assert.ok(b.px[(zb.y * 64 + 4) * 3] < 0.4 && b.px[((zb.y + 8) * 64 + 4) * 3] > 0.8, "top edge dim, line lit");
});

test("switch “Warning about a value: On the value page”: the title stays, an arrow or the words after the value", () => {
  const HMI = load();
  const warn = (s) => s.setAlarm("warning", 0);
  const yellow = (m) => { let n = 0; for (let y = 0; y < 31; y++) for (let x = 0; x < 64; x++) { const i = (y * 64 + x) * 3; if (m.px[i] > 0.9 && m.px[i + 1] > 0.6 && m.px[i + 2] === 0) n++; } return n; };
  const own = draw(HMI, {}, "carousel/temperature", warn);
  assert.strictEqual(yellow(own.m), 0, "own page: the status page shows nothing of it");
  const arrow = draw(HMI, { alert_place: "value" }, "carousel/temperature", warn);
  assert.strictEqual(arrow.v.title, "Temperature");
  assert.strictEqual(yellow(arrow.m), 9, "the arrow");
  assert.strictEqual(arrow.res.blocks.bottom, "buttons", "“Seen” has the bottom zone");
  assert.strictEqual(JSON.stringify(arrow.res.overflow), "{}");
  const words = draw(HMI, { alert_place: "value", alert_mark: "text" }, "carousel/temperature", warn);
  assert.ok(yellow(words.m) > 30);
  assert.strictEqual(JSON.stringify(words.res.overflow), "{}", "the unit is left out where the line is full");
  // An arrow down for a value that is too low.
  const low = draw(HMI, { alert_place: "value" }, "carousel/temperature", (s) => { s.setAlarm("warning", 0); s.alarm.dir = "low"; });
  assert.notDeepStrictEqual(Array.from(low.m.px), Array.from(arrow.m.px));
  assert.strictEqual(yellow(low.m), yellow(arrow.m));
});

let failed = 0;
for (const { name, fn } of tests) {
  try { fn(); console.log("ok   " + name); }
  catch (e) { failed++; console.log("FAIL " + name + "\n     " + e.message); }
}
console.log(failed ? failed + " of " + tests.length + " failed" : "all " + tests.length + " passed");
process.exit(failed ? 1 : 0);
