// Tests of the sounds (step 7c), on the computer without a browser:
//   node src/hmi_prototype/tests/sound_test.js
// Playing needs the browser (sound_player.js) and is not tested here.
"use strict";

const fs = require("fs");
const path = require("path");
const vm = require("vm");
const assert = require("assert");

const root = path.join(__dirname, "..", "js");
const files = ["config.js", "clock.js", "sounds.js", "sounds/sets.js", "variants.js", "structures/variant_a.js", "structures/variant_b.js", "device_sim.js", "navigator.js"];

function load() {
  const sandbox = { console, performance: { now: () => 0 } };
  sandbox.window = sandbox;
  vm.createContext(sandbox);
  for (const f of files) vm.runInContext(fs.readFileSync(path.join(root, f), "utf8"), sandbox, { filename: f });
  return sandbox.HMI;
}

// Values from the sandbox are arrays of another realm: compared as JSON.
const eq = (a, b, m) => assert.deepStrictEqual(JSON.parse(JSON.stringify(a)), JSON.parse(JSON.stringify(b)), m);

const tests = [];
const test = (name, fn) => tests.push({ name, fn });

test("the sets of the repo: A and B as the switch names them, every event with a sound", () => {
  const HMI = load();
  eq(HMI.sounds.all().map((s) => s.id), HMI.variants.SWITCHES.find((s) => s.id === "sound_set").options.map((o) => o.value));
  for (const s of HMI.sounds.all()) {
    for (const e of HMI.sounds.EVENTS) {
      const t = s.sounds[e.id];
      if (e.id === "detent_back") continue; // may be empty: then the detent
      assert.ok(t.length, s.id + " " + e.id + " has tones");
      assert.ok(t.some((x) => x[0] > 0), s.id + " " + e.id + " has a tone that is not a pause");
    }
  }
  assert.strictEqual(HMI.sounds.edited, false);
});

test("the set file is written exactly as the editor saves it, and reads back", () => {
  const HMI = load();
  const file = fs.readFileSync(path.join(root, "sounds", "sets.js"), "utf8");
  assert.strictEqual(HMI.sounds.toFile(), file, "js/sounds/sets.js is in the format of “Save sounds as file”");
  const specs = HMI.sounds.parseFile(file);
  eq(specs[1].sounds.alarm, HMI.sounds.getSet("b").sounds.alarm);
  assert.throws(() => HMI.sounds.parseFile("HMI.icons.add({})"), /not a sound file/);
});

test("every sound the navigator and the device make has an event", () => {
  const HMI = load();
  const src = fs.readFileSync(path.join(root, "navigator.js"), "utf8") + fs.readFileSync(path.join(root, "device_sim.js"), "utf8");
  const names = new Set();
  for (const m of src.matchAll(/sound\("([^"]+)"/g)) names.add(m[1]);
  for (const m of src.matchAll(/sound: "([^"]+)"/g)) names.add(m[1]);
  assert.ok(names.size >= 7, [...names].join(", "));
  for (const n of names) assert.ok(HMI.sounds.forName("a", n), "“" + n + "” has an event");
});

test("forName: the escalation plays quietly, then louder; a detent back plays “Detent back” only where it has tones", () => {
  const HMI = load();
  const S = HMI.sounds;
  assert.strictEqual(S.forName("a", "alarm, quiet").volume, S.QUIET);
  assert.strictEqual(S.forName("a", "alarm, louder").volume, 1);
  assert.strictEqual(S.forName("a", "warning, quiet").event, "warning");
  eq(S.forName("a", "detent", -1).tones, S.getSet("a").sounds.detent, "A: empty “Detent back”");
  eq(S.forName("b", "detent", -1).tones, S.getSet("b").sounds.detent_back);
  eq(S.forName("b", "detent", 1).tones, S.getSet("b").sounds.detent);
  assert.strictEqual(S.forName("a", "nothing"), null);
});

test("RTTTL: durations, dots, octaves, sharps and pauses", () => {
  const HMI = load();
  const r = HMI.sounds.parseRtttl("test:d=4,o=5,b=60:a,8a#6,2p,4c.7,e");
  assert.strictEqual(r.name, "test");
  eq(r.tones, [
    [880, 1000, 70, 0], // a5: the octave numbers of the Arduino tone tables
    [1865, 500, 70, 0],
    [0, 2000, 0, 0],
    [2093, 1500, 70, 0],
    [659, 1000, 70, 0],
  ]);
  assert.throws(() => HMI.sounds.parseRtttl("no notes"), /three parts/);
  assert.throws(() => HMI.sounds.parseRtttl("x:d=4,o=6,b=120:h"), /not a note/);
  assert.throws(() => HMI.sounds.parseRtttl("x:d=4,o=6,b=120:3c"), /duration 3/);
});

test("RTTTL: two notes of the same pitch stay two, with a short pause between them", () => {
  const HMI = load();
  const r = HMI.sounds.parseRtttl("x:d=8,o=6,b=120:c,c");
  eq(r.tones, [[1047, 225, 70, 0], [0, 25, 0, 0], [1047, 250, 70, 0]]);
});

test("RTTTL: exported and imported again gives the same notes", () => {
  const HMI = load();
  const tones = [[2093, 125, 70, 0], [0, 125, 0, 0], [2637, 250, 70, 0], [3136, 375, 70, 0]];
  const text = HMI.sounds.toRtttl(tones, "back");
  const r = HMI.sounds.parseRtttl(text);
  eq(r.tones.map((t) => [t[0], t[1]]), tones.map((t) => [t[0], t[1]]), text);
  assert.strictEqual(HMI.sounds.noteOf(4186), "C8");
  assert.strictEqual(HMI.sounds.noteOf(0), "");
});

test("editing: a change is kept as changed here, “Back to the sets of the repo” undoes it", () => {
  const HMI = load();
  const before = JSON.stringify(HMI.sounds.getSet("a").sounds.click);
  HMI.sounds.setTones("a", "click", [[3000, 20, 150, 1], [0, 0, 0, 0]]);
  assert.strictEqual(HMI.sounds.edited, true);
  eq(HMI.sounds.getSet("a").sounds.click, [[3000, 20, 100, 1], [0, 1, 0, 0]], "volume at most 100 %, at least 1 ms");
  HMI.sounds.backToRepo();
  assert.strictEqual(JSON.stringify(HMI.sounds.getSet("a").sounds.click), before);
});

test("a press that the device carries out sounds click and confirmation, a refused one only the click", () => {
  const HMI = load();
  const sim = HMI.DeviceSim.example(0);
  sim.maintenanceUntil = null;
  sim.action = null;
  const nav = new HMI.Navigator(HMI.structures.a, sim, 0);
  nav.openAt("menu/fog", 0);
  const last = () => nav.sounds.slice(-2).map((s) => s.sound).join(", ");
  nav.press(10);
  assert.strictEqual(last(), "click, confirm", "fog started");
  nav.openAt("menu/refill", 20);
  nav.press(30);
  assert.strictEqual(nav.sounds[nav.sounds.length - 1].sound, "click", "refused: fog is running");
  nav.openAt("menu/back", 40);
  nav.press(50);
  assert.strictEqual(nav.sounds[nav.sounds.length - 1].sound, "click", "“Back” is navigation, no confirmation");
});

let failed = 0;
for (const t of tests) {
  try { t.fn(); console.log("ok   " + t.name); }
  catch (e) { failed++; console.log("FAIL " + t.name + "\n     " + e.message); }
}
console.log(failed ? failed + " of " + tests.length + " failed" : "all " + tests.length + " passed");
process.exit(failed ? 1 : 0);
