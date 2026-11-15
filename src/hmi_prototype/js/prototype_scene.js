// The click prototype, the tab “Click-through”. It draws what the
// navigator says with the building blocks of blocks.js, placed in the zones
// of the page template (layout.js), in the variants chosen under “Variants”
// (variants.js). Every move is animated by motion.js (step 5): the page is
// drawn into a picture of its own, which the transition puts onto the matrix,
// then what is on every page is drawn over it.
//
// Tasks and paths (step 6b, tasks.js): a task starts on a fresh simulated
// device in its situation, and every input of the person goes into its
// protocol (task). A path plays the shortest way of the task on the matrix,
// one input every PLAY_STEP_MS on the clock, so that slow motion and pause
// apply to it too (play). An input of the person stops a path.
"use strict";

HMI.scenes = HMI.scenes || {};

HMI.scenes.prototype = class {
  static label = "Prototype (navigation)";

  constructor() {
    this.sim = new HMI.DeviceSim();
    this.variant = Object.keys(HMI.structures)[0];
    this.nav = new HMI.Navigator(HMI.structures[this.variant], this.sim, HMI.clock.now());
    this.applyTiming();
    // The timeout and the times of the motion are design options in the right column (variants.js).
    HMI.variants.onChange(() => this.applyTiming());
    this.motion = new HMI.motion.Engine();
    this.ui = null;
    this.lastFrame = null;     // zones, template and overflow of the last frame, for the zone grid
    this.task = null;          // HMI.tasks.Recorder of the running or last task
    this.play = null;          // path being played: { seq, i, next }
  }

  static PLAY_FIRST_MS = 1200; // the situation is seen before the first input of a path
  static PLAY_STEP_MS = 700;   // between two inputs of a path

  applyTiming() {
    const V = HMI.variants, n = this.nav;
    n.timeoutMs = Number(V.get("timeout")) * 1000;
    n.fadeMs = Number(V.get("wake_out_ms"));
    n.pagInMs = Number(V.get("pag_in_ms"));
    n.pagHoldMs = Number(V.get("pag_hold_ms"));
    n.pagOutMs = Number(V.get("pag_out_ms"));
    n.warningHolds = V.get("warning_awake") === "yes";
    this.sim.alertOnValue = V.get("alert_place") === "value";
  }

  turn(dir) { this.input("turn", dir); }
  press() { this.input("press", 0); }

  // An input of the person, or of a path being played (byPath).
  input(kind, dir, byPath) {
    const now = HMI.clock.now();
    if (this.play && !byPath) this.stopPlay();
    const r = kind === "turn" ? this.nav.turn(dir, now) : this.nav.press(now);
    if (this.task) this.task.input(kind, dir, r, this.sim, this.nav, now);
    return r;
  }

  // ---- tasks and paths (step 6b) ---------------------------------------------
  // Starts a task in the structure shown: a fresh simulated device in the
  // situation of the task (the measured values are kept), the display as
  // the situation says. With play the tool plays its shortest way.
  startTask(id, play) {
    const now = HMI.clock.now();
    const task = HMI.tasks.byId[id];
    const old = this.sim;
    this.sim = new HMI.DeviceSim();
    this.sim.temperature = old.temperature;
    this.sim.conductivity = old.conductivity;
    this.sim.note((play ? "path " + this.variant.toUpperCase() + ": " : "task: ") + task.label);
    this.nav = new HMI.Navigator(HMI.structures[this.variant], this.sim, now);
    this.applyTiming();
    this.motion.reset();
    const ctx = HMI.tasks.apply(task, this.sim, this.nav, now);
    this.task = new HMI.tasks.Recorder(task, this.variant, ctx, now);
    this.task.played = !!play;
    this.play = play ? { seq: HMI.tasks.path(this.variant, id) || [], i: 0, next: now + HMI.scenes.prototype.PLAY_FIRST_MS } : null;
  }

  stopTask() {
    if (this.task) this.task.giveUp(HMI.clock.now());
    this.play = null;
  }
  stopPlay() { if (this.play) { this.play = null; if (this.task) this.task.giveUp(HMI.clock.now()); } }

  // Called every frame: the next input of a path, and the goal of the task.
  tickTask(t) {
    const p = this.play;
    if (p && t >= p.next) {
      if (p.i < p.seq.length) {
        const c = p.seq[p.i++];
        const S = HMI.tasks.SIGNS;
        this.input(c === S.press ? "press" : "turn", c === S.left ? -1 : 1, true);
        p.next = t + HMI.scenes.prototype.PLAY_STEP_MS;
      }
      if (p.i >= p.seq.length) this.play = null;
    }
    if (this.task) this.task.check(this.sim, this.nav, t);
  }

  // The last sound, of the navigation (E66) or of the device by itself
  // (advance warning, escalation).
  status() {
    const a = this.nav.sounds[this.nav.sounds.length - 1], b = this.sim.sounds[this.sim.sounds.length - 1];
    const last = !a ? b : !b ? a : (b.t > a.t ? b : a);
    return "sound " + (last ? last.sound : "–");
  }

  // ---- panels of the tool --------------------------------------------------
  // Left column: what the device does by itself, and its events. The
  // timeout of the display is a design option on the right (variant_panel.js).
  mountLeft(col) {
    const u = HMI.ui;
    const now = () => HMI.clock.now();
    this.ui = {};

    // Tasks and paths on top: a task sets up the situation below (task_panel.js).
    if (HMI.taskPanel) HMI.taskPanel.mount(col, this);

    // Time of the device (step 6): time lapse and jumps run only the device,
    // the navigation and the motion stay in real time (device_sim.js).
    const time = u.section("situation_time", "Time", true);
    this.ui.clock = u.el("div", "sim-clock");
    time.body.appendChild(this.ui.clock);
    this.ui.lapse = u.segmented(HMI.DeviceSim.LAPSES.map((f) => ({ value: String(f), label: "×" + f, title: f === 1 ? "Real time" : "The device runs " + f + " times as fast, the navigation and the motion do not" })),
      String(this.sim.lapse), (v) => this.sim.setLapse(+v, now()));
    time.body.appendChild(u.field("Time lapse", this.ui.lapse, "Pause (P) stops the device too"));
    const jumps = u.el("div", "btn-row");
    jumps.appendChild(u.button("+1 min", () => this.sim.skip(60e3, now())));
    jumps.appendChild(u.button("+10 min", () => this.sim.skip(10 * 60e3, now())));
    this.ui.next = u.button("Next event ›", () => {
      const e = this.sim.skipToNext(now());
      if (!e) this.sim.note("no event ahead");
    });
    jumps.appendChild(this.ui.next);
    time.body.appendChild(jumps);
    this.ui.quiet = u.toggle("Quiet hours", false, (v) => this.sim.setQuiet(v, now()));
    this.ui.quiet.title = "On: the quiet hours begin (FW-O06). Off: the day starts";
    time.body.appendChild(this.ui.quiet);
    this.ui.fogPlan = u.toggle("Fog plan, 10 min every 2 h", false, (v) => this.sim.setFogPlan(v, now()));
    this.ui.fogPlan.title = "Automatic fog sessions at 00:00, 02:00 … 22:00 (FW-O05)";
    time.body.appendChild(this.ui.fogPlan);
    col.appendChild(time.el);
    this.ui.timeSection = time;

    const vals = u.section("situation_values", "Measured values", false);
    this.ui.temp = u.slider("Temperature", { min: 150, max: 350, value: Math.round(this.sim.temperature * 10) }, (n) => (n / 10).toFixed(1) + " °C", (n) => { this.sim.temperature = n / 10; });
    this.ui.ec = u.slider("Conductivity", { min: 0, max: 1500, step: 10, value: this.sim.conductivity }, (n) => n + " uS/cm", (n) => { this.sim.conductivity = n; });
    vals.body.appendChild(this.ui.temp);
    vals.body.appendChild(this.ui.ec);
    vals.body.appendChild(u.el("p", "note", "Only what the pages show. A warning is raised by hand above, the device decides nothing here."));
    col.appendChild(vals.el);
    this.ui.valSection = vals;

    const err = u.section("situation_errors", "Alarms and errors", true);
    this.ui.alarm = u.segmented([
      { value: "", label: "None" },
      { value: "warning", label: "Warn T", title: "Warning “Temp. high”, about the temperature" },
      { value: "ec", label: "Warn EC", title: "Warning “Conduct. high”, about the conductivity" },
      { value: "leak", label: "Alarm", title: "Alarm “Water in device”, with a second button" },
    ], "", (v) => this.sim.setAlarm(v, now()));
    err.body.appendChild(u.field("Alarm", this.ui.alarm, "Warnings “Temp. high” and “Conduct. high” · alarm “Water in device”"));
    this.ui.lockout = u.toggle("Watchdog lockout", false, (v) => { this.sim.lockout = v; this.sim.note(v ? "watchdog lockout" : "lockout cleared"); });
    this.ui.ato = u.toggle("ATO error", false, (v) => { this.sim.atoError = v; this.sim.note(v ? "ATO error" : "ATO error cleared"); });
    err.body.appendChild(this.ui.lockout);
    err.body.appendChild(this.ui.ato);
    col.appendChild(err.el);
    this.ui.errSection = err;

    const self = u.section("situation_device", "Device by itself", true);
    self.body.appendChild(u.button("Automatic fog session starts", () => this.sim.startAutomaticFog(now())));
    this.ui.maint = u.button("Start maintenance from the web app", () => {
      if (this.sim.is("maintenance")) this.sim.endMaintenance("ended in the web app");
      else this.sim.command("start_maintenance", now());
    });
    self.body.appendChild(this.ui.maint);
    col.appendChild(self.el);
    this.ui.selfSection = self;

    const ev = u.section("situation_events", "Events", true);
    this.ui.log = u.el("pre", "log");
    ev.body.appendChild(this.ui.log);
    col.appendChild(ev.el);
  }

  // Right column, section “Variants”: what can be switched for comparison.
  mountVariants(body) {
    const u = HMI.ui;
    const keys = Object.keys(HMI.structures);
    const opts = keys.map((k) => ({ value: k, label: HMI.structures[k].label }));
    this.ui.variant = keys.length <= 3 && keys.length > 1
      ? u.segmented(opts.map((o) => ({ value: o.value, label: o.value.toUpperCase(), title: o.label })), this.variant, (v) => this.setVariant(v))
      : u.select(opts, this.variant, (v) => this.setVariant(v));
    body.appendChild(u.field("Structure", this.ui.variant, keys.length > 1 ? undefined : "A second structure is a second file in js/structures/"));
  }

  variantSummary() {
    return "structure " + this.variant.toUpperCase();
  }

  syncPanel() {
    const u = this.ui;
    if (!u || !u.log) return;
    const sim = this.sim;
    const clockT = sim.clockText(undefined, true) + (sim.quiet ? " · quiet hours" : "");
    if (u.clock.textContent !== clockT) u.clock.textContent = clockT;
    u.lapse.set(String(sim.lapse));
    u.quiet.set(sim.quiet);
    u.fogPlan.set(sim.fogPlan);
    const nx = sim.nextEvent();
    const nt = nx ? "Next: " + nx.what + ", in " + HMI.DeviceSim.clock(nx.at - sim.t) : "Nothing the device does by itself ahead";
    if (u.next.title !== nt) u.next.title = nt;
    u.next.disabled = !nx;
    u.timeSection.setSummary(sim.clockText() + (sim.lapse !== 1 ? " · ×" + sim.lapse : "") + (sim.quiet ? " · quiet" : ""));
    u.valSection.setSummary(sim.text("temperature") + " · " + sim.text("conductivity"));
    u.lockout.set(this.sim.lockout);
    u.ato.set(this.sim.atoError);
    // The alarm can also come from the overview map: the switch follows it.
    const A = HMI.DeviceSim.ALARMS;
    u.alarm.set(this.sim.alarm ? Object.keys(A).find((k) => A[k].title === this.sim.alarm.title) || "" : "");
    const errs = [];
    if (this.sim.alarm) errs.push(this.sim.alarm.level);
    if (this.sim.lockout) errs.push("lockout");
    if (this.sim.atoError) errs.push("ATO");
    u.errSection.setSummary(errs.join(" · ") || "none");
    const maint = this.sim.is("maintenance");
    const t = maint ? "End maintenance from the web app" : "Start maintenance from the web app";
    if (u.maint.textContent !== t) u.maint.textContent = t;
    const busy = [];
    if (maint) busy.push("maintenance");
    if (this.sim.action) busy.push(this.sim.action.name.toLowerCase());
    u.selfSection.setSummary(busy.join(" · ") || "idle");
    if (HMI.taskPanel) HMI.taskPanel.sync(this, HMI.clock.now());
    const log = this.sim.events.slice(-12).join("\n");
    if (u.log.textContent !== log) u.log.textContent = log;
  }

  // For the status line under the matrix (app.js).
  statusView(now) {
    return { chain: this.nav.chainView(now), timeout: this.nav.timeoutView(now), row: this.nav.row, level: this.nav.st.rows[this.nav.row].level };
  }

  // Opens the prototype at a station of a structure, for the overview map.
  // What the station needs (e.g. an alarm) is made to hold in the simulated
  // device first. extra: further conditions, e.g. of a button that exists
  // only in one state (“Turn off”, “Seen” after acknowledging).
  openAt(variant, stationId, extra = []) {
    const now = HMI.clock.now();
    if (variant !== this.variant) this.setVariant(variant);
    this.task = null;
    this.play = null;
    const conds = HMI.Navigator.conditionsFor(this.nav.st, stationId).concat(extra);
    for (const c of conds) this.sim.ensure(c, now);
    this.nav.openAt(stationId, now);
  }

  // Switching the structure or opening a page from the map ends a task
  // without a line in the protocol: it would mix two structures.
  setVariant(key) {
    this.task = null;
    this.play = null;
    this.variant = key;
    this.nav = new HMI.Navigator(HMI.structures[key], this.sim, HMI.clock.now());
    this.applyTiming();
    this.motion.reset();
    if (this.ui && this.ui.variant) this.ui.variant.set(key);
  }

  // ---- drawing ------------------------------------------------------------
  draw(m, t) {
    this.nav.tick(t);
    this.tickTask(t);
    this.syncPanel();
    m.clear();
    const v = this.nav.view(t);
    const o = HMI.variants.snapshot();
    if (v.display === "dark") {
      this.drawIdle(m, t, o);
      this.motion.reset();
      this.lastFrame = { zones: HMI.layout.zonesFor(o), template: null, overflow: {} };
      return;
    }
    // The page into a picture of its own, the transition puts it onto the
    // matrix, then what is on every page over it.
    const S = HMI.scenes.prototype, mv = this.motion;
    mv.begin(t, v.row + "/" + v.page.id, this.nav.move, o);
    mv.cur.clear();
    const page = S.drawPage(mv.cur, v, this.sim, o, t, 1, { noMark: mv.gliding() });
    const level = mv.compose(m, t, o, {
      zones: page.zones, focusRect: page.focusRect, brightness: v.brightness,
      drawMark: (layer, r) => { const q = HMI.blocks.painter(layer, 1); q.clip(null); HMI.blocks.mark(q, r.x, r.y, r.w, r.h, r.style); },
    });
    const chrome = S.drawChrome(m, v, this.sim, o, t, level);
    this.lastFrame = { zones: page.zones, template: page.template, blocks: page.blocks, overflow: Object.assign({}, page.overflow, chrome.overflow) };
  }

  // What moves right now (motion.js), for the status line and the panel.
  motionView(t) { return this.motion.active(t); }

  // Draws one page as the navigator describes it (view()): the blocks of its
  // template in their zones, then what is on every page. Static, so that the
  // overview map draws its pictures with exactly the same function.
  // Returns { zones, template, overflow } for the zone grid and the map.
  static drawView(m, v, sim, o, t = 0) {
    const S = HMI.scenes.prototype;
    const page = S.drawPage(m, v, sim, o, t, v.brightness);
    const chrome = S.drawChrome(m, v, sim, o, t, v.brightness);
    return { zones: page.zones, template: page.template, blocks: page.blocks, overflow: Object.assign({}, page.overflow, chrome.overflow) };
  }

  // The page itself: the blocks of its template in the top, the middle and
  // the bottom zone. This is what a transition moves.
  // opts.noMark: the focus mark is only noted (focusRect), the glide draws it.
  static drawPage(m, v, sim, o, t, k = 1, opts = {}) {
    const B = HMI.blocks, L = HMI.layout;
    const Z = L.zonesFor(o);
    const name = L.templateOf(v.page);
    const tpl = L.TEMPLATES[name];
    const p = B.painter(m, k, 0, HMI.fonts.forSwitch(o.font));
    p.noMark = !!opts.noMark;
    const place = L.placement(Z, tpl, v.buttons.length > 0);
    for (const zone of ["top", "middle", "bottom"]) {
      const z = place.zone[zone];
      if (!z) continue; // taken by the middle (template with “grow”)
      p.clip(z);
      B[tpl[zone]](p, z, v, sim, o);
    }
    return { zones: Z, template: name, blocks: place.blocks, overflow: p.overflow, focusRect: p.focusRect };
  }

  // What is on every page and stays where it is during a transition: the
  // status bar, the pagination, the maintenance indicator, the status pixels.
  static drawChrome(m, v, sim, o, t, k = 1) {
    const B = HMI.blocks, Z = HMI.layout.zonesFor(o);
    const q = B.painter(m, k, 0, HMI.fonts.forSwitch(o.font));
    q.clip(Z.bar); B.statusBar(q, Z.bar, v, sim, o, t);
    q.clip(Z.pag); B.pagination(q, Z.pag, v, sim, o);
    q.clip(null);
    B.chevrons(q, Z, v, sim, o, t);
    B.maintenance(q, v, sim, o, t);
    B.statusPixels(q, v, sim, o, t);
    return { overflow: q.overflow };
  }

  // Idle: dark, one breathing pixel in the traffic-light color (device_use),
  // its curve and period from the card “Breathing”.
  drawIdle(m, t, o) {
    const b = 0.05 + 0.25 * HMI.motion.breath(t, Number(o.breath_ms), o.breath_style);
    const c = HMI.blocks.COLORS.TRAFFIC[this.sim.trafficLight()];
    m.set(62, 30, c[0] * b, c[1] * b, c[2] * b);
  }
};

