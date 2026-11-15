// Tests of the fonts and the type tester (step 7a), on the computer without a
// browser:
//   node src/hmi_prototype/tests/type_test.js
// Loading a TTF font needs the browser (font_loader.js) and is not tested here.
"use strict";

const fs = require("fs");
const path = require("path");
const vm = require("vm");
const assert = require("assert");

const root = path.join(__dirname, "..", "js");
const FONTS = ["fonts/placeholder_3x5.js", "fonts/fixed_4x6.js", "fonts/fixed_5x7.js", "fonts/fixed_5x8.js", "fonts/fixed_6x10.js"];
const files = ["config.js", "clock.js", "fonts.js", ...FONTS, "interface_texts.js", "icons.js", "icons/set.js", "variants.js", "layout.js", "motion.js", "blocks.js",
  "structures/variant_a.js", "structures/variant_b.js", "structures/variant_c.js", "device_sim.js", "navigator.js", "prototype_scene.js", "type_scene.js"];

function load() {
  const sandbox = { console, performance: { now: () => 0 } };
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
    at(x, y) { const i = (y * 64 + x) * 3; return [px[i], px[i + 1], px[i + 2]]; },
  };
}

// A small BDF font: “A” 3 wide over 4 rows with DWIDTH 4, “g” with a
// descender, a character outside the kept ones, ascent 4, descent 1.
const BDF = `STARTFONT 2.1
FONT -Test-Tiny-Medium-R-Normal--5-50-75-75-C-40-ISO10646-1
SIZE 5 75 75
FONTBOUNDINGBOX 4 5 0 -1
STARTPROPERTIES 3
FAMILY_NAME "Tiny"
FONT_ASCENT 4
FONT_DESCENT 1
ENDPROPERTIES
CHARS 3
STARTCHAR A
ENCODING 65
SWIDTH 640 0
DWIDTH 4 0
BBX 3 4 0 0
BITMAP
40
A0
E0
A0
ENDCHAR
STARTCHAR g
ENCODING 103
DWIDTH 4 0
BBX 3 3 0 -1
BITMAP
60
A0
C0
ENDCHAR
STARTCHAR snowman
ENCODING 9731
DWIDTH 4 0
BBX 3 3 0 0
BITMAP
E0
E0
E0
ENDCHAR
ENDFONT
`;

// Values from the sandbox are arrays of another realm: compared as JSON.
const eq = (a, b, m) => assert.deepStrictEqual(JSON.parse(JSON.stringify(a)), JSON.parse(JSON.stringify(b)), m);

const tests = [];
const test = (name, fn) => tests.push({ name, fn });

