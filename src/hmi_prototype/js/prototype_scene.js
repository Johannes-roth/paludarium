// The click prototype, the tab “Click-through”. It draws what the
// navigator says, with the placeholder font and a placeholder layout: the
// zones and building blocks follow in step 4, transitions in step 5.
//
// Layout on 64 × 32 (placeholder):
//   rows  2–12  title, up to two lines
//   rows 16–20  body (value, countdown)
//   rows 23–27  buttons, the focused one marked
//   row  31     pagination while turning
//   pixel 63/0  maintenance is running (form open, open_questions)
//
// The focus is marked in one of three styles, switchable under “Variants”, so
// that they can be compared on the matrix: a frame around the text, a line
// under it, or only brighter text. Inverted text (dark on lit) cannot be
// read on the LEDs (user, 12.11.2026).
"use strict";

HMI.scenes = HMI.scenes || {};

HMI.scenes.prototype = class {
  static label = "Prototype (navigation)";

  constructor() {
    this.sim = new HMI.DeviceSim();
    this.variant = Object.keys(HMI.structures)[0];
    this.nav = new HMI.Navigator(HMI.structures[this.variant], this.sim, performance.now());
    this.ui = null;
    this.focusStyle = "frame"; // "frame", "underline" or "bright"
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
    this.ui.focus = u.segmented([
      { value: "frame", label: "Frame", title: "Frame around the text" },
      { value: "underline", label: "Line", title: "Line under the text" },
      { value: "bright", label: "Bright", title: "Only brighter text" },
    ], this.focusStyle, (v) => { this.focusStyle = v; });
    body.appendChild(u.field("Focus", this.ui.focus, "Inverted text cannot be read on the LEDs (user, 12.11.2026)"));
  }

  variantSummary() {
    return this.variant.toUpperCase() + " · " + this.focusStyle;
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
    if (v.display === "dark") { this.drawIdle(m, t); return; }
    HMI.scenes.prototype.drawView(m, v, this.sim, this.focusStyle);
  }

  // Draws one page as the navigator describes it (view()). Static, so that
  // the overview map draws its pictures with exactly the same function.
  static drawView(m, v, sim, focusStyle) {
    const f = HMI.fontPlaceholder;
    const k = v.brightness;
    const dx = v.bounce; // end stop: the page bounces one pixel (E60)
    const WHITE = [0.85, 0.85, 0.85], GRAY = [0.4, 0.4, 0.4], DIM = [0.15, 0.15, 0.15];
    const px = (x, y, c) => m.set(x + dx, y, c[0] * k, c[1] * k, c[2] * k);
    const text = (s, x, y, c) => f.draw(m, s, x + dx, y, c[0] * k, c[1] * k, c[2] * k);
    // Marks the focus around a block of text at x, y with width w and height h.
    const mark = (x, y, w, h) => {
      if (focusStyle === "frame") {
        for (let i = x - 2; i <= x + w + 1; i++) { px(i, y - 2, WHITE); px(i, y + h + 1, WHITE); }
        for (let j = y - 2; j <= y + h + 1; j++) { px(x - 2, j, WHITE); px(x + w + 1, j, WHITE); }
      } else if (focusStyle === "underline") {
        for (let i = x - 1; i <= x + w; i++) px(i, y + h + 1, WHITE);
      }
    };

    // Title. A page that is itself pressed (menu entry, “Back”, “Menu”) has the
    // focus on its title: what a press does is always written (E61).
    let title = v.title;
    if (v.page.kind === "back") title = "‹ " + title;
    if (v.page.opens) title = title + " ›";
    const lines = f.wrap(title, 15).slice(0, 2);
    lines.forEach((line, i) => text(line, 2, 2 + i * 6, WHITE));
    if (v.page.do && v.pageFocus) {
      const w = Math.max(...lines.map((l) => f.textWidth(l)));
      mark(2, 2, w, lines.length * 6 - 1);
    }

    if (v.body) text(v.body.slice(0, 15), 2, 16, GRAY);

    // Buttons in one row. Gaps as wide as fits, the focused one marked.
    const widths = v.buttons.map((b) => f.textWidth(b.label));
    const sum = widths.reduce((a, b) => a + b, 0);
    const gaps = Math.max(1, v.buttons.length - 1);
    const gap = Math.max(2, Math.min(5, Math.floor((60 - sum) / gaps)));
    let x = 2;
    v.buttons.forEach((b, i) => {
      const c = b.focus ? WHITE : b.inert ? DIM : GRAY;
      text(b.label, x, 23, c);
      if (b.focus) mark(x, 23, widths[i], 5);
      x += widths[i] + gap;
    });

    HMI.scenes.prototype.drawPagination(m, v, k, sim);

    // Maintenance visible on every page (E64), placeholder form.
    if (sim.is("maintenance")) m.set(63, 0, 0, 0.3 * k, 1 * k);
  }

  // Pagination: one dot per page, special pages in their color, the menu as a
  // dash (open_questions, “Pagination”). Buttons do not count (E61).
  static drawPagination(m, v, k, sim) {
    const a = v.paginationAlpha * k;
    if (a <= 0) return;
    const colors = {
      alarm: sim.alarm && sim.alarm.level === "warning" ? [1, 0.75, 0] : [1, 0, 0],
      red: [1, 0, 0], blue: [0, 0.3, 1], white: [1, 1, 1],
    };
    const widths = v.pages.map((p) => (p.dot === "dash" ? 2 : 1));
    const total = widths.reduce((s, w) => s + w, 0) + 2 * (v.pages.length - 1);
    let x = Math.floor((64 - total) / 2);
    v.pages.forEach((p, i) => {
      const c = colors[p.dot] || [1, 1, 1];
      const lvl = i === v.pageIndex ? 1 : 0.25;
      for (let w = 0; w < widths[i]; w++) m.set(x + w, 31, c[0] * lvl * a, c[1] * lvl * a, c[2] * lvl * a);
      x += widths[i] + 2;
    });
  }

  // Idle: dark, one breathing pixel in the traffic-light color (device_use).
  drawIdle(m, t) {
    const b = 0.05 + 0.25 * (0.5 - 0.5 * Math.cos((t / 4000) * Math.PI * 2));
    let c = [0, 1, 0.3];
    if (this.sim.alarm) c = this.sim.alarm.level === "warning" ? [1, 0.75, 0] : [1, 0, 0];
    m.set(62, 30, c[0] * b, c[1] * b, c[2] * b);
  }
};

