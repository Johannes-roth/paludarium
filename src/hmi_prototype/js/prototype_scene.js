// The click prototype, the tab “Click-through”. It draws what the
// navigator says with the building blocks of blocks.js, placed in the zones
// of the page template (layout.js), in the variants chosen under “Variants”
// (variants.js). Transitions follow in step 5.
"use strict";

HMI.scenes = HMI.scenes || {};

HMI.scenes.prototype = class {
  static label = "Prototype (navigation)";

  constructor() {
    this.sim = new HMI.DeviceSim();
    this.variant = Object.keys(HMI.structures)[0];
    this.nav = new HMI.Navigator(HMI.structures[this.variant], this.sim, performance.now());
    this.ui = null;
    this.lastFrame = null;     // zones, template and overflow of the last frame, for the zone grid
  }

  turn(dir) { this.nav.turn(dir, performance.now()); }
  press() { this.nav.press(performance.now()); }

  status() {
    const n = this.nav;
    const last = n.sounds.length ? n.sounds[n.sounds.length - 1].sound : "–";
    return "sound " + last;
  }

  // ---- panels of the tool --------------------------------------------------
  // Left column: what the device does by itself, and its events.
  mountLeft(col) {
    const u = HMI.ui;
    const now = () => performance.now();
    this.ui = {};

    const err = u.section("situation_errors", "Alarms and errors", true);
    this.ui.alarm = u.segmented([
      { value: "", label: "None" },
      { value: "warning", label: "Warning", title: "Warning “Temp. high”" },
      { value: "leak", label: "Alarm", title: "Alarm “Water in device”, with a second button" },
    ], "", (v) => this.sim.setAlarm(v));
    err.body.appendChild(u.field("Alarm", this.ui.alarm, "Warning “Temp. high” · alarm “Water in device”"));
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

    const disp = u.section("situation_display", "Display", false);
    this.ui.timeout = u.slider("Timeout", { min: 3, max: 60, value: this.nav.timeoutMs / 1000 },
      (v) => v + " s", (v) => { this.nav.timeoutMs = v * 1000; });
    disp.body.appendChild(this.ui.timeout);
    disp.body.appendChild(u.el("p", "note", "Dark after this time without input (E64). Starting value 15 s."));
    col.appendChild(disp.el);
    this.ui.dispSection = disp;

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
    u.dispSection.setSummary("timeout " + Math.round(this.nav.timeoutMs / 1000) + " s");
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
    const now = performance.now();
    if (variant !== this.variant) this.setVariant(variant);
    const conds = HMI.Navigator.conditionsFor(this.nav.st, stationId).concat(extra);
    for (const c of conds) this.sim.ensure(c, now);
    this.nav.openAt(stationId, now);
  }

  setVariant(key) {
    this.variant = key;
    const t = this.nav.timeoutMs;
    this.nav = new HMI.Navigator(HMI.structures[key], this.sim, performance.now());
    this.nav.timeoutMs = t;
    if (this.ui && this.ui.variant) this.ui.variant.set(key);
  }

  // ---- drawing ------------------------------------------------------------
  draw(m, t) {
    this.nav.tick(t);
    this.syncPanel();
    m.clear();
    const v = this.nav.view(t);
    if (v.display === "dark") {
      this.drawIdle(m, t);
      this.lastFrame = { zones: HMI.layout.zones(HMI.variants.get("zones")), template: null, overflow: {} };
      return;
    }
    this.lastFrame = HMI.scenes.prototype.drawView(m, v, this.sim, HMI.variants.snapshot(), t);
  }

  // Draws one page as the navigator describes it (view()): the blocks of its
  // template in their zones, then what is on every page. Static, so that the
  // overview map draws its pictures with exactly the same function.
  // Returns { zones, template, overflow } for the zone grid and the map.
  static drawView(m, v, sim, o, t = 0) {
    const B = HMI.blocks, L = HMI.layout;
    const Z = L.zones(o.zones);
    const name = L.templateOf(v.page);
    const tpl = L.TEMPLATES[name];
    const p = B.painter(m, v.brightness, v.bounce); // end stop: the page bounces one pixel (E60)
    p.clip(Z.bar); B.statusBar(p, Z.bar, v, sim, o, t);
    for (const zone of ["top", "middle", "bottom"]) {
      p.clip(Z[zone]);
      B[tpl[zone]](p, Z[zone], v, sim, o);
    }
    // What is on every page is not clipped and does not bounce.
    const q = B.painter(m, v.brightness, 0);
    q.clip(Z.pag); B.pagination(q, Z.pag, v, sim, o);
    q.clip(null);
    B.maintenance(q, v, sim, o, t);
    B.statusPixels(q, v, sim, o);
    return { zones: Z, template: name, blocks: tpl, overflow: Object.assign({}, p.overflow, q.overflow) };
  }

  // Idle: dark, one breathing pixel in the traffic-light color (device_use).
  drawIdle(m, t) {
    const b = 0.05 + 0.25 * (0.5 - 0.5 * Math.cos((t / 4000) * Math.PI * 2));
    const c = HMI.blocks.COLORS.TRAFFIC[this.sim.trafficLight()];
    m.set(62, 30, c[0] * b, c[1] * b, c[2] * b);
  }
};

