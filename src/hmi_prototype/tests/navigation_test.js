// Tests of the navigation after E59–E66, on the computer without a browser:
//   node src/hmi_prototype/tests/navigation_test.js
// Loads the classic scripts of the prototype into a sandbox, like the browser
// does, and plays turns and presses with explicit times.
"use strict";

const fs = require("fs");
const path = require("path");
const vm = require("vm");
const assert = require("assert");

const root = path.join(__dirname, "..", "js");
const files = ["config.js", "structures/variant_a.js", "device_sim.js", "navigator.js"];

function fresh() {
  const sandbox = { console };
  sandbox.window = sandbox;
  vm.createContext(sandbox);
  for (const f of files) vm.runInContext(fs.readFileSync(path.join(root, f), "utf8"), sandbox, { filename: f });
  const HMI = sandbox.HMI;
  const sim = new HMI.DeviceSim();
  const nav = new HMI.Navigator(HMI.structures.a, sim, 0);
  let t = 0;
  const step = (ms = 100) => { t += ms; nav.tick(t); return t; };
  const turn = (d, n = 1) => { for (let i = 0; i < n; i++) { step(); nav.turn(d, t); } };
  const press = () => { step(); nav.press(t); };
  const wait = (ms) => { const end = t + ms; while (t < end) step(Math.min(100, end - t)); };
  const lastSound = () => (nav.sounds.length ? nav.sounds[nav.sounds.length - 1].sound : null);
  const wake = () => turn(1);
  return { HMI, sim, nav, turn, press, wait, step, lastSound, wake, get t() { return t; } };
}

const tests = [];
const test = (name, fn) => tests.push({ name, fn });

test("the first input in the dark only wakes, a turn as well as a press (E62)", () => {
  let x = fresh();
  assert.strictEqual(x.nav.display, "dark");
  x.turn(1);
  assert.strictEqual(x.nav.display, "on");
  assert.strictEqual(x.nav.focus, "carousel/temperature", "wakes on the first page, did not move on");
  assert.strictEqual(x.lastSound(), null, "no detent sound for waking");

  x = fresh();
  x.press();
  assert.strictEqual(x.nav.display, "on");
  assert.strictEqual(x.nav.row, "carousel", "the press did not trigger anything");
});

test("end stop at both ends of the carousel, menu at the far right (E60)", () => {
  const x = fresh();
  x.wake();
  x.turn(-1);
  assert.strictEqual(x.lastSound(), "end stop");
  assert.strictEqual(x.nav.focus, "carousel/temperature");
  x.turn(1, 10);
  assert.strictEqual(x.nav.focus, "carousel/menu", "hard right is the menu");
  assert.strictEqual(x.lastSound(), "end stop");
});

test("hard right is the menu also with special pages (E60)", () => {
  const x = fresh();
  x.sim.setAlarm("leak"); x.sim.lockout = true; x.sim.atoError = true;
  x.wake();
  x.turn(1, 30);
  assert.strictEqual(x.nav.focus, "carousel/menu");
});

test("a press on a status page does nothing (E61)", () => {
  const x = fresh();
  x.wake();
  x.press();
  assert.strictEqual(x.nav.focus, "carousel/temperature");
  assert.notStrictEqual(x.lastSound(), "click");
});

test("opening the menu preselects the first real entry, never “Back” (E62)", () => {
  const x = fresh();
  x.wake();
  x.turn(1, 5);
  x.press();
  assert.strictEqual(x.nav.row, "menu");
  assert.strictEqual(x.nav.focus, "menu/fog");
  x.turn(-1);
  assert.strictEqual(x.nav.focus, "menu/back", "“Back” at the left end stop");
  x.turn(-1);
  assert.strictEqual(x.lastSound(), "end stop");
  x.press();
  assert.strictEqual(x.nav.row, "carousel");
  assert.strictEqual(x.nav.focus, "carousel/menu", "back to where the menu was opened");
});

