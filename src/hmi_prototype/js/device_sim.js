// The simulated device behind the prototype: just enough state for the
// navigation to have something to show and to change. It is not the firmware
// and decides nothing about the device: values and times are placeholders or
// the starting values of the requirements named at each one.
//
// The navigation talks to it in three ways:
//   is(name)          condition of the structure file, e.g. "maintenance"
//   text(key)         fills a {placeholder} of a title, body or label
//   command(name, t)  a press on a button with "do": "<command>"
//
// Device time (step 6, scenarios): every method that gets a time gets the
// time of the clock of the prototype (clock.js) and turns it into the time of
// the device with at(). The device time runs faster in the time lapse
// (setLapse) and can jump (skip, skipToNext), so that one need not wait 28 min
// for the advance warning. The navigation, the timeout of the display and the
// motion stay on the clock: a page change still takes 200 ms at ×60.
// With the time lapse at ×1 and no jump, device time and clock are the same.
"use strict";

HMI.DeviceSim = class {
  constructor() {
    this.alarm = null;          // null or { level, title, body, second, acked }
    this.lockout = false;       // watchdog lockout (E195)
    this.atoError = false;      // ATO error (FW-S46)
    this.maintenanceUntil = null;
    this.maintenanceStart = null;
    this.action = null;         // null or { id, name, start, until }
    this.testPart = null;       // part of the component test that is on
    this.testUntil = null;      // parts that stop by themselves (dose, self-test)
    this.foggerStopped = false; // “Stop fogger” at the leak (E156)
    // Switch “Warning about a value” (variants.js): the status page of a
    // measured value shows the warning about it, there is no page of its own.
    this.alertOnValue = !!(HMI.variants && HMI.variants.get("alert_place") === "value");
    this.events = [];           // messages for the left column, with the time of day
    this.sounds = [];           // sounds the device makes by itself, { sound, t } on the clock

    // ---- device time and scenarios (step 6) ----
    this.lapse = 1;             // time lapse: device ms per ms of the clock
    this.skew = 0;              // device time minus clock time
    this.lastNow = null;        // clock time of the last call of at()
    this.t = 0;                 // current device time
    this.quiet = false;         // quiet hours (FW-O06), switched by hand
    this.dayStartAt = null;     // device time of the last day start
    this.fogPlan = false;       // automatic fog sessions after FW-O05
    this.fogSlot = null;
    this.maintenanceWarned = false;
    this.wakeRequest = false;   // the escalation turns the matrix on (taken by the navigator)
    this.temperature = 24.6;    // measured values, set in the left column
    this.conductivity = 412;
  }

  // Clock time of the prototype -> device time. Without a time it returns the
  // current device time. Called with the same clock time again it changes
  // nothing, so that nested calls do not count the time lapse twice.
  at(now) {
    if (now === undefined) return this.t;
    if (this.lastNow !== null && now < this.lastNow) return now + this.skew;
    if (this.lastNow !== null) this.skew += (now - this.lastNow) * (this.lapse - 1);
    this.lastNow = now;
    this.t = now + this.skew;
    return this.t;
  }

  static LAPSES = [1, 10, 60, 600];
  setLapse(f, now) { this.at(now); this.lapse = f; }
  skip(ms, now) { this.at(now); this.skew += ms; this.t += ms; }

  // Time of day of the device: starts at 14:00 (placeholder), so that the
  // quiet hours and the fog plan are reached with the time lapse.
  static TIME_OF_DAY_START = 14 * 3600e3;
  static DAY_MS = 24 * 3600e3;
  timeOfDay(now) { return (HMI.DeviceSim.TIME_OF_DAY_START + this.at(now)) % HMI.DeviceSim.DAY_MS; }
  clockText(now, seconds) {
    const ms = this.timeOfDay(now), h = Math.floor(ms / 3600e3), m = Math.floor(ms / 60e3) % 60;
    const pad = (n) => String(n).padStart(2, "0");
    return pad(h) + ":" + pad(m) + (seconds ? ":" + pad(Math.floor(ms / 1000) % 60) : "");
  }

  setQuiet(on, now) {
    const t = this.at(now);
    if (on === this.quiet) return;
    this.quiet = on;
    if (!on) this.dayStartAt = t;
    this.note(on ? "quiet hours begin" : "day starts, quiet hours end");
  }

  setFogPlan(on, now) {
    this.at(now);
    this.fogPlan = on;
    this.fogSlot = null;
    this.note(on ? "fog plan on: 10 min every 2 h" : "fog plan off");
  }

  // Alarms the left column of the tool can raise. Texts are examples from the glossary.
  static ALARMS = {
    warning: { level: "warning", title: "Temp. high", body: "28.4 °C", second: null, topic: "temperature", dir: "high" },
    ec: { level: "warning", title: "Conduct. high", body: "", second: null, topic: "conductivity", dir: "high" },
    leak: { level: "alarm", title: "Water in device", body: "", second: "Stop fogger" },
  };

  static ACTIONS = {
    fog: { name: "Fog", ms: 10 * 60e3 },        // FW-O05: 10 min (starting value)
    refill: { name: "Refill", ms: 60e3 },       // placeholder, runs until the sensor
    fertilize: { name: "Fertilize", ms: 15e3 }, // placeholder for one daily dose
  };

  static MAINTENANCE_MS = 30 * 60e3; // FW-S53: 30 min, +30 min each (starting values)
  static ADVANCE_WARNING_MS = 2 * 60e3; // FW-O08: 2 min before the end (starting value)
  static FOG_INTERVAL_MS = 2 * 3600e3;  // FW-O05: every 2 h from 00:00 (starting value)

  // Escalation after the table “Times per level, day and night” in
  // ux_design/alarms.md (FW-A03, starting values). Counted from the raising,
  // a warning from the day start if it came in the quiet hours.
  static ESCALATION = {
    alarm: { matrix: 5 * 60e3, piezo: 10 * 60e3, louder: 20 * 60e3, louderEvery: 5 * 60e3, pushEvery: 30 * 60e3 },
    warning: { matrix: 30 * 60e3, piezo: 2 * 3600e3 },
  };
  static TEST_DOSE_MS = 15e3;        // placeholder for one daily dose in the test
  static SELF_TEST_MS = 5e3;         // placeholder

  setAlarm(key, now) {
    const t = this.at(now);
    const a = HMI.DeviceSim.ALARMS[key];
    this.alarm = a ? Object.assign({ acked: false, raisedAt: t, done: {}, matrixOn: false }, a) : null;
    this.foggerStopped = false;
    this.note(a ? "alarm raised: " + a.title : "alarm cleared");
  }

  note(msg) {
    this.events.push(this.clockText() + "  " + msg);
    if (this.events.length > 200) this.events.shift();
  }

  sound(name) {
    this.sounds.push({ sound: name, t: this.lastNow === null ? 0 : this.lastNow });
    if (this.sounds.length > 20) this.sounds.shift();
  }

  // ---- escalation of a warning or an alarm (FW-A03) -------------------------
  // The steps of the current message, each { at, key, what }, in device time.
  // A warning in the quiet hours has none: everything waits for the day start,
  // only its yellow status pixels show at once (E218).
  escalationSteps() {
    const a = this.alarm;
    if (!a || a.acked) return [];
    const E = HMI.DeviceSim.ESCALATION;
    const steps = [];
    if (a.level === "alarm") {
      const e = E.alarm, t0 = a.raisedAt;
      for (let k = 0; k * e.pushEvery <= 12 * 3600e3; k++) steps.push({ at: t0 + k * e.pushEvery, key: "push" + k, what: k ? "push again" : "push" });
      steps.push({ at: t0 + e.matrix, key: "matrix", what: "matrix turns on", wake: true });
      steps.push({ at: t0 + e.piezo, key: "piezo", what: "piezo quietly", sound: "alarm, quiet" });
      for (let k = 0; e.louder + k * e.louderEvery <= 12 * 3600e3; k++) {
        steps.push({ at: t0 + e.louder + k * e.louderEvery, key: "louder" + k, what: "piezo louder", sound: "alarm, louder" });
      }
    } else {
      if (this.quiet) return [];
      const e = E.warning;
      const base = Math.max(a.raisedAt, this.dayStartAt === null ? -Infinity : this.dayStartAt);
      const at = "@" + base; // after a day start the steps count again
      steps.push({ at: base, key: "push" + at, what: base > a.raisedAt ? "push at the day start" : "push" });
      steps.push({ at: base + e.matrix, key: "matrix" + at, what: "matrix turns on", wake: true });
      steps.push({ at: base + e.piezo, key: "piezo" + at, what: "piezo quietly, never louder", sound: "warning, quiet" });
    }
    return steps.sort((x, y) => x.at - y.at);
  }

  // Whether the display stays on, and why (E64, E176, alarms “Times per
  // level”): a part of the component test, an alarm from its stage “matrix”
  // until “Seen”. warningHolds: the switch “Warning keeps the display on”.
  // The component test: E176.
  keepsAwake(warningHolds = true) {
    if (this.testPart !== null) return "a part of the test is on";
    const a = this.alarm;
    if (a && !a.acked && a.matrixOn && (a.level === "alarm" || warningHolds)) return a.level + " not seen";
    return null;
  }

  // One request of the escalation to turn the matrix on, taken once.
  takeWake() { const w = this.wakeRequest; this.wakeRequest = false; return w; }

  // The next thing the device does by itself, { at, what } in device time,
  // for the button “Next event”.
  nextEvent(now) {
    const t = this.at(now), list = [];
    if (this.maintenanceUntil !== null) {
      if (!this.maintenanceWarned) list.push({ at: this.maintenanceUntil - HMI.DeviceSim.ADVANCE_WARNING_MS, what: "advance warning of the maintenance" });
      list.push({ at: this.maintenanceUntil, what: "end of the maintenance" });
    }
    if (this.action) list.push({ at: this.action.until, what: "end of " + this.action.name });
    if (this.testUntil !== null) list.push({ at: this.testUntil, what: "end of the test part" });
    const a = this.alarm;
    for (const st of this.escalationSteps()) if (!a.done[st.key]) list.push({ at: st.at, what: a.title + ": " + st.what });
    if (this.fogPlan) {
      const I = HMI.DeviceSim.FOG_INTERVAL_MS, S = HMI.DeviceSim.TIME_OF_DAY_START;
      list.push({ at: (Math.floor((S + t) / I) + 1) * I - S, what: "fog session of the plan" });
    }
    const next = list.filter((e) => e.at > t).sort((x, y) => x.at - y.at)[0];
    return next || null;
  }

  // Jumps to lead ms before the next event, so that one sees it happen.
  skipToNext(now, lead = 3000) {
    const t = this.at(now), e = this.nextEvent(now);
    if (!e) return null;
    const ms = Math.max(0, e.at - lead - t);
    if (ms > 0) this.skip(ms, now);
    return e;
  }

  // ---- conditions -------------------------------------------------------
  is(name) {
    if (name[0] === "!") return !this.is(name.slice(1));
    const [key, arg] = name.split(":");
    switch (key) {
      case "alarm": return !!this.alarm;
      // Switch “Warning about a value” (alertOnValue): a warning or an alarm
      // about a measured value has no page of its own, the status page of
      // the value shows it. Every other alarm keeps its page.
      case "alarm_page": return !!this.alarm && !this.onValue();
      case "alert": return this.onValue() && this.alarm.topic === arg;
      case "alert_unacked": return this.onValue() && this.alarm.topic === arg && !this.alarm.acked;
      case "alert_acked": return this.onValue() && this.alarm.topic === arg && this.alarm.acked;
      case "alarm_unacked": return !!this.alarm && !this.alarm.acked;
      case "alarm_acked": return !!this.alarm && this.alarm.acked;
      case "alarm_second": return !!this.alarm && !!this.alarm.second && !this.foggerStopped;
      case "lockout": return this.lockout;
      case "ato_error": return this.atoError;
      case "maintenance": return this.maintenanceUntil !== null;
      case "action": return arg ? !!this.action && this.action.id === arg : !!this.action;
      case "test_on": return this.testPart === arg;
      default: throw new Error("unknown condition: " + name);
    }
  }

  onValue() { return !!this.alertOnValue && !!this.alarm && !!this.alarm.topic; }
  // The alert of a measured value for its status page: which way it is off
  // and the color of its level.
  alertOf(topic) {
    const a = this.alarm;
    return a && a.topic === topic ? { dir: a.dir || "high", color: a.level === "warning" ? "yellow" : "red" } : null;
  }

  // Remaining and total time of a clock, for the countdown bar (blocks.js).
  countdown(key, now) {
    now = this.at(now);
    if (key === "maintenance" && this.maintenanceUntil !== null) {
      return { left: Math.max(0, this.maintenanceUntil - now), total: this.maintenanceUntil - this.maintenanceStart };
    }
    if (key === "action" && this.action) {
      return { left: Math.max(0, this.action.until - now), total: this.action.until - this.action.start };
    }
    return null;
  }

  // Color of the status pixels (device_use, “Status pixels”): red for an
  // alarm and for what blocks a function until it is re-enabled on the device
  // (lockout, ATO error), yellow for a warning, else green. The colors of
  // lockout and ATO error follow their pagination dots, a choice of the
  // prototype (README).
  trafficLight() {
    if ((this.alarm && this.alarm.level === "alarm") || this.lockout || this.atoError) return "red";
    if (this.alarm) return "yellow";
    return "green";
  }

  // State of what one page shows, for the switch “Status color in the page”
  // (structure field “state”): "alarm" by the level of the alarm, "fault"
  // red (lockout, ATO error), a measured value yellow or red while an alarm
  // is about it (field “topic” of the alarm), else green.
  stateOf(name) {
    if (!name) return null;
    const lvl = (a) => (a.level === "warning" ? "yellow" : "red");
    if (name === "alarm") return this.alarm ? lvl(this.alarm) : null;
    if (name === "fault") return "red";
    return this.alarm && this.alarm.topic === name ? lvl(this.alarm) : "green";
  }

  // ---- texts ------------------------------------------------------------
  text(key, now) {
    now = this.at(now);
    const [k, arg] = key.split(":");
    switch (k) {
      case "alarm_title": return this.alarm ? this.alarm.title : "";
      case "alarm_body":
        if (!this.alarm) return "";
        return this.alarm.topic ? this.text(this.alarm.topic) : this.alarm.body;
      case "alarm_second": return this.alarm && this.alarm.second ? this.alarm.second : "";
      case "maintenance_left": return this.maintenanceUntil === null ? "" : HMI.DeviceSim.clock(this.maintenanceUntil - now);
      case "maintenance_state": return this.maintenanceUntil === null ? "" : "running";
      case "action_name": return this.action ? this.action.name : "";
      case "action_left": return this.action ? HMI.DeviceSim.clock(this.action.until - now) : "";
      case "action_state":
        if (this.action && this.action.id === arg) return "running " + HMI.DeviceSim.clock(this.action.until - now);
        if (this.maintenanceUntil !== null) return "not in maint.";
        return "";
      case "part_state": return this.testPart === arg ? "on" : "off";
      case "temperature": return this.temperature.toFixed(1) + " °C";
      case "conductivity": return Math.round(this.conductivity) + " uS/cm";
      case "level": return "sensor dry";
      case "leak": return "dry";
      case "connections": return "WiFi Matter ok";
      case "firmware": return "0.0.1 · 3d 4h";
      case "last_restart": return "power outage";
      default: return "{" + key + "}";
    }
  }

  // ---- commands ---------------------------------------------------------
  // Returns false when the device refused the command or it had nothing to
  // do (e.g. “Stop” without an action), so that no confirmation follows.
  command(name, now) { return this.run(name, this.at(now)); }

  // A command at a device time (command() and the device itself).
  run(name, now) {
    const [cmd, arg] = name.split(":");
    switch (cmd) {
      case "acknowledge":
        if (!this.alarm) return false;
        this.alarm.acked = true; this.note("acknowledged: sound and escalation stop");
        return;
      case "alarm_second": this.foggerStopped = true; this.note("fogger stopped"); return;
      case "clear_lockout": this.lockout = false; this.note("lockout re-enabled"); return;
      case "clear_ato_error": this.atoError = false; this.note("ATO error re-enabled"); return;
      case "start_maintenance":
        if (this.maintenanceUntil !== null) return false;
        this.maintenanceUntil = now + HMI.DeviceSim.MAINTENANCE_MS;
        this.maintenanceStart = now;
        this.maintenanceWarned = false;
        if (this.action) { this.note(this.action.name + " stopped by maintenance"); this.action = null; }
        this.note("maintenance started");
        return;
      case "extend_maintenance":
        // FW-O08: each extension gets a new advance warning.
        if (this.maintenanceUntil === null) return false;
        this.maintenanceUntil += HMI.DeviceSim.MAINTENANCE_MS; this.maintenanceWarned = false; this.note("maintenance +30 min");
        return;
      case "end_maintenance": this.endMaintenance("ended"); return;
      case "start_action": {
        // FW-O09: actions do not start in maintenance. One at a time in the simulation.
        if (this.maintenanceUntil !== null) { this.note("refused: not in maintenance"); return false; }
        if (this.action) { this.note("refused: " + this.action.name + " is running"); return false; }
        const a = HMI.DeviceSim.ACTIONS[arg];
        this.action = { id: arg, name: a.name, start: now, until: now + a.ms };
        this.note(a.name + " started");
        return;
      }
      case "stop_action":
        if (!this.action) return false;
        this.note(this.action.name + " stopped"); this.action = null;
        return;
      case "test_on": this.testPart = arg; this.testUntil = null; this.note(arg + " on"); return;
      case "test_dose": this.testPart = arg; this.testUntil = now + HMI.DeviceSim.TEST_DOSE_MS; this.note("one dose"); return;
      case "test_self": this.testPart = "self_test"; this.testUntil = now + HMI.DeviceSim.SELF_TEST_MS; this.note("self-test running"); return;
      case "test_off":
        if (!this.testPart) return false;
        this.note(this.testPart + " off"); this.testPart = null; this.testUntil = null;
        return;
      default: throw new Error("unknown command: " + name);
    }
  }

  endMaintenance(how) {
    if (this.maintenanceUntil === null) return;
    this.maintenanceUntil = null;
    this.maintenanceStart = null;
    this.run("test_off", this.t);
    this.note("maintenance " + how);
  }

  // Runs the clocks of the simulated device.
  tick(now) {
    now = this.at(now);
    if (this.maintenanceUntil !== null && !this.maintenanceWarned && now >= this.maintenanceUntil - HMI.DeviceSim.ADVANCE_WARNING_MS) {
      // FW-O08, E56: a soft tone, the page is not pulled over (E63).
      this.maintenanceWarned = true;
      this.note("advance warning: maintenance ends in 2 min");
      this.sound("advance warning");
    }
    if (this.maintenanceUntil !== null && now >= this.maintenanceUntil) this.endMaintenance("expired");
    if (this.action && now >= this.action.until) { this.note(this.action.name + " done"); this.action = null; }
    if (this.testUntil !== null && now >= this.testUntil) this.run("test_off", now);
    const a = this.alarm;
    for (const st of this.escalationSteps()) {
      if (st.at > now || a.done[st.key]) continue;
      a.done[st.key] = true;
      this.note(a.title + ": " + st.what);
      if (st.sound) this.sound(st.sound);
      if (st.wake) { a.matrixOn = true; this.wakeRequest = true; }
    }
    if (this.fogPlan) {
      // FW-O05: a session at every full interval from 00:00. A jump over
      // several slots starts one session, nothing is made up (FW-S03).
      const slot = Math.floor((HMI.DeviceSim.TIME_OF_DAY_START + now) / HMI.DeviceSim.FOG_INTERVAL_MS);
      if (this.fogSlot !== null && slot > this.fogSlot) this.autoFog(now);
      this.fogSlot = slot;
    }
  }

  // Makes a condition of the structure file hold, as far as the simulation
  // allows: the overview map uses it to open a page that does not exist in
  // the current situation. Each change is noted in the events.
  ensure(name, now) {
    this.at(now);
    if (this.is(name)) return;
    const neg = name[0] === "!";
    const [key, arg] = (neg ? name.slice(1) : name).split(":");
    if (neg) {
      if (key === "test_on") this.command("test_off", now);
      else if (key === "action") this.command("stop_action", now);
      else if (key === "maintenance") this.endMaintenance("ended");
      else throw new Error("cannot make hold: " + name);
      return;
    }
    switch (key) {
      case "alarm_page": this.setAlarm(this.alertOnValue ? "leak" : "warning"); return;
      case "alert": case "alert_unacked": case "alert_acked":
        this.alertOnValue = true;
        this.setAlarm(arg === "conductivity" ? "ec" : "warning");
        if (key === "alert_acked") this.command("acknowledge", now);
        return;
      case "alarm": case "alarm_unacked": this.setAlarm(this.alarm ? (this.alarm.second ? "leak" : "warning") : "warning"); return;
      case "alarm_acked": if (!this.alarm) this.setAlarm("warning"); this.command("acknowledge", now); return;
      case "alarm_second": this.setAlarm("leak"); return;
      case "lockout": this.lockout = true; this.note("watchdog lockout"); return;
      case "ato_error": this.atoError = true; this.note("ATO error"); return;
      case "maintenance": this.command("start_maintenance", now); return;
      case "action":
        // Actions do not run in maintenance (FW-O09): the maintenance ends first.
        if (this.maintenanceUntil !== null) this.endMaintenance("ended for the action");
        if (this.action) this.command("stop_action", now);
        this.command("start_action:" + (arg || "fog"), now);
        return;
      case "test_on": this.command("test_on:" + arg, now); return;
      default: throw new Error("cannot make hold: " + name);
    }
  }

  // A state in which every page of the structure exists, for the pictures of
  // the overview map. Not a real situation: an action and the maintenance
  // never run at the same time on the device (FW-O09).
  static example(now) {
    const s = new HMI.DeviceSim();
    s.setAlarm("leak", now);
    s.lockout = true;
    s.atoError = true;
    // Clocks a third run, so that the countdown bar shows a part of it.
    s.maintenanceStart = now - HMI.DeviceSim.MAINTENANCE_MS / 3;
    s.maintenanceUntil = s.maintenanceStart + HMI.DeviceSim.MAINTENANCE_MS;
    s.action = { id: "fog", name: "Fog", start: now - HMI.DeviceSim.ACTIONS.fog.ms / 3 };
    s.action.until = s.action.start + HMI.DeviceSim.ACTIONS.fog.ms;
    s.events = [];
    return s;
  }

  // Automatic fog session, started by the device itself (FW-O05).
  startAutomaticFog(now) { this.autoFog(this.at(now)); }
  autoFog(t) {
    if (this.maintenanceUntil !== null || this.action) return;
    this.run("start_action:fog", t);
  }
};

HMI.DeviceSim.clock = function (ms) {
  const s = Math.max(0, Math.ceil(ms / 1000));
  return Math.floor(s / 60) + ":" + String(s % 60).padStart(2, "0");
};
