// Tests of the tasks and paths (step 6b): what an input returns, the
// protocol of an attempt (Recorder) and the shortest paths in A and B:
//   node src/hmi_prototype/tests/task_test.js
// Loads the classic scripts into a sandbox like navigation_test.js.
"use strict";

const fs = require("fs");
const path = require("path");
const vm = require("vm");
const assert = require("assert");

const root = path.join(__dirname, "..", "js");
const files = ["config.js", "structures/variant_a.js", "structures/variant_b.js", "structures/variant_c.js", "device_sim.js", "navigator.js", "tasks.js"];

function load() {
  const sandbox = { console };
  sandbox.window = sandbox;
  vm.createContext(sandbox);
  for (const f of files) vm.runInContext(fs.readFileSync(path.join(root, f), "utf8"), sandbox, { filename: f });
  return sandbox.HMI;
}

// A task on a fresh device, operated input by input like the person does.
function attempt(HMI, structure, taskId) {
  const task = HMI.tasks.byId[taskId];
  const sim = new HMI.DeviceSim();
  const nav = new HMI.Navigator(HMI.structures[structure], sim, 0);
  let t = 1000;
  const ctx = HMI.tasks.apply(task, sim, nav, t);
  const rec = new HMI.tasks.Recorder(task, structure, ctx, t);
  const turn = (d) => { t += 500; rec.input("turn", d, nav.turn(d, t), sim, nav, t); nav.tick(t); };
  const press = () => { t += 500; rec.input("press", 0, nav.press(t), sim, nav, t); nav.tick(t); };
  return { sim, nav, rec, turn, press, get t() { return t; } };
}

const tests = [];
const test = (name, fn) => tests.push({ name, fn });

test("turn and press return what they did", () => {
  const HMI = load();
  const sim = new HMI.DeviceSim();
  const nav = new HMI.Navigator(HMI.structures.a, sim, 0);
  assert.strictEqual(nav.press(100), "wake", "the first input in the dark only wakes (E62)");
  assert.strictEqual(nav.turn(-1, 200), "endstop");
  assert.strictEqual(nav.press(300), "nothing", "a status page without a button (E61)");
  assert.strictEqual(nav.turn(1, 400), "page");
  assert.strictEqual(nav.turn(1, 500), "page");
  assert.strictEqual(nav.press(600), "open:menu");
  assert.strictEqual(nav.press(700), "start_action:fog");
  sim.setAlarm("warning", 800);
  nav.tick(800);
  assert.strictEqual(nav.turn(-1, 900), "page"); // Back, the menu stays
  assert.strictEqual(nav.press(1000), "back");
  const b = new HMI.Navigator(HMI.structures.b, new HMI.DeviceSim(), 0);
  b.sim.setAlarm("warning", 0);
  b.press(100);
  assert.strictEqual(b.press(200), "enter", "B: a press enters the page");
  assert.strictEqual(b.turn(-1, 300), "focus");
  assert.strictEqual(b.press(400), "leave", "B: a press on the title leaves it");
});

test("every task has a path in every structure, and it reaches the goal without a mistake", () => {
  const HMI = load();
  for (const key of Object.keys(HMI.structures)) {
    for (const task of HMI.tasks.LIST) {
      const seq = HMI.tasks.path(key, task.id);
      assert.ok(seq && seq.length > 0, key + " " + task.id + ": a path");
      const r = HMI.tasks.simulate(HMI.structures[key], task, seq);
      assert.ok(task.goal(r.sim, r.nav, r.ctx), key + " " + task.id + ": reaches the goal");
      assert.ok(!r.results.includes("endstop") && !r.results.includes("nothing"), key + " " + task.id + ": no end stop or empty press");
      assert.ok(r.results.slice(0, -1).every((x) => !HMI.tasks.isCommand(x)), key + " " + task.id + ": no other trigger on the way");
      // No shorter way: the search found the fewest inputs, so the path
      // without its last input does not reach the goal.
      const s = HMI.tasks.simulate(HMI.structures[key], task, seq.slice(0, -1));
      assert.ok(!task.goal(s.sim, s.nav, s.ctx), key + " " + task.id + ": not done one input earlier");
    }
  }
});

test("paths of A and B for the alarms: B needs a press to enter instead of a turn (E61, E62)", () => {
  const HMI = load();
  const P = (k, id) => HMI.tasks.path(k, id).join("");
  assert.strictEqual(P("a", "ack_night"), "→⏎", "woken by the alarm, nothing selected: turn to “Seen”, press");
  assert.strictEqual(P("b", "ack_night"), "⏎⏎", "enter the page, press “Seen”");
  assert.strictEqual(P("a", "ack_dark"), "→→⏎", "the first turn only wakes");
  assert.strictEqual(P("b", "ack_dark"), "→⏎⏎");
  assert.strictEqual(P("a", "start_fog"), "→→→⏎⏎", "the menu preselects “Fog” (E62)");
  assert.strictEqual(P("b", "start_fog"), "→→→⏎⏎⏎", "B: “Fog” is a page with “Start”");
  assert.strictEqual(HMI.tasks.describe(HMI.structures.a, HMI.tasks.byId.ack_dark, HMI.tasks.path("a", "ack_dark")), "→ wake · → Seen · ⏎ Seen");
});