test("info is one level deeper and goes back to the menu", () => {
  const x = fresh();
  x.wake(); x.turn(1, 5); x.press();
  x.turn(1, 10);
  assert.strictEqual(x.nav.focus, "menu/info");
  x.press();
  assert.strictEqual(x.nav.row, "info");
  assert.strictEqual(x.nav.focus, "info/connections");
  x.turn(-1); x.press();
  assert.strictEqual(x.nav.focus, "menu/info");
});

test("an alarm that appears does not pull away (E63), hard left leads to it", () => {
  const x = fresh();
  x.wake(); x.turn(1); // conductivity
  x.sim.setAlarm("warning");
  x.step();
  assert.strictEqual(x.nav.focus, "carousel/conductivity");
  assert.strictEqual(x.nav.pages("carousel")[0].id, "alarm");
  x.turn(-1, 20);
  assert.strictEqual(x.nav.focus, "carousel/alarm", "arrives on the page, no button selected");
});

test("waking with an alarm shows the alarm page without a selection (E62)", () => {
  const x = fresh();
  x.sim.setAlarm("leak");
  x.press();
  assert.strictEqual(x.nav.focus, "carousel/alarm");
  x.press();
  assert.strictEqual(x.sim.alarm.acked, false, "a press on the page alone acknowledges nothing");
});

test("acknowledging changes only the button, the page stays (E63)", () => {
  const x = fresh();
  x.sim.setAlarm("leak");
  x.wake();
  x.turn(1);
  assert.strictEqual(x.nav.focus, "carousel/alarm/seen");
  x.press();
  assert.strictEqual(x.sim.alarm.acked, true);
  assert.strictEqual(x.nav.focus, "carousel/alarm", "the button went, the focus is back on the page");
  const v = x.nav.view(x.t);
  assert.strictEqual(v.buttons.map((b) => b.label + (b.inert ? "(inert)" : "")).join(", "), "Seen(inert), Stop fogger");
  x.turn(1);
  assert.strictEqual(x.nav.focus, "carousel/alarm/second", "the inert button is not a station");
});

test("timeout: dark after the timeout, then home (E64)", () => {
  const x = fresh();
  x.wake(); x.turn(1, 2);
  assert.strictEqual(x.nav.focus, "carousel/menu");
  x.wait(15000);
  assert.strictEqual(x.nav.display, "fading");
  x.wait(1000);
  assert.strictEqual(x.nav.display, "dark");
  x.turn(1);
  assert.strictEqual(x.nav.focus, "carousel/temperature", "after waking: home, not the old page");
});

test("a press during the fade-out counts as awake (E62)", () => {
  const x = fresh();
  x.wake(); x.turn(1, 2);
  x.wait(15100);
  assert.strictEqual(x.nav.display, "fading");
  x.press();
  assert.strictEqual(x.nav.display, "on");
  assert.strictEqual(x.nav.row, "menu", "the press was not swallowed");
});

test("a menu entry triggers directly, the special page appears without pulling away", () => {
  const x = fresh();
  x.wake(); x.turn(1, 2); x.press(); // menu, fog preselected
  x.press();
  assert.ok(x.sim.action && x.sim.action.id === "fog");
  assert.strictEqual(x.nav.focus, "menu/fog");
  x.turn(-1); x.press(); // back
  x.turn(-1, 20);
  assert.strictEqual(x.nav.focus, "carousel/action");
  x.turn(1); x.press(); // Stop
  assert.strictEqual(x.sim.action, null);
  assert.strictEqual(x.nav.focus, "carousel/temperature", "the page went, the one in its place has the focus");
});

test("maintenance: home is the maintenance page, the display stays on (E64)", () => {
  const x = fresh();
  x.wake(); x.turn(1, 2); x.press(); x.turn(1, 3);
  assert.strictEqual(x.nav.focus, "menu/start_maintenance");
  x.press();
  assert.ok(x.sim.is("maintenance"));
  assert.strictEqual(x.nav.focus, "menu/start_maintenance", "stays on the entry");
  x.wait(16000);
  assert.strictEqual(x.nav.display, "on");
  assert.strictEqual(x.nav.focus, "carousel/maintenance");
  x.turn(1); assert.strictEqual(x.nav.focus, "carousel/maintenance/extend");
  x.turn(1); assert.strictEqual(x.nav.focus, "carousel/maintenance/end");
  x.turn(1); assert.strictEqual(x.nav.focus, "carousel/maintenance/test");
});

