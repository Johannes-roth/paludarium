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
const files = ["config.js", "structures/variant_a.js", "structures/variant_b.js", "structures/variant_c.js", "device_sim.js", "navigator.js"];

function fresh(structure = "a") {
  const sandbox = { console };
  sandbox.window = sandbox;
  vm.createContext(sandbox);
  for (const f of files) vm.runInContext(fs.readFileSync(path.join(root, f), "utf8"), sandbox, { filename: f });
  const HMI = sandbox.HMI;
  const sim = new HMI.DeviceSim();
  const nav = new HMI.Navigator(HMI.structures[structure], sim, 0);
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

// ---- overview map (step 3): the graph of the structure and opening at a station

test("every row except home is opened from somewhere, by the shortest way", () => {
  const x = fresh();
  const st = x.HMI.structures.a;
  const op = x.HMI.Navigator.openers(st);
  // JSON: arrays from the sandbox have a prototype of their own
  assert.strictEqual(JSON.stringify(Object.keys(op).sort()), JSON.stringify(Object.keys(st.rows).filter((r) => r !== st.home.row).sort()));
  assert.strictEqual(op.menu.station, "carousel/menu");
  assert.strictEqual(op.test.station, "carousel/maintenance/test");
  assert.strictEqual(op.info.station, "menu/info");
  assert.strictEqual(x.HMI.Navigator.pathTo(st, "info").map((o) => o.station).join(" > "), "carousel/menu > menu/info");
});

test("the conditions of a station include those on the way there", () => {
  const x = fresh();
  const c = x.HMI.Navigator.conditionsFor(x.HMI.structures.a, "test/heater/switch");
  assert.ok(c.includes("maintenance"), "the test row and the maintenance page need the maintenance");
  assert.strictEqual(x.HMI.Navigator.conditionsFor(x.HMI.structures.a, "info/firmware").length, 0);
});

test("every condition of the structure can be made to hold by the simulated device", () => {
  const x = fresh();
  const conds = new Set();
  for (const row of Object.values(x.HMI.structures.a.rows)) {
    if (row.when) conds.add(row.when);
    for (const p of row.pages) {
      if (p.when) conds.add(p.when);
      for (const b of p.buttons || []) if (b.when) conds.add(b.when);
    }
  }
  for (const c of conds) {
    const sim = new x.HMI.DeviceSim();
    if (c[0] === "!") sim.ensure(c.slice(1), 0); // start from the opposite
    sim.ensure(c, 0);
    assert.ok(sim.is(c), "does not hold after ensure: " + c);
  }
});

test("every page exists in the example state of the map", () => {
  const x = fresh();
  const sim = x.HMI.DeviceSim.example(0);
  const nav = new x.HMI.Navigator(x.HMI.structures.a, sim, 0);
  for (const [rowId, row] of Object.entries(x.HMI.structures.a.rows)) {
    assert.ok(nav.rowAvailable(rowId), rowId);
    assert.strictEqual(nav.pages(rowId).length, row.pages.length, rowId);
  }
});

test("opening at a station fills the way back, “Back” walks it", () => {
  const x = fresh();
  x.step();
  x.nav.openAt("info/firmware", x.t);
  assert.strictEqual(x.nav.display, "on");
  assert.strictEqual(x.nav.focus, "info/firmware");
  x.turn(-1, 2); // to “Back”
  assert.strictEqual(x.nav.focus, "info/back");
  x.press();
  assert.strictEqual(x.nav.focus, "menu/info", "back to where info is opened");
  x.turn(-1, 5); x.press();
  assert.strictEqual(x.nav.focus, "carousel/menu");
});

test("opening the component test from the map leaves the part on when asked, and leaving switches it off (E65)", () => {
  const x = fresh();
  x.step();
  for (const c of x.HMI.Navigator.conditionsFor(x.HMI.structures.a, "test/heater/switch").concat(["test_on:heater"])) x.sim.ensure(c, x.t);
  x.nav.openAt("test/heater/switch", x.t);
  assert.strictEqual(x.sim.testPart, "heater");
  assert.strictEqual(x.nav.stack[0].focus, "carousel/maintenance/test");
  x.turn(1); x.turn(1); // on to the next page
  assert.strictEqual(x.sim.testPart, null);
});

test("status line: the focus chain names pages and buttons and marks the focus", () => {
  const x = fresh();
  x.sim.setAlarm("leak");
  x.wake();
  const chain = x.nav.chainView(x.t);
  assert.strictEqual(JSON.stringify(chain.slice(0, 3).map((s) => s.label)), JSON.stringify(["Water in device", "Seen", "Stop fogger"]));
  assert.strictEqual(JSON.stringify(chain.slice(0, 3).map((s) => s.button)), JSON.stringify([false, true, true]));
  assert.strictEqual(chain.filter((s) => s.focus).length, 1);
  assert.strictEqual(chain.find((s) => s.focus).id, x.nav.focus);
});

test("status line: what the timeout does next (E64, E176)", () => {
  const x = fresh();
  assert.strictEqual(x.nav.timeoutView(x.t).state, "dark");
  x.wake();
  x.wait(5000);
  const v = x.nav.timeoutView(x.t);
  assert.strictEqual(v.state, "on");
  assert.ok(Math.abs(v.ms - 10000) <= 200, "about 10 s left: " + v.ms);
  x.sim.command("start_maintenance", x.t);
  x.step();
  assert.strictEqual(x.nav.timeoutView(x.t).state, "home", "away from the maintenance page it goes home");
  x.wait(15000);
  assert.strictEqual(x.nav.focus, "carousel/maintenance");
  assert.strictEqual(x.nav.timeoutView(x.t).why, "maintenance page is home");
  x.nav.openAt("test/heater/switch", x.t);
  x.press();
  assert.strictEqual(x.nav.timeoutView(x.t).state, "held", "a part of the test is on");
});

// ---- structure B: enter a page with a press (user, 13.11.2026) -------------

test("B: turning goes from page to page, never over the buttons", () => {
  const x = fresh("b");
  x.sim.setAlarm("warning");
  x.wake();
  assert.strictEqual(x.nav.focus, "carousel/alarm");
  x.turn(1);
  assert.strictEqual(x.nav.focus, "carousel/temperature", "the button “Seen” is skipped");
  assert.ok(x.nav.chainView(x.t).every((s) => !s.button));
});

test("B: a press enters the page, turning stays inside, a press on the title leaves it", () => {
  const x = fresh("b");
  x.sim.setAlarm("leak");
  x.wake();
  x.press();
  assert.strictEqual(x.nav.focus, "carousel/alarm/seen", "entered: the focus on the first button");
  assert.strictEqual(x.nav.view(x.t).inside, true);
  assert.strictEqual(x.nav.view(x.t).paginationAlpha, 0, "no pagination inside the page");
  x.turn(1);
  assert.strictEqual(x.nav.focus, "carousel/alarm/second");
  x.turn(1);
  assert.strictEqual(x.lastSound(), "end stop", "end stop after the last button, no next page");
  x.turn(-1, 2);
  assert.strictEqual(x.nav.focus, "carousel/alarm", "the title is the first station inside");
  assert.strictEqual(x.nav.view(x.t).titleFocus, true);
  x.turn(-1);
  assert.strictEqual(x.lastSound(), "end stop");
  x.press();
  assert.strictEqual(x.nav.inside, null, "left the page");
  x.turn(1);
  assert.strictEqual(x.nav.focus, "carousel/temperature", "turning goes over the pages again");
});

test("B: a press on a page without buttons does nothing, one with “do” triggers directly", () => {
  const x = fresh("b");
  x.wake();
  x.press();
  assert.strictEqual(x.nav.inside, null);
  x.turn(1, 5);
  x.press();
  assert.strictEqual(x.nav.row, "menu", "the menu opens with one press as in A");
});

test("B: “Fog” is a title with “Start”, two presses start it, the focus stays on “Stop”", () => {
  const x = fresh("b");
  x.wake();
  x.turn(1, 5);
  x.press();
  assert.strictEqual(x.nav.focus, "menu/fog");
  x.press();
  assert.strictEqual(x.nav.focus, "menu/fog/go");
  assert.ok(!x.sim.action, "entering starts nothing");
  x.press();
  assert.strictEqual(x.sim.action.id, "fog");
  assert.strictEqual(x.nav.focus, "menu/fog/go");
  assert.strictEqual(x.nav.view(x.t).buttons[0].label, "Stop");
  x.press();
  assert.strictEqual(x.sim.action, null);
});

test("B: when the last button goes, the page is left by itself; “Back” and the timeout leave it too", () => {
  const x = fresh("b");
  x.sim.setAlarm("warning");
  x.wake();
  x.press();
  x.press(); // “Seen”: the button becomes inert, nothing is left to reach
  assert.strictEqual(x.nav.inside, null);
  assert.strictEqual(x.nav.focus, "carousel/alarm");
  x.press();
  assert.strictEqual(x.nav.inside, null, "a page with only an inert button is not entered");
  x.sim.lockout = true;
  x.press(); x.turn(1); x.press(); // to the lockout, enter
  assert.strictEqual(x.nav.focus, "carousel/lockout/reenable");
  x.wait(20000);
  assert.strictEqual(x.nav.inside, null, "the timeout goes home");
});

test("B: the overview map can open every station, buttons inside their page", () => {
  const x = fresh("b");
  const st = x.HMI.structures.b;
  for (const rowId of Object.keys(st.rows)) for (const p of st.rows[rowId].pages) {
    for (const station of [rowId + "/" + p.id].concat((p.buttons || []).filter((b) => !b.inert).map((b) => rowId + "/" + p.id + "/" + b.id))) {
      const sim = new x.HMI.DeviceSim(), nav = new x.HMI.Navigator(st, sim, 0);
      for (const c of x.HMI.Navigator.conditionsFor(st, station)) sim.ensure(c, 0);
      nav.openAt(station, 0);
      assert.strictEqual(nav.focus, station, station);
      assert.strictEqual(!!nav.inside, station.split("/").length === 3, station);
    }
  }
});

// ---- feedback of 15.11.2026: a warning on the page of its value, structure C ----

test("warning about a value, “On the value page”: no page of its own, the status page stands at the far left with “Seen”", () => {
  const x = fresh();
  x.sim.alertOnValue = true;
  x.sim.setAlarm("warning", 0);
  x.wake();
  assert.strictEqual(x.nav.focus, "carousel/temperature", "waking shows the most important page (E62)");
  const ids = x.nav.pages("carousel").map((p) => p.id);
  assert.ok(!ids.includes("alarm"), "no alarm page");
  assert.strictEqual(ids[0], "temperature");
  const v = x.nav.view(x.t);
  assert.strictEqual(v.title, "Temperature", "the title stays");
  assert.strictEqual(JSON.stringify(v.alert), JSON.stringify({ dir: "high", color: "yellow" }));
  assert.strictEqual(v.prevPage, false);
  x.turn(1);
  assert.strictEqual(x.nav.focus, "carousel/temperature/seen");
  x.press();
  assert.ok(x.sim.alarm.acked);
  assert.strictEqual(x.nav.focus, "carousel/temperature", "“Seen” is no station any more (E63)");
  assert.ok(x.nav.view(x.t).buttons[0].inert);
  assert.ok(x.nav.view(x.t).alert, "acknowledging changes only the button, never the information (E63)");
});

test("“On the value page”: the page moves to the far left, the focus stays on what one looks at (E63)", () => {
  const x = fresh();
  x.sim.alertOnValue = true;
  x.sim.lockout = true;
  x.wake();
  x.turn(1, 3); // lockout → Re-enable → temperature → conductivity
  assert.strictEqual(x.nav.focus, "carousel/conductivity");
  x.sim.setAlarm("ec", x.t);
  x.step();
  assert.strictEqual(x.nav.focus, "carousel/conductivity");
  assert.strictEqual(x.nav.pages("carousel").map((p) => p.id).slice(0, 3).join(" "), "conductivity lockout temperature");
  assert.strictEqual(x.nav.view(x.t).pageIndex, 0);
  x.sim.setAlarm("", x.t);
  x.step();
  assert.strictEqual(x.nav.focus, "carousel/conductivity");
  assert.strictEqual(x.nav.view(x.t).pageIndex, 2, "back at its place");
  assert.strictEqual(x.nav.view(x.t).alert, null);
});

test("“On the value page”: an alarm that is about no value keeps its own page; with “Own page” nothing changes", () => {
  let x = fresh();
  x.sim.alertOnValue = true;
  x.sim.setAlarm("leak", 0);
  x.wake();
  assert.strictEqual(x.nav.focus, "carousel/alarm");
  x = fresh();
  x.sim.setAlarm("warning", 0);
  x.wake();
  assert.strictEqual(x.nav.focus, "carousel/alarm");
  x.turn(1, 2);
  assert.strictEqual(x.nav.focus, "carousel/temperature");
  assert.strictEqual(x.nav.view(x.t).alert, null);
  assert.strictEqual(x.nav.view(x.t).buttons.length, 0);
});

test("chevrons: the view says whether there is a page to turn to, and the last turn", () => {
  const x = fresh();
  x.wake();
  let v = x.nav.view(x.t);
  assert.strictEqual(JSON.stringify([v.prevPage, v.nextPage, v.lastTurn]), "[false,true,null]");
  x.turn(1);
  v = x.nav.view(x.t);
  assert.strictEqual(JSON.stringify([v.prevPage, v.nextPage, v.lastTurn]), JSON.stringify([true, true, { dir: 1, t: x.t }]));
  x.turn(1);
  assert.strictEqual(x.nav.view(x.t).nextPage, false, "the menu is the right end stop");
});

test("C: B with two groups, “Actions” and “Info” are opened from the carousel, “Info” at the right end stop", () => {
  const x = fresh("c");
  const st = x.HMI.structures.c;
  assert.ok(st.enter, "a further development of B: a press enters a page");
  assert.ok(Object.values(st.rows).every((r) => r.level <= 2), "nothing is deeper than level 2 (E60)");
  assert.strictEqual(x.nav.pages("carousel").map((p) => p.id).join(" "), "temperature conductivity menu info");
  assert.strictEqual(x.nav.pages("menu").map((p) => p.id).join(" "), "back fog refill fertilize start_maintenance");
  assert.strictEqual(x.nav.pages("info").map((p) => p.id).join(" "), "back connections firmware last_restart");
  x.wake();
  x.turn(1, 2);
  assert.strictEqual(x.nav.view(x.t).title, "Actions");
  x.press();
  assert.strictEqual(x.nav.focus, "menu/fog", "preselection (E62)");
  // Like B: “Fog” is a page with the button “Start”, entered with a press.
  let v = x.nav.view(x.t);
  assert.strictEqual(v.buttons.map((b) => b.label).join(" "), "Start");
  x.press();
  assert.strictEqual(x.nav.focus, "menu/fog/go");
  x.press();
  assert.ok(x.sim.is("action:fog"));
  // Back to the carousel, on to “Info” at the right end stop.
  x.nav.openAt("carousel/menu", x.t);
  x.turn(1);
  assert.strictEqual(x.nav.view(x.t).title, "Info");
  x.turn(1);
  assert.strictEqual(x.lastSound(), "end stop");
  x.press();
  assert.strictEqual(x.nav.focus, "info/connections");
  x.turn(-1); x.press();
  assert.strictEqual(x.nav.focus, "carousel/info", "“Back” leads to the page that opened the row");
  // A and B are untouched by C.
  for (const k of ["a", "b"]) {
    assert.strictEqual(x.HMI.structures[k].rows.info.level, 3);
    assert.strictEqual(x.HMI.structures[k].rows.carousel.pages.find((p) => p.id === "menu").title, "Menu");
    assert.ok(x.HMI.structures[k].rows.menu.pages.some((p) => p.id === "info"));
  }
});

let failed = 0;
for (const { name, fn } of tests) {
  try { fn(); console.log("ok   " + name); }
  catch (e) { failed++; console.log("FAIL " + name + "\n     " + e.message); }
}
console.log(failed ? failed + " of " + tests.length + " failed" : "all " + tests.length + " passed");
process.exit(failed ? 1 : 0);