test("a path never presses another button: “Stop fogger” is reached past “Seen”", () => {
  const HMI = load();
  const r = HMI.tasks.simulate(HMI.structures.a, HMI.tasks.byId.stop_fogger, HMI.tasks.path("a", "stop_fogger"));
  assert.ok(!r.sim.alarm.acked, "“Seen” was not pressed on the way");
  assert.ok(r.sim.foggerStopped);
});

test("the protocol counts turns, presses, seconds and the time before the first input", () => {
  const HMI = load();
  const x = attempt(HMI, "a", "ack_dark");
  assert.strictEqual(x.rec.state, "running");
  x.turn(1); x.turn(1);
  assert.strictEqual(x.rec.state, "running");
  x.press();
  assert.strictEqual(x.rec.state, "done");
  assert.strictEqual(x.rec.turns, 2);
  assert.strictEqual(x.rec.presses, 1);
  assert.strictEqual(x.rec.mistakes(), 0);
  assert.strictEqual(x.rec.seconds(), 1.0, "from the first input to the goal");
  assert.strictEqual(x.rec.readSeconds(), 0.5, "before the first input");
  const e = x.rec.entry();
  assert.strictEqual(e.inputs, "→→⏎");
  assert.strictEqual(e.state, "done");
  x.turn(1);
  assert.strictEqual(x.rec.turns, 2, "inputs after the goal are not counted");
});

test("the protocol counts end stops, empty presses and other triggers as mistakes", () => {
  const HMI = load();
  const x = attempt(HMI, "a", "stop_fogger");
  x.turn(-1);                 // wakes
  x.turn(-1);                 // end stop
  x.turn(1); x.turn(1);       // “Seen”, “Stop fogger”
  x.press();                  // on “Stop fogger”: done
  assert.strictEqual(x.rec.state, "done");
  assert.strictEqual(x.rec.endStops, 1);
  const y = attempt(HMI, "a", "stop_fogger");
  y.turn(1); y.turn(1);       // wake, “Seen”
  y.press();                  // “Seen”: another command, the task goes on
  assert.strictEqual(y.rec.other, 1);
  assert.strictEqual(y.rec.state, "running");
  assert.strictEqual(y.nav.focus, "carousel/alarm", "“Seen” is inert now, the focus is back on the page (README)");
  y.press();                  // empty press
  assert.strictEqual(y.rec.empty, 1);
  y.turn(1);                  // “Stop fogger”
  y.press();
  assert.strictEqual(y.rec.state, "done");
  assert.strictEqual(y.rec.mistakes(), 2);
});

test("giving up ends the attempt, a reached goal cannot be given up", () => {
  const HMI = load();
  const x = attempt(HMI, "b", "extend");
  x.turn(1);
  x.rec.giveUp(x.t);
  assert.strictEqual(x.rec.state, "given up");
  x.press(); x.press();
  assert.strictEqual(x.rec.presses, 0, "no counting after giving up");
  const y = attempt(HMI, "b", "extend");
  y.press(); y.press();
  assert.strictEqual(y.rec.state, "done");
  y.rec.giveUp(y.t);
  assert.strictEqual(y.rec.state, "done");
});

test("the situations: woken at night the display is on without a selection, others start dark", () => {
  const HMI = load();
  const n = attempt(HMI, "a", "ack_night");
  assert.strictEqual(n.nav.display, "on");
  assert.strictEqual(n.nav.focus, "carousel/alarm", "on the alarm page, not on “Seen” (E62)");
  assert.ok(n.sim.quiet);
  for (const id of ["ack_dark", "stop_fogger", "reenable", "start_fog", "stop_fog", "start_maintenance"]) {
    assert.strictEqual(attempt(HMI, "a", id).nav.display, "dark", id);
  }
  const m = attempt(HMI, "a", "extend");
  assert.strictEqual(m.nav.display, "on", "maintenance: the page is home and lit (E64)");
  assert.strictEqual(m.nav.focus, "carousel/maintenance");
  assert.ok(m.sim.maintenanceWarned, "after the advance warning");
});

let failed = 0;
for (const { name, fn } of tests) {
  try { fn(); console.log("ok   " + name); } catch (e) { failed++; console.log("FAIL " + name + "\n     " + e.message); }
}
console.log(failed ? failed + " of " + tests.length + " failed" : "all " + tests.length + " passed");
process.exit(failed ? 1 : 0);