test("maintenance started from outside turns the display on at the maintenance page", () => {
  const x = fresh();
  x.sim.command("start_maintenance", x.t);
  x.step();
  assert.strictEqual(x.nav.display, "on");
  assert.strictEqual(x.nav.focus, "carousel/maintenance");
});

test("actions do not start in maintenance (FW-O09)", () => {
  const x = fresh();
  x.sim.command("start_maintenance", 0);
  x.step();
  x.turn(1, 10); x.press(); // menu, fog
  x.press();
  assert.strictEqual(x.sim.action, null);
});

test("component test: preselection, leaving the page switches off, no timeout while on (E65, E176)", () => {
  const x = fresh();
  x.sim.command("start_maintenance", 0);
  x.step();
  x.turn(1, 3); x.press(); // Test
  assert.strictEqual(x.nav.row, "test");
  assert.strictEqual(x.nav.focus, "test/heater");
  x.turn(1); x.press();
  assert.strictEqual(x.sim.testPart, "heater");
  assert.strictEqual(x.nav.focus, "test/heater/switch", "the label changes to what the next press does");
  x.wait(30000);
  assert.strictEqual(x.nav.row, "test", "no timeout while a part is on");
  x.turn(1);
  assert.strictEqual(x.nav.focus, "test/peltier");
  assert.strictEqual(x.sim.testPart, null, "leaving the page switched the heater off");
  x.turn(1); x.press(); // peltier on
  x.turn(-1, 20); x.press(); // Back
  assert.strictEqual(x.sim.testPart, null);
  assert.strictEqual(x.nav.focus, "carousel/maintenance/test");
});

test("the component test ends with the maintenance (E65)", () => {
  const x = fresh();
  x.sim.command("start_maintenance", 0);
  x.step();
  x.turn(1, 3); x.press(); x.turn(1); x.press();
  assert.strictEqual(x.sim.testPart, "heater");
  x.sim.endMaintenance("ended in the web app");
  x.step();
  assert.strictEqual(x.sim.testPart, null);
  assert.strictEqual(x.nav.row, "carousel");
  assert.strictEqual(x.nav.focus, "carousel/temperature", "the page in the place of the maintenance page");
});

test("re-enable removes the special page", () => {
  const x = fresh();
  x.sim.lockout = true;
  x.wake();
  assert.strictEqual(x.nav.focus, "carousel/lockout");
  x.turn(1); x.press();
  assert.strictEqual(x.sim.lockout, false);
  assert.strictEqual(x.nav.focus, "carousel/temperature");
});

test("every do and when of the structure is known to the simulated device", () => {
  const x = fresh();
  for (const [rowId, row] of Object.entries(x.HMI.structures.a.rows)) {
    if (row.when) x.sim.is(row.when);
    for (const p of row.pages) {
      if (p.when) x.sim.is(p.when);
      const dos = [p.do, p.onLeave, ...(p.buttons || []).map((b) => b.do)].filter(Boolean);
      for (const b of p.buttons || []) if (b.when) x.sim.is(b.when);
      for (const d of dos) {
        if (d === "back") continue;
        if (d.startsWith("open:")) { assert.ok(x.HMI.structures.a.rows[d.slice(5)], rowId + ": unknown row " + d); continue; }
        new x.HMI.DeviceSim().command(d, 0); // throws on an unknown command
      }
    }
  }
});

let failed = 0;
for (const { name, fn } of tests) {
  try { fn(); console.log("ok   " + name); }
  catch (e) { failed++; console.log("FAIL " + name + "\n     " + e.message); }
}
console.log(failed ? failed + " of " + tests.length + " failed" : "all " + tests.length + " passed");
process.exit(failed ? 1 : 0);