test("every font file: each character as wide as its step and as high as the font", () => {
  const HMI = load();
  eq(HMI.fonts.all().map((f) => f.id), ["placeholder", "fixed_4x6", "fixed_5x7", "fixed_5x8", "fixed_6x10"]);
  for (const f of HMI.fonts.all()) {
    for (const [ch, g] of Object.entries(f.glyphs)) {
      assert.strictEqual(g.rows.length, f.height, f.id + " “" + ch + "” rows");
      for (const r of g.rows) {
        assert.strictEqual(r.length, g.w, f.id + " “" + ch + "” width");
        assert.ok(/^[#.]+$/.test(r), f.id + " “" + ch + "” only # and .");
      }
    }
    assert.ok(f.ascent > 0 && f.ascent <= f.height, f.id + " ascent");
  }
});

test("the switch “Font” names every font file, and the font files are in index.html", () => {
  const HMI = load();
  const sw = HMI.variants.SWITCHES.find((s) => s.id === "font");
  const ids = sw.options.map((o) => o.value).filter((v) => v !== "tester");
  eq(ids, HMI.fonts.all().map((f) => f.id));
  const html = fs.readFileSync(path.join(__dirname, "..", "index.html"), "utf8");
  for (const f of FONTS) assert.ok(html.includes("src=\"js/" + f + "\""), f + " in index.html");
});

test("the placeholder measures as before: 4 LEDs per character, small letters as capitals", () => {
  const HMI = load();
  const f = HMI.fonts.get("placeholder");
  assert.strictEqual(f.textWidth("MENU"), 15);
  assert.strictEqual(f.textWidth(""), 0);
  assert.strictEqual(f.lineHeight, 6);
  assert.strictEqual(f.advance("A", 2), 7, "doubled: 6 LEDs and one gap");
  assert.ok(f.has("m"));
  eq(f.glyph("m").rows, f.glyph("M").rows);
  eq(f.wrap("Start maintenance", 60), ["Start", "maintenance"], "67 LEDs, room for 60")
});

test("wrap breaks at spaces by pixels, a word longer than the line stays whole", () => {
  const HMI = load();
  const f = HMI.fonts.get("fixed_5x7"); // 5 LEDs per character
  eq(f.wrap("Start maintenance", 60), ["Start", "maintenance"]);
  eq(f.wrap("Seen", 60), ["Seen"]);
  eq(f.wrap("Alarm/Warning", 60), ["Alarm/Warning"], "no space to break at");
  assert.strictEqual(f.textWidth("Alarm/Warning"), 13 * 5 - 1);
  assert.strictEqual(f.perLine(60), 12);
  assert.strictEqual(HMI.fonts.get("fixed_6x10").perLine(60), 10);
});

test("a missing character is drawn as a box and named", () => {
  const HMI = load();
  const f = HMI.fonts.get("fixed_5x7");
  eq(f.missing("Snow ☃ ok ☃"), ["☃"]);
  assert.ok(f.glyph("☃").missing);
  assert.strictEqual(f.textWidth("☃"), f.textWidth("M"));
});

test("every interface text and every page has all its characters in every font", () => {
  const HMI = load();
  const texts = HMI.interfaceTexts.map((t) => t.text).concat(HMI.scenes.type.pageTexts().map((t) => t.text));
  for (const f of HMI.fonts.all()) {
    const miss = new Set();
    for (const t of texts) for (const ch of f.missing(t)) miss.add(ch);
    assert.strictEqual([...miss].join(" "), "", f.id + " lacks");
  }
});

test("BDF: the pixels sit on the baseline, the descender below it, other characters are left out", () => {
  const HMI = load();
  const spec = HMI.fonts.parseBdf(BDF);
  assert.strictEqual(spec.height, 5);
  assert.strictEqual(spec.ascent, 4);
  assert.strictEqual(spec.label, "Tiny");
  eq(spec.glyphs.A.split("|"), [".#..", "#.#.", "###.", "#.#.", "...."]);
  eq(spec.glyphs.g.split("|"), ["....", "....", ".##.", "#.#.", "##.."]);
  assert.ok(!("☃" in spec.glyphs), "U+2603 is not kept");
  assert.strictEqual(spec.gap, 1);
  assert.strictEqual(spec.lineGap, 1, "the capital touches the top of the cell");
  assert.throws(() => HMI.fonts.parseBdf("hello"), /not a BDF file/);
});

test("the X11 fonts give the counts of open_questions: 5x7 has capitals 4 × 6, 6x10 capitals 5 × 7", () => {
  const HMI = load();
  assert.ok(/capitals 4 × 6/.test(HMI.scenes.type.info(HMI.fonts.get("fixed_5x7"), 60)));
  assert.ok(/capitals 5 × 7/.test(HMI.scenes.type.info(HMI.fonts.get("fixed_6x10"), 60)));
  assert.ok(/^12 per line/.test(HMI.scenes.type.info(HMI.fonts.get("fixed_5x7"), 60)));
});

test("a font saved as a font file reads back the same, without the mark of a loaded font", () => {
  const HMI = load();
  const spec = HMI.fonts.parseBdf(BDF, { id: "loaded_tiny" });
  spec.uploaded = true;
  const f = HMI.fonts.add(spec);
  const file = HMI.fonts.toFile(f);
  assert.ok(/^HMI\.fonts\.add\(\{$/m.test(file));
  const back = HMI.fonts.parseFile(file);
  assert.strictEqual(back.id, "tiny");
  eq(back.glyphs, spec.glyphs);
  assert.strictEqual(back.height, 5);
  assert.strictEqual(back.ascent, 4);
  // A font file in js/fonts/ reads back too, e.g. 6x10 with its quotes and backslash.
  const real = HMI.fonts.parseFile(fs.readFileSync(path.join(root, "fonts", "fixed_6x10.js"), "utf8"));
  eq(Object.keys(real.glyphs).length, Object.keys(HMI.fonts.get("fixed_6x10").glyphs).length);
  assert.throws(() => HMI.fonts.parseFile("var x = 1;"), /not a font file/);
});

test("interface_texts.js is up to date with the glossary (else: node src/hmi_prototype/make_texts.js)", () => {
  const make = require(path.join(__dirname, "..", "make_texts.js"));
  assert.strictEqual(fs.readFileSync(make.OUT, "utf8"), make.build());
  const HMI = load();
  const seen = HMI.interfaceTexts.find((t) => t.text === "Seen");
  assert.ok(seen && !seen.rejected);
  assert.ok(HMI.interfaceTexts.find((t) => t.text === "Cancel").rejected);
  assert.ok(HMI.interfaceTexts.find((t) => t.text === "Waking Up").foreign);
});

test("type tester: a text too long for one line breaks, its second line gets the red mark", () => {
  const HMI = load();
  const sc = new HMI.scenes.type();
  sc.st.source = "own";
  sc.st.own = "Seen\nStart maintenance";
  sc.st.font = "fixed_5x7";
  sc.st.i = 0;
  const m = buffer();
  sc.draw(m);
  eq(m.at(0, 2 + 8), [0, 0, 0], "one line: no mark");
  sc.turn(1);
  assert.strictEqual(sc.st.i, 1);
  sc.turn(1);
  assert.strictEqual(sc.st.i, 1, "end stop");
  sc.draw(m);
  const y2 = 2 + HMI.fonts.get("fixed_5x7").lineHeight;
  eq(m.at(0, y2), [1, 0, 0], "second line marked red");
  const r = HMI.scenes.type.measure(HMI.fonts.get("fixed_5x7"), "Start maintenance", 60);
  assert.ok(r.long);
  eq(r.lines, ["Start", "maintenance"]);
  assert.ok(/text 2 of 2 · Fixed 5x7 · 84 px, room for 60 · 2 lines/.test(sc.status()));
});

test("type tester: a press goes to the next font that is compared", () => {
  const HMI = load();
  const sc = new HMI.scenes.type();
  sc.st.compare = ["fixed_5x7", "fixed_6x10"];
  sc.st.font = "fixed_5x7";
  sc.press();
  assert.strictEqual(sc.st.font, "fixed_6x10");
  assert.strictEqual(HMI.fonts.tester, "fixed_6x10", "the switch “Font: Tester” follows");
  sc.press();
  assert.strictEqual(sc.st.font, "fixed_5x7");
});

test("switch “Font”: every font draws every page, “Tester” without a font is the placeholder", () => {
  const HMI = load();
  assert.strictEqual(HMI.fonts.forSwitch("tester").id, HMI.fonts.tester ? HMI.fonts.tester : "placeholder");
  HMI.fonts.setTester(null);
  assert.strictEqual(HMI.fonts.forSwitch("tester").id, "placeholder");
  assert.strictEqual(HMI.fonts.forSwitch("gone").id, "placeholder");
  const st = HMI.structures.a;
  const longer = {};
  for (const id of HMI.fonts.all().map((f) => f.id)) {
    const o = Object.assign(HMI.variants.snapshot(), { font: id });
    const sim = HMI.DeviceSim.example(0);
    const nav = new HMI.Navigator(st, sim, 0);
    let over = 0;
    for (const rowId of Object.keys(st.rows)) {
      for (const page of st.rows[rowId].pages) {
        nav.openAt(rowId + "/" + page.id, 0);
        const v = nav.view(0);
        const fr = HMI.scenes.prototype.drawView(buffer(), v, sim, o, 0);
        over += Object.keys(fr.overflow).length;
      }
    }
    longer[id] = over;
  }
  assert.ok(longer.fixed_6x10 > longer.placeholder, "the larger font overflows more zones: " + JSON.stringify(longer));
});

// A font with two widths, so that a text can be exactly as wide as the room:
// “A” steps 4, “W” 5, the space 2.
function tinyFont(HMI) {
  return HMI.fonts.add({ id: "tiny_widths", height: 3, ascent: 3, gap: 1, lineGap: 1, glyphs: {
    A: "###.|#.#.|###.", W: "####.|#..#.|####.", " ": "..|..|..",
  } });
}

test("a text exactly as wide as the room fits, one pixel more does not", () => {
  const HMI = load();
  const f = tinyFont(HMI);
  const fits = "W" + "A".repeat(14), over = "WW" + "A".repeat(13);
  assert.strictEqual(f.textWidth(fits), 60);
  assert.strictEqual(f.textWidth(over), 61);
  const a = HMI.scenes.type.measure(f, fits, 60), b = HMI.scenes.type.measure(f, over, 60);
  assert.ok(!a.long && !a.word && a.lines.length === 1, "60 px in a room of 60 is not too long");
  assert.ok(b.long && b.word, "61 px is");
  const spaced = "WWWAAAAA AAAAAA";
  assert.strictEqual(f.textWidth(spaced), 60);
  eq(f.wrap(spaced, 60), [spaced], "wrap keeps a line of exactly the room");
  eq(f.wrap(spaced, 59), ["WWWAAAAA", "AAAAAA"]);
});

test("type tester: on the matrix the last column of the room is white, the first beyond it red", () => {
  const HMI = load();
  tinyFont(HMI);
  const sc = new HMI.scenes.type();
  sc.st.source = "own";
  sc.st.font = "tiny_widths";
  sc.st.width = 60;
  const m = buffer();
  sc.st.own = "W" + "A".repeat(14);
  sc.st.i = 0;
  sc.draw(m);
  assert.ok(m.at(61, 2)[0] > 0.8 && m.at(61, 2)[1] > 0.8, "x = 61 is the last LED of the room, white");
  sc.st.own = "WW" + "A".repeat(13);
  sc.draw(m);
  eq(m.at(62, 2), [1, 0, 0], "x = 62 is beyond the room");
});

test("type tester: lines that do not fit the matrix whole are left out and named, the last line shown is marked on the right", () => {
  const HMI = load();
  const f = HMI.fonts.get("fixed_6x10");
  const r = HMI.scenes.type.measure(f, "Main switch does not turn on", 60);
  assert.strictEqual(r.lines.length, 4);
  assert.strictEqual(r.shown, 3, "lines from row 2 in steps of " + f.lineHeight + ": three fit 32 rows whole");
  const sc = new HMI.scenes.type();
  sc.st.source = "own";
  sc.st.own = "Main switch does not turn on";
  sc.st.font = "fixed_6x10";
  sc.st.i = 0;
  const m = buffer();
  sc.draw(m);
  eq(m.at(63, 22), [1, 0, 0], "third line, right edge");
  eq(m.at(63, 12), [0, 0, 0], "second line: no mark on the right");
  assert.ok(/4 lines, 3 fit the matrix/.test(sc.status()), sc.status());
  sc.st.own = "Seen";
  sc.draw(m);
  eq(m.at(63, 2), [0, 0, 0], "a text that fits: no mark on the right");
});

test("line gap: one dark row, none where the capitals leave the top row free", () => {
  const HMI = load();
  assert.strictEqual(HMI.fonts.lineGapOf({ H: "#.#.|###.|#.#." }), 1);
  assert.strictEqual(HMI.fonts.lineGapOf({ H: "....|#.#.|###.|#.#." }), 0);
  assert.strictEqual(HMI.fonts.get("fixed_5x7").lineGap, 1);
  assert.strictEqual(HMI.fonts.get("fixed_5x8").lineGap, 0);
  assert.strictEqual(HMI.fonts.get("fixed_6x10").lineGap, 0);
});

test("“Number large”: the unit sits on the baseline of the doubled number in every font", () => {
  const HMI = load();
  const st = HMI.structures.a;
  const sim = HMI.DeviceSim.example(0);
  const nav = new HMI.Navigator(st, sim, 0);
  for (const font of HMI.fonts.all().map((f) => f.id)) {
    const o = Object.assign(HMI.variants.snapshot(), { font, value: "number" });
    nav.openAt("carousel/temperature", 0);
    const m = buffer();
    HMI.scenes.prototype.drawView(m, nav.view(0), sim, o, 0);
    // The “2” of “24.6 °C” in white from x = 2, the unit in gray.
    let digit = -1, unit = -1;
    for (let y = 8; y < 31; y++) for (let x = 0; x < 64; x++) {
      const [r, g, b] = m.at(x, y);
      if (x <= 12 && r > 0.8 && g > 0.8 && b > 0.8) digit = y;
      if (r > 0.35 && r < 0.45 && g > 0.35 && g < 0.45) unit = y;
    }
    assert.ok(digit > 0 && unit > 0, font + ": number and unit drawn");
    assert.strictEqual(unit, digit, font + ": bottom row of the unit and of the digit");
  }
});

test("glossary: examples dropped with a rejected function and the counterexample count as rejected", () => {
  const { rejected } = require("../make_texts.js");
  assert.ok(rejected("Rejected menu entry (V45)"));
  assert.ok(rejected("Example of a CO2 diagnosis that was dropped with the continuous pH measurement (V21)"));
  assert.ok(rejected("Example of a load current diagnosis (V30)"));
  assert.ok(rejected("Example of an unclear label on the device (E113)"));
  assert.ok(!rejected("Example of an alarm from the current measurement (E113)"));
  assert.ok(!rejected("Example of an alarm title"));
  assert.ok(!rejected("Button on the maintenance page (E56)"));
});

test("type tester: the texts of the pages are made once", () => {
  const HMI = load();
  const a = HMI.scenes.type.pageTexts();
  assert.ok(a.length > 10);
  assert.strictEqual(HMI.scenes.type.pageTexts(), a);
});

test("a font whose characters do not fit its height is refused, a kept one is dropped at the start", () => {
  const HMI = load();
  const good = { id: "ok", height: 3, glyphs: { A: "##.|#..|##." } };
  assert.ok(HMI.fonts.make(good));
  const bad = (glyphs, more = {}) => () => HMI.fonts.make(Object.assign({ id: "bad", height: 3, glyphs }, more));
  assert.throws(bad({ A: "##.|#.." }), /“A” has 2 rows instead of 3/);
  assert.throws(bad({ A: "##.|#.|##." }), /different widths/);
  assert.throws(bad({ A: "##.|#x.|##." }), /signs other than/);
  assert.throws(bad({ A: 5 }), /“A”/);
  assert.throws(bad({ A: "##.|#..|##." }, { height: 40 }), /40 rows high/);
  assert.throws(bad({ A: "##.|#..|##." }, { ascent: 4 }), /ascent/);
  // A font file whose character is too short: refused when loaded.
  const file = HMI.fonts.toFile(HMI.fonts.get("fixed_5x7")).replace(/"A": "[^"]*"/, '"A": "#####|#...#"');
  const spec = HMI.fonts.parseFile(file);
  const before = HMI.fonts.all().length;
  assert.throws(() => HMI.fonts.add(spec), /“A” has 2 rows instead of 7/);
  assert.strictEqual(HMI.fonts.all().length, before, "nothing added");

  // Kept in the browser from before the check: left out, and the store rewritten.
  const store = {};
  const ls = { getItem: (k) => (k in store ? store[k] : null), setItem: (k, v) => { store[k] = String(v); }, removeItem: (k) => { delete store[k]; } };
  const sb = { console, performance: { now: () => 0 }, localStorage: ls };
  sb.window = sb;
  vm.createContext(sb);
  vm.runInContext("var HMI = {};", sb);
  for (const f of ["fonts.js", "fonts/placeholder_3x5.js", "font_loader.js"]) vm.runInContext(fs.readFileSync(path.join(root, f), "utf8"), sb, { filename: f });
  const keepGood = Object.assign({}, good, { id: "loaded_good", uploaded: true });
  store.hmi_prototype_fonts = JSON.stringify([Object.assign({}, spec, { id: "loaded_broken" }), keepGood]);
  sb.HMI.fontLoader.restore();
  assert.ok(sb.HMI.fonts.get("loaded_good"), "the good one is restored");
  assert.ok(!sb.HMI.fonts.get("loaded_broken"), "the broken one is left out");
  eq(JSON.parse(store.hmi_prototype_fonts).map((f) => f.id), ["loaded_good"], "and gone from the store");
});

test("“Forget” removes everything the tool keeps, the calibration stays", () => {
  const store = { hmi_prototype: "{\"pxPerMm\":4}", hmi_prototype_settings: "{}", hmi_prototype_fonts: "[]", hmi_prototype_sections: "{}", other_site: "x" };
  const ls = {
    get length() { return Object.keys(store).length; },
    key: (i) => Object.keys(store)[i],
    getItem: (k) => (k in store ? store[k] : null), setItem: (k, v) => { store[k] = String(v); }, removeItem: (k) => { delete store[k]; },
  };
  const sb = { console, performance: { now: () => 0 }, localStorage: ls, setTimeout, clearTimeout };
  sb.window = sb;
  vm.createContext(sb);
  vm.runInContext("var HMI = {};", sb);
  vm.runInContext(fs.readFileSync(path.join(root, "store.js"), "utf8"), sb, { filename: "store.js" });
  sb.HMI.store.clear();
  eq(Object.keys(store).sort(), ["hmi_prototype", "other_site"]);
});

let failed = 0;
for (const t of tests) {
  try { t.fn(); console.log("ok   " + t.name); }
  catch (e) { failed++; console.log("FAIL " + t.name + "\n     " + e.message); }
}
console.log(failed ? failed + " of " + tests.length + " failed" : "all " + tests.length + " passed");
process.exit(failed ? 1 : 0);
