// Tasks and paths (step 6b): decisions with numbers instead of a feeling only.
// No DOM here, so that it can be tested on the computer (tests/task_test.js).
//
// One list of tasks serves two things (README, “Tasks and paths”):
//   task with protocol  the tool sets up a situation and a goal, the person
//                  reaches it with the keys, the Recorder counts turns,
//                  presses, seconds and mistakes
//   path           the tool finds the shortest way to the same goal in every
//                  structure file by itself (solve) and can play it on the
//                  matrix, so that A and B are compared step by step
//
// A task:
//   id, label      the label is what the tool shows, not a text of the device
//   situation      in words: where the person starts
//   setup(sim, nav, t)  makes the situation on a fresh simulated device and
//                  navigator. May return a context the goal compares with
//   goal(sim, nav, ctx)  true when the task is done
//
// Mistakes (both in the protocol and for the path):
//   end stop       a turn against the end of the row
//   empty press    a press that did nothing (a page without a button, E61)
//   other trigger  a press that sent a command to the device and did not
//                  reach the goal (e.g. “Seen” when “Stop fogger” was asked).
//                  A path never contains one: the search does not go on
//                  after it
"use strict";

HMI.tasks = (function () {
  const MIN = 60e3;

  // Turns the display on as the escalation does: an alarm 5 min after its
  // raising (alarms, “Times per level”, FW-A03). Placeholder times of device_sim.js.
  function escalateToMatrix(sim, nav, t) {
    sim.skip(HMI.DeviceSim.ESCALATION.alarm.matrix + 2000, t);
    nav.tick(t);
  }
  // A display that is on with the first page of the carousel, as after waking.
  function awake(nav, t) { nav.beginInput(t); }

  const LIST = [
    {
      id: "ack_night", label: "Acknowledge the alarm, woken at night",
      situation: "Quiet hours. Alarm “Water in device” for 5 min, the matrix has just turned on by itself, nothing is selected (E62).",
      setup(sim, nav, t) { sim.setQuiet(true, t); sim.setAlarm("leak", t); escalateToMatrix(sim, nav, t); },
      goal: (sim) => !!sim.alarm && sim.alarm.acked,
    },
    {
      id: "ack_dark", label: "Acknowledge the warning, display dark",
      situation: "Warning “Temp. high”, the matrix is still dark. You walk up to the device.",
      setup(sim, nav, t) { sim.setAlarm("warning", t); },
      goal: (sim) => !!sim.alarm && sim.alarm.acked,
    },
    {
      id: "stop_fogger", label: "Stop the fogger at the leak",
      situation: "Alarm “Water in device”, the matrix is dark. Its second button stops the fogger (E156).",
      setup(sim, nav, t) { sim.setAlarm("leak", t); },
      goal: (sim) => sim.foggerStopped,
    },
    {
      id: "reenable", label: "Re-enable after the watchdog lockout",
      situation: "Watchdog lockout, the matrix is dark.",
      setup(sim) { sim.lockout = true; },
      goal: (sim) => !sim.lockout,
    },
    {
      id: "start_fog", label: "Start a fog session",
      situation: "Nothing going on, the matrix is dark.",
      setup() {},
      goal: (sim) => sim.is("action:fog"),
    },
    {
      id: "stop_fog", label: "Stop the running fog session",
      situation: "An automatic fog session runs, the matrix is dark (a running action keeps it dark).",
      setup(sim, nav, t) { sim.startAutomaticFog(t); },
      goal: (sim) => !sim.action,
    },
    {
      id: "start_maintenance", label: "Start the maintenance",
      situation: "Nothing going on, the matrix is dark.",
      setup() {},
      goal: (sim) => sim.is("maintenance"),
    },
    {
      id: "extend", label: "Extend the maintenance",
      situation: "Maintenance with 1:30 min left, after the advance warning. The maintenance page is home and shown.",
      setup(sim, nav, t) {
        sim.command("start_maintenance", t);
        sim.skip(HMI.DeviceSim.MAINTENANCE_MS - 90e3, t);
        nav.tick(t);
        return { until: sim.maintenanceUntil };
      },
      goal: (sim, nav, ctx) => sim.maintenanceUntil !== null && sim.maintenanceUntil > ctx.until,
    },
    {
      id: "end_maintenance", label: "End the maintenance",
      situation: "Maintenance with 20 min left. The maintenance page is home and shown.",
      setup(sim, nav, t) { sim.command("start_maintenance", t); sim.skip(10 * MIN, t); nav.tick(t); },
      goal: (sim) => !sim.is("maintenance"),
    },
    {
      id: "test_heater", label: "Turn on the heater in the component test",
      situation: "Maintenance just started, the maintenance page is shown.",
      setup(sim, nav, t) { sim.command("start_maintenance", t); nav.tick(t); },
      goal: (sim) => sim.testPart === "heater",
    },
    {
      id: "read_firmware", label: "Read the firmware version",
      situation: "Nothing going on, the display is on with the first page of the carousel.",
      setup(sim, nav, t) { awake(nav, t); },
      // By the page, not the row: in structure C the info is in the carousel.
      goal: (sim, nav) => nav.display === "on" && nav.focus.split("/")[1] === "firmware",
    },
  ];
  const byId = {};
  for (const k of LIST) byId[k.id] = k;

  // ---- what an input did ------------------------------------------------------
  const NAV_RESULTS = new Set(["wake", "endstop", "page", "focus", "nothing", "enter", "leave", "back"]);
  // A press that sent a command to the simulated device (not opening a row).
  function isCommand(result) { return typeof result === "string" && !NAV_RESULTS.has(result) && !result.startsWith("open:"); }

  const SIGNS = { right: "→", left: "←", press: "⏎" };

  // Applies a task to a simulated device and navigator at time t: its
  // situation, then one tick, so that the navigator follows it.
  function apply(task, sim, nav, t) {
    const ctx = task.setup(sim, nav, t) || {};
    nav.tick(t);
    return ctx;
  }

  // ---- protocol of one attempt ------------------------------------------------
  // Counts every input from the start of the task until the goal. Times are
  // on the clock of the prototype (clock.js): slow motion slows them down,
  // the time lapse does not (it runs only the device).
  class Recorder {
    constructor(task, structure, ctx, t0) {
      this.task = task;
      this.structure = structure;
      this.ctx = ctx;
      this.t0 = t0;
      this.firstAt = null;     // first input
      this.doneAt = null;
      this.turns = 0;
      this.presses = 0;
      this.endStops = 0;
      this.empty = 0;
      this.other = 0;          // other triggers
      this.inputs = [];        // "→", "←", "⏎"
      this.state = "running";  // "running", "done", "given up"
    }

    // kind: "turn" or "press", dir: +1/−1 for a turn, result: what the
    // navigator returned. Checks the goal right after the input.
    input(kind, dir, result, sim, nav, t) {
      if (this.state !== "running") return;
      if (this.firstAt === null) this.firstAt = t;
      if (kind === "turn") { this.turns++; this.inputs.push(dir > 0 ? SIGNS.right : SIGNS.left); }
      else { this.presses++; this.inputs.push(SIGNS.press); }
      if (result === "endstop") this.endStops++;
      if (result === "nothing") this.empty++;
      if (this.check(sim, nav, t)) return;
      if (isCommand(result)) this.other++;
    }

    // The goal can also be reached between inputs; called every frame.
    check(sim, nav, t) {
      if (this.state !== "running") return this.state === "done";
      if (!this.task.goal(sim, nav, this.ctx)) return false;
      this.state = "done";
      this.doneAt = t;
      return true;
    }

    giveUp(t) { if (this.state === "running") { this.state = "given up"; this.doneAt = t; } }

    mistakes() { return this.endStops + this.empty + this.other; }

    // Seconds from the first input to the goal, and before the first input.
    seconds(t) {
      const end = this.doneAt !== null ? this.doneAt : t;
      return this.firstAt === null ? 0 : (end - this.firstAt) / 1000;
    }
    readSeconds(t) { return ((this.firstAt !== null ? this.firstAt : t) - this.t0) / 1000; }

    // One line of the protocol, plain data, kept in the browser.
    entry(extra) {
      return Object.assign({
        task: this.task.id, structure: this.structure, state: this.state,
        turns: this.turns, presses: this.presses, seconds: +this.seconds(this.doneAt || this.t0).toFixed(1),
        read: +this.readSeconds(this.doneAt || this.t0).toFixed(1),
        endStops: this.endStops, empty: this.empty, other: this.other, inputs: this.inputs.join(""),
      }, extra || {});
    }
  }

  // "3 turns · 1 press"
  function countText(turns, presses) {
    return turns + (turns === 1 ? " turn" : " turns") + " · " + presses + (presses === 1 ? " press" : " presses");
  }

  // ---- paths --------------------------------------------------------------
  // Plays a sequence of inputs on a fresh device and navigator. The inputs
  // come STEP_MS apart, far below every timeout, so that only the structure
  // decides the way.
  const STEP_MS = 200;
  function simulate(structure, task, seq) {
    const sim = new HMI.DeviceSim();
    const nav = new HMI.Navigator(structure, sim, 0);
    let t = 1000;
    const ctx = apply(task, sim, nav, t);
    let last = null;
    const results = [];
    for (const c of seq) {
      t += STEP_MS;
      last = c === SIGNS.press ? nav.press(t) : nav.turn(c === SIGNS.right ? 1 : -1, t);
      nav.tick(t);
      results.push(last);
    }
    return { sim, nav, ctx, last, results };
  }

  // Everything that tells two situations apart for the search: where the
  // focus is, whether the display is on, and the state of the device.
  function stateKey(sim, nav) {
    const a = sim.alarm;
    return JSON.stringify([
      nav.row, nav.focus, nav.inside, nav.display, nav.stack.map((s) => s.row + ">" + s.focus),
      a ? [a.acked, sim.foggerStopped] : null, sim.lockout, sim.atoError,
      sim.maintenanceUntil === null ? null : sim.maintenanceUntil - sim.maintenanceStart,
      sim.action ? sim.action.id : null, sim.testPart,
    ]);
  }

  // The shortest sequence of inputs that reaches the goal, by a breadth-first
  // search over turns and presses: fewest inputs first, among them the one
  // found first (right before left before press). null if there is none
  // within maxInputs. A press that sends another command ends that branch.
  function solve(structure, task, maxInputs = 24) {
    const start = simulate(structure, task, []);
    if (task.goal(start.sim, start.nav, start.ctx)) return [];
    const seen = new Set([stateKey(start.sim, start.nav)]);
    let level = [[]];
    for (let n = 1; n <= maxInputs && level.length; n++) {
      const next = [];
      for (const seq of level) {
        for (const c of [SIGNS.right, SIGNS.left, SIGNS.press]) {
          const s = seq.concat(c);
          const r = simulate(structure, task, s);
          if (task.goal(r.sim, r.nav, r.ctx)) return s;
          if (isCommand(r.last)) continue;
          const k = stateKey(r.sim, r.nav);
          if (seen.has(k)) continue;
          seen.add(k);
          next.push(s);
        }
      }
      level = next;
    }
    return null;
  }

  // Counts of a path: turns, presses, and the first input that only wakes.
  function pathCounts(seq) {
    if (!seq) return null;
    const presses = seq.filter((c) => c === SIGNS.press).length;
    return { turns: seq.length - presses, presses, total: seq.length };
  }

  // What every input of a path does, in words, e.g. “→ wake · → Seen · ⏎ Seen”:
  // a turn names the station it lands on, a press the station it triggers.
  function describe(structure, task, seq) {
    if (!seq) return "";
    const r = simulate(structure, task, seq);
    const words = { wake: "wake", endstop: "end stop", nothing: "nothing", enter: "enter", leave: "leave" };
    const label = (nav) => { const st = nav.current(); return nav.fill(st.button ? st.button.label : st.page.title, 0); };
    return seq.map((c, i) => {
      const res = r.results[i];
      if (words[res]) return c + " " + words[res];
      // Replays up to this input, to name the station.
      const at = simulate(structure, task, c === SIGNS.press ? seq.slice(0, i) : seq.slice(0, i + 1)).nav;
      return c + " " + label(at);
    }).join(" · ");
  }

  // Paths of every task in every structure file, worked out once.
  const cache = {};
  function path(structureKey, taskId) {
    // The way to “Seen” depends on where a warning about a value is shown.
    const k = structureKey + "/" + taskId + "/" + (HMI.variants ? HMI.variants.get("alert_place") : "");
    if (!(k in cache)) cache[k] = solve(HMI.structures[structureKey], byId[taskId]);
    return cache[k];
  }

  return { LIST, byId, SIGNS, STEP_MS, apply, isCommand, Recorder, countText, simulate, stateKey, solve, pathCounts, path, describe };
})();
