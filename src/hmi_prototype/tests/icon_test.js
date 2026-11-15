// Tests of the icons and the icon editor's data (step 7b), on the computer
// without a browser:
//   node src/hmi_prototype/tests/icon_test.js
// The painting with the mouse needs the browser and is not tested here.
"use strict";

const fs = require("fs");
const path = require("path");
const vm = require("vm");
const assert = require("assert");

const root = path.join(__dirname, "..", "js");
const files = ["config.js", "clock.js", "fonts.js", "fonts/placeholder_3x5.js", "fonts/fixed_4x6.js", "fonts/fixed_5x7.js", "fonts/fixed_5x8.js", "fonts/fixed_6x10.js", "icons.js", "icons/set.js", "variants.js", "layout.js", "motion.js", "blocks.js",
  "structures/variant_a.js", "structures/variant_b.js", "structures/variant_c.js", "device_sim.js", "navigator.js", "prototype_scene.js", "icon_editor.js"];

// A browser store in memory, so that keeping and restoring can be tested.
function memoryStore(start = {}) {
  const store = Object.assign({}, start);
  return {
    store,
    getItem: (k) => (k in store ? store[k] : null),
    setItem: (k, v) => { store[k] = String(v); },
    removeItem: (k) => { delete store[k]; },
  };
}

function load(localStorage) {
  const sandbox = { console, performance: { now: () => 0 }, localStorage: localStorage || memoryStore() };
  sandbox.window = sandbox;
  vm.createContext(sandbox);
  for (const f of files) vm.runInContext(fs.readFileSync(path.join(root, f), "utf8"), sandbox, { filename: f });
  return sandbox.HMI;
}

function buffer() {
  const px = new Float32Array(64 * 32 * 3);
  return {
    w: 64, h: 32, px,
    clear() { px.fill(0); },
    set(x, y, r, g, b) {
      if (x < 0 || y < 0 || x >= 64 || y >= 32) return;
      const i = (y * 64 + x) * 3; px[i] = r; px[i + 1] = g; px[i + 2] = b;
    },
    lit(x, y) { const i = (y * 64 + x) * 3; return px[i] + px[i + 1] + px[i + 2] > 0; },
  };
}

// Values from the sandbox are arrays of another realm: compared as JSON.
const eq = (a, b, m) => assert.deepStrictEqual(JSON.parse(JSON.stringify(a)), JSON.parse(JSON.stringify(b)), m);

// The page of a structure as the navigator shows it, in the example state of the map.
function view(HMI, at, sim) {
  sim = sim || HMI.DeviceSim.example(0);
  const nav = new HMI.Navigator(HMI.structures.a, sim, 0);
  nav.openAt(at, 0);
  return { v: nav.view(0), sim };
}

const tests = [];
const test = (name, fn) => tests.push({ name, fn });

