// Tests of the scenarios (step 6): device time with time lapse and jumps,
// the advance warning of the maintenance, the escalation that turns the
// matrix on, the quiet hours, the fog plan and the measured values:
//   node src/hmi_prototype/tests/scenario_test.js
// Loads the classic scripts into a sandbox like navigation_test.js.
"use strict";

const fs = require("fs");
const path = require("path");
const vm = require("vm");
const assert = require("assert");

const root = path.join(__dirname, "..", "js");
const files = ["config.js", "structures/variant_a.js", "structures/variant_b.js", "structures/variant_c.js", "device_sim.js", "navigator.js"];

const MIN = 60e3;

function fresh() {
  const sandbox = { console };
  sandbox.window = sandbox;
  vm.createContext(sandbox);
  for (const f of files) vm.runInContext(fs.readFileSync(path.join(root, f), "utf8"), sandbox, { filename: f });
  const HMI = sandbox.HMI;
  const sim = new HMI.DeviceSim();
  const nav = new HMI.Navigator(HMI.structures.a, sim, 0);
  let t = 0; // clock time
  const step = (ms = 100) => { t += ms; nav.tick(t); return t; };
  // Waits on the clock in steps of 1 s, enough for minutes of device time.
  const wait = (ms, every = 1000) => { const end = t + ms; while (t < end) step(Math.min(every, end - t)); };
  const events = () => sim.events.join("\n");
  return { HMI, sim, nav, step, wait, events, get t() { return t; } };
}

const tests = [];
const test = (name, fn) => tests.push({ name, fn });

test("time lapse runs the device faster, the timeout of the display stays in real time", () => {
  const x = fresh();
  x.nav.turn(1, x.step()); // wake
  assert.strictEqual(x.nav.display, "on");
  x.sim.setLapse(60, x.t);
  x.wait(10e3, 100);
  assert.ok(Math.abs(x.sim.t - (100 + 10e3 * 60)) < 200, "10 s on the clock are 10 min on the device: " + x.sim.t);
  assert.strictEqual(x.nav.display, "on", "still on: 10 s < the 15 s timeout");
  x.wait(6e3, 100);
  assert.notStrictEqual(x.nav.display, "on", "the timeout counts on the clock, not on the device");
});

test("at ×1 without a jump device time and clock are the same", () => {
  const x = fresh();
  x.wait(5000, 100);
  assert.strictEqual(x.sim.t, x.t);
  assert.strictEqual(x.sim.at(x.t), x.t, "a second call with the same time changes nothing");
});

test("advance warning 2 min before the end, again after each extension (FW-O08)", () => {
  const x = fresh();
  x.sim.command("start_maintenance", x.t);
  x.sim.skip(27 * MIN, x.t);
  x.step();
  assert.ok(!/advance warning/.test(x.events()), "not at 27 min");
  x.sim.skip(MIN + 1000, x.t);
  x.step();
  assert.ok(/advance warning/.test(x.events()), "at 28 min");
  assert.strictEqual(x.sim.sounds[x.sim.sounds.length - 1].sound, "advance warning");
  x.sim.command("extend_maintenance", x.t);
  const n = x.sim.events.length;
  x.sim.skip(29 * MIN, x.t);
  x.step();
  assert.ok(!/advance warning/.test(x.sim.events.slice(n).join("\n")), "not at 57 min");
  x.sim.skip(MIN, x.t);
  x.step();
  assert.ok(/advance warning/.test(x.sim.events.slice(n).join("\n")), "a new advance warning at 58 min");
  x.sim.skip(2 * MIN, x.t);
  x.step();
  assert.ok(!x.sim.is("maintenance"), "ends at 60 min without a reaction");
});

test("“Next event” jumps to 3 s before the advance warning, then to the end", () => {
  const x = fresh();
  x.sim.command("start_maintenance", x.t);
  const e = x.sim.skipToNext(x.t);
  assert.strictEqual(e.what, "advance warning of the maintenance");
  assert.strictEqual(x.sim.maintenanceUntil - x.sim.t, 2 * MIN + 3000);
  x.wait(4000, 100);
  assert.ok(x.sim.maintenanceWarned);
  assert.strictEqual(x.sim.skipToNext(x.t).what, "end of the maintenance");
  x.wait(4000, 100);
  assert.ok(!x.sim.is("maintenance"));
  assert.strictEqual(x.sim.nextEvent(x.t), null, "nothing ahead");
});