test("the set of the repo: every size of every icon has rows of one width", () => {
  const HMI = load();
  const ids = HMI.icons.all().map((i) => i.id);
  assert.ok(ids.length >= 6);
  assert.strictEqual(new Set(ids).size, ids.length, "ids unique");
  for (const i of HMI.icons.all()) {
    for (const [key, b] of Object.entries(i.sizes)) {
      assert.strictEqual(key, b.w + "x" + b.h, i.id);
      for (const r of b.rows) assert.ok(r.length === b.w && /^[#.]+$/.test(r), i.id + " " + key);
      assert.ok(b.rows.some((r) => r.includes("#")), i.id + " " + key + " is not empty");
    }
  }
  assert.strictEqual(HMI.icons.edited, false);
});

test("every icon a page names is in the set", () => {
  const HMI = load();
  for (const key of Object.keys(HMI.structures)) {
    for (const row of Object.values(HMI.structures[key].rows)) {
      for (const p of row.pages) {
        if (!p.icon) continue;
        const names = typeof p.icon === "object" ? Object.values(p.icon) : [p.icon];
        for (const n of names) assert.ok(HMI.icons.get(n), key + " " + p.id + ": " + n);
      }
    }
  }
});

test("the page of a running action takes the icon of that action, without one none", () => {
  const HMI = load();
  const { v, sim } = view(HMI, "carousel/action");
  assert.strictEqual(sim.action.id, "fog");
  assert.strictEqual(v.icon, "fog_cloud");
  sim.action.id = "refill";
  assert.strictEqual(view(HMI, "carousel/action", sim).v.icon, "drop");
  assert.strictEqual(view(HMI, "carousel/temperature").v.icon, "thermometer");
  assert.strictEqual(view(HMI, "menu/fog").v.icon, null);
});

test("pick: the largest size that fits, else the smallest", () => {
  const HMI = load();
  assert.strictEqual(HMI.icons.pick("thermometer", 7).h, 7);
  assert.strictEqual(HMI.icons.pick("thermometer", 9).h, 7);
  assert.strictEqual(HMI.icons.pick("thermometer", 10).h, 10);
  assert.strictEqual(HMI.icons.pick("thermometer", 4).h, 7, "nothing fits: the smallest, it overflows");
  assert.strictEqual(HMI.icons.pick("nothing", 7), null);
});

test("the set file is written exactly as the editor saves it, and reads back", () => {
  const HMI = load();
  const file = fs.readFileSync(path.join(root, "icons", "set.js"), "utf8");
  assert.strictEqual(HMI.icons.toFile(), file, "js/icons/set.js is in the format of “Save icons as file”");
  const specs = HMI.icons.parseFile(file);
  eq(specs.map((s) => s.id), HMI.icons.all().map((i) => i.id));
  eq(specs[0].sizes["5x7"].split("|"), HMI.icons.get(specs[0].id).sizes["5x7"].rows);
  assert.throws(() => HMI.icons.parseFile("HMI.fonts.add({})"), /not an icon file/);
});

test("editing: a change marks the set as drawn here, “Back to the set of the repo” undoes it", () => {
  const HMI = load();
  const before = HMI.icons.get("drop").sizes["5x7"].rows.join("|");
  HMI.icons.setRows("drop", "5x7", ["#####", "#####", "#####", "#####", "#####", "#####", "#####"]);
  assert.strictEqual(HMI.icons.edited, true);
  assert.strictEqual(HMI.icons.get("drop").sizes["5x7"].rows[0], "#####");
  HMI.icons.create("leaf", "Leaf");
  assert.ok(HMI.icons.get("leaf").sizes["7x7"]);
  HMI.icons.backToRepo();
  assert.strictEqual(HMI.icons.edited, false);
  assert.strictEqual(HMI.icons.get("drop").sizes["5x7"].rows.join("|"), before);
  assert.strictEqual(HMI.icons.get("leaf"), null);
});

test("a new size starts from the nearest one, scaled; the last size is not removed", () => {
  const HMI = load();
  const key = HMI.icons.addSize("drop", 10, 14);
  assert.strictEqual(key, "10x14");
  const b = HMI.icons.get("drop").sizes[key];
  const small = HMI.icons.get("drop").sizes["5x7"];
  assert.strictEqual(b.rows.length, 14);
  assert.strictEqual(b.rows[0].length, 10);
  for (let r = 0; r < 14; r++) for (let c = 0; c < 10; c++) {
    assert.strictEqual(b.rows[r][c], small.rows[Math.floor(r / 2)][Math.floor(c / 2)], "pixel " + c + "," + r);
  }
  HMI.icons.removeSize("drop", "10x14");
  HMI.icons.removeSize("drop", "5x7");
  eq(Object.keys(HMI.icons.get("drop").sizes), ["5x7"], "one size stays");
});

test("on the status page the icon replaces the placeholder box, a page without icon keeps the box", () => {
  const HMI = load();
  const o = Object.assign(HMI.variants.snapshot(), { icon: "left" });
  const { v, sim } = view(HMI, "carousel/temperature");
  const m = buffer();
  HMI.scenes.prototype.drawView(m, v, sim, o, 0);
  // The 5 × 7 thermometer from x = 2: its top pixel in the middle column,
  // the corner of a box would be lit at x = 2 on the same row.
  const b = HMI.icons.pick("thermometer", 7);
  const top = [...Array(32).keys()].find((y) => y >= 14 && m.lit(4, y)); // below the title
  assert.ok(top !== undefined, "the thermometer is drawn");
  assert.ok(!m.lit(2, top), "no box corner");
  assert.strictEqual(b.rows[0], "..#..");
  // Without an icon of its own: the placeholder box with the letter.
  const w = view(HMI, "carousel/temperature");
  w.v.icon = null;
  const m2 = buffer();
  HMI.scenes.prototype.drawView(m2, w.v, w.sim, o, 0);
  const top2 = [...Array(32).keys()].find((y) => y >= 14 && m2.lit(2, y));
  assert.ok(m2.lit(2, top2) && m2.lit(8, top2), "the box: its top edge 7 LEDs wide");
});

// The editor without a page: refresh() stops early without its column.
function editor(HMI, st) { return new HMI.IconEditor(Object.assign({ icon: "thermometer", size: "6x10" }, st), () => {}); }
const blank = (w, h) => Array(h).fill(".".repeat(w));

test("undo after “Remove size” does not write the old rows into another size", () => {
  const HMI = load();
  const ed = editor(HMI);
  const small = HMI.icons.get("thermometer").sizes["5x7"].rows.slice();
  ed.edit(() => blank(6, 10)); // “Clear”
  assert.strictEqual(ed.undo.length, 1);
  HMI.icons.removeSize("thermometer", "6x10");
  assert.strictEqual(ed.st.size, "5x7", "the editor goes on with the size that is left");
  assert.strictEqual(ed.undo.length, 0, "the steps back of the removed size are gone");
  ed.back();
  eq(HMI.icons.get("thermometer").sizes["5x7"].rows, small, "5x7 unchanged");
  eq(Object.keys(HMI.icons.get("thermometer").sizes), ["5x7"]);
});

test("undo after “Delete icon” does not write the rows of the deleted icon into another one", () => {
  const HMI = load();
  const ed = editor(HMI, { icon: "wrench", size: "7x7" });
  const before = JSON.stringify(HMI.icons.get("thermometer").sizes);
  ed.edit((rows) => rows.map((r) => r.replace(/\./g, "#")));
  HMI.icons.remove("wrench");
  assert.notStrictEqual(ed.st.icon, "wrench");
  ed.back();
  assert.strictEqual(JSON.stringify(HMI.icons.get("thermometer").sizes), before, "the thermometer is unchanged");
});

test("undo goes back only into the icon and size it was taken from", () => {
  const HMI = load();
  const ed = editor(HMI);
  const rows = HMI.icons.get("thermometer").sizes["6x10"].rows.slice();
  ed.edit(() => blank(6, 10));
  ed.back();
  eq(HMI.icons.get("thermometer").sizes["6x10"].rows, rows, "one step back gives the rows before");
  // A step whose size is gone is dropped, not written elsewhere.
  ed.undo.push({ id: "thermometer", key: "9x9", rows: blank(9, 9) });
  ed.back();
  assert.ok(!HMI.icons.get("thermometer").sizes["9x9"]);
});

test("setRows refuses rows that do not match the size of the key", () => {
  const HMI = load();
  const before = JSON.stringify(HMI.icons.get("thermometer").sizes);
  assert.strictEqual(HMI.icons.setRows("thermometer", "5x7", blank(6, 10)), false);
  assert.strictEqual(HMI.icons.setRows("thermometer", "5x7", blank(5, 6)), false);
  assert.strictEqual(JSON.stringify(HMI.icons.get("thermometer").sizes), before);
  assert.strictEqual(HMI.icons.setRows("thermometer", "5x7", blank(5, 7)), true);
});

test("a new icon whose name gives an existing id gets an id of its own", () => {
  const HMI = load();
  assert.strictEqual(HMI.icons.freeId("Drop"), "drop_2");
  assert.strictEqual(HMI.icons.freeId("Leaf"), "leaf");
  assert.strictEqual(HMI.icons.freeId("Ü"), "icon");
  HMI.icons.create("icon", "Ü");
  assert.strictEqual(HMI.icons.freeId("Ö"), "icon_2");
});

test("the icon is drawn gray and centered in the box of the value", () => {
  const HMI = load();
  // An icon of 3 rows only, in the box of the normal value (at least 7 rows).
  HMI.icons.create("dot3", "Dot", 3, 3);
  HMI.icons.setRows("dot3", "3x3", ["###", "###", "###"]);
  const o = Object.assign(HMI.variants.snapshot(), { icon: "left" });
  const { v, sim } = view(HMI, "carousel/temperature");
  v.icon = "dot3";
  const m = buffer();
  HMI.scenes.prototype.drawView(m, v, sim, o, 0);
  const rows = [...Array(32).keys()].filter((y) => y >= 10 && m.lit(3, y));
  assert.strictEqual(rows.length, 3, "the icon is drawn: " + rows);
  const i = (rows[0] * 64 + 3) * 3;
  eq([...m.px.slice(i, i + 3)].map((c) => +c.toFixed(2)), [0.4, 0.4, 0.4], "gray");
  // The same page with the placeholder box shows where the box is.
  const w = view(HMI, "carousel/temperature");
  w.v.icon = null;
  const m2 = buffer();
  HMI.scenes.prototype.drawView(m2, w.v, w.sim, o, 0);
  const box = [...Array(32).keys()].filter((y) => y >= 10 && m2.lit(2, y));
  const size = box.length;
  assert.ok(size >= 7, "box " + size + " rows");
  assert.strictEqual(rows[0], box[0] + Math.floor((size - 3) / 2), "centered in the box");
});

test("restore: the set kept in the browser comes back, a broken one leaves the repo set", () => {
  const repoLabel = load().icons.get("drop").label;
  const store = memoryStore();
  const H1 = load(store);
  H1.icons.rename("drop", "Water drop");
  const H2 = load(memoryStore(store.store));
  assert.strictEqual(H2.icons.get("drop").label, repoLabel, "before restore: the set of the repo");
  H2.icons.restore();
  assert.strictEqual(H2.icons.get("drop").label, "Water drop");
  assert.ok(H2.icons.edited);
  assert.strictEqual(H2.icons.all().length, H1.icons.all().length);
  const H3 = load(memoryStore({ hmi_prototype_icons: "{broken" }));
  H3.icons.restore();
  assert.ok(!H3.icons.edited);
  assert.strictEqual(H3.icons.get("drop").label, repoLabel);
});

test("an icon file: a broken one and one with an id twice are refused, the set stays", () => {
  const HMI = load();
  const n = HMI.icons.all().length;
  assert.throws(() => HMI.icons.parseFile("// nothing"), /not an icon file/);
  assert.throws(() => HMI.icons.parseFile("HMI.icons.add({\n  id: ,\n});"), /could not be read/);
  const file = HMI.icons.toFile();
  const one = file.slice(file.indexOf("HMI.icons.add({"), file.indexOf("});") + 3);
  assert.throws(() => HMI.icons.load(HMI.icons.parseFile(one + "\n" + one)), /two icons have the id/);
  assert.strictEqual(HMI.icons.all().length, n);
  assert.ok(!HMI.icons.edited);
});

test("the preview “Status” shows the size being drawn in every font and value", () => {
  const HMI = load();
  for (const font of HMI.fonts.all().map((f) => f.id)) {
    for (const value of ["normal", "large", "number"]) {
      HMI.variants.set("font", font);
      HMI.variants.set("value", value);
      for (const icon of HMI.icons.all()) {
        for (const b of HMI.icons.bitmaps(icon)) {
          const key = b.w + "x" + b.h;
          const ed = editor(HMI, { icon: icon.id, size: key, preview: "status" });
          const m = buffer();
          ed.draw(m, 0);
          // Rows with lit gray pixels in the columns of the icon, from x = 2.
          const rows = new Set();
          for (let y = 9; y < 32; y++) for (let x = 2; x < 2 + b.w; x++) {
            const i = (y * 64 + x) * 3;
            if (Math.abs(m.px[i] - 0.4) < 0.01 && Math.abs(m.px[i + 1] - 0.4) < 0.01) rows.add(y);
          }
          const want = b.rows.filter((r) => r.includes("#")).length;
          assert.strictEqual(rows.size, want, font + ", " + value + ": " + icon.id + " " + key + " shows " + rows.size + " lit rows, drawn has " + want);
        }
      }
    }
  }
});

test("“Back to the set of the repo” also forgets the set kept in the browser", () => {
  const store = memoryStore();
  const HMI = load(store);
  HMI.icons.rename("drop", "Water drop");
  assert.ok(store.store.hmi_prototype_icons);
  HMI.icons.backToRepo();
  assert.ok(!("hmi_prototype_icons" in store.store));
  const H2 = load(memoryStore(store.store));
  H2.icons.restore();
  assert.ok(!H2.icons.edited, "after a reload the repo set");
});

let failed = 0;
for (const t of tests) {
  try { t.fn(); console.log("ok   " + t.name); }
  catch (e) { failed++; console.log("FAIL " + t.name + "\n     " + e.message); }
}
console.log(failed ? failed + " of " + tests.length + " failed" : "all " + tests.length + " passed");
process.exit(failed ? 1 : 0);