test("an alarm turns the dark matrix on after 5 min and keeps it on until “Seen”", () => {
  const x = fresh();
  assert.strictEqual(x.nav.display, "dark");
  x.sim.setAlarm("leak", x.t);
  x.step();
  assert.ok(/Water in device: push/.test(x.events()), "push at once");
  x.sim.skip(4 * MIN, x.t);
  x.step();
  assert.strictEqual(x.nav.display, "dark", "not yet at 4 min");
  x.sim.skip(MIN, x.t);
  x.step();
  assert.strictEqual(x.nav.display, "on", "on at 5 min");
  assert.strictEqual(x.nav.focus.split("/")[1], "alarm", "the first page: the alarm");
  x.wait(60e3);
  assert.strictEqual(x.nav.display, "on", "stays on");
  assert.strictEqual(x.nav.timeoutView(x.t).why, "alarm not seen");
  x.sim.command("acknowledge", x.t);
  x.wait(20e3, 100);
  assert.notStrictEqual(x.nav.display, "on", "after “Seen” the timeout applies");
});

test("the escalation of an alarm: piezo at 10 min, louder from 20 min every 5 min, push every 30 min", () => {
  const x = fresh();
  x.sim.setAlarm("leak", x.t);
  x.sim.setLapse(600, x.t);
  x.wait(4 * 1000, 100); // 40 min on the device
  const ev = x.events();
  assert.ok(/piezo quietly/.test(ev));
  assert.strictEqual((ev.match(/piezo louder/g) || []).length, 5, "20, 25, 30, 35, 40 min");
  assert.ok(/push again/.test(ev), "again at 30 min");
});

test("a warning in the quiet hours waits for the day start, its 30 min count from there", () => {
  const x = fresh();
  x.sim.setQuiet(true, x.t);
  x.sim.setAlarm("warning", x.t);
  x.sim.skip(60 * MIN, x.t);
  x.step();
  assert.strictEqual(x.nav.display, "dark", "dark at night");
  assert.ok(!/Temp. high: push/.test(x.events()), "the push waits too");
  assert.strictEqual(x.sim.trafficLight(), "yellow", "the status pixels show it at once (E218)");
  x.sim.setQuiet(false, x.t);
  x.step();
  assert.ok(/push at the day start/.test(x.events()));
  x.sim.skip(30 * MIN, x.t);
  x.step();
  assert.strictEqual(x.nav.display, "on", "30 min after the day start");
});

test("switch “Warning keeps the display on”: until “Seen” or only once", () => {
  for (const holds of [true, false]) {
    const x = fresh();
    x.nav.warningHolds = holds;
    x.sim.setAlarm("warning", x.t);
    x.sim.skip(30 * MIN, x.t);
    x.step();
    assert.strictEqual(x.nav.display, "on");
    x.wait(20e3, 100);
    assert.strictEqual(x.nav.display === "on", holds, "holds = " + holds);
  }
});

test("an escalation while someone operates does not pull the page away (E63)", () => {
  const x = fresh();
  x.nav.turn(1, x.step());
  x.nav.turn(1, x.step());
  const focus = x.nav.focus;
  x.sim.setAlarm("warning", x.t);
  x.sim.skip(30 * MIN, x.t);
  x.step();
  assert.ok(x.sim.alarm.matrixOn);
  assert.strictEqual(x.nav.focus, focus);
});

test("fog plan: a session at every even hour, a jump over several starts one (FW-O05)", () => {
  const x = fresh();
  x.sim.setFogPlan(true, x.t);
  x.step();
  assert.strictEqual(x.sim.clockText(), "14:00");
  const e = x.sim.skipToNext(x.t);
  assert.strictEqual(e.what, "fog session of the plan");
  x.wait(4000, 100);
  assert.strictEqual(x.sim.clockText(), "16:00");
  assert.ok(x.sim.is("action:fog"));
  x.sim.command("stop_action", x.t);
  x.sim.skip(6 * 3600e3, x.t);
  x.step();
  assert.ok(x.sim.is("action:fog"), "one session after the jump");
  assert.strictEqual((x.events().match(/Fog started/g) || []).length, 2);
});

test("measured values fill the pages, the warning shows the temperature", () => {
  const x = fresh();
  x.sim.temperature = 28.4;
  x.sim.conductivity = 455;
  assert.strictEqual(x.sim.text("temperature", x.t), "28.4 °C");
  assert.strictEqual(x.sim.text("conductivity", x.t), "455 uS/cm");
  x.sim.setAlarm("warning", x.t);
  assert.strictEqual(x.sim.text("alarm_body", x.t), "28.4 °C");
});

test("events carry the time of day of the device", () => {
  const x = fresh();
  x.sim.skip(75 * MIN, x.t);
  x.sim.command("start_maintenance", x.t);
  assert.ok(x.sim.events[x.sim.events.length - 1].startsWith("15:15  maintenance started"));
});

let failed = 0;
for (const { name, fn } of tests) {
  try { fn(); console.log("ok   " + name); } catch (e) { failed++; console.log("FAIL " + name + "\n     " + e.message); }
}
console.log(failed ? failed + " of " + tests.length + " failed" : "all " + tests.length + " passed");
process.exit(failed ? 1 : 0);
