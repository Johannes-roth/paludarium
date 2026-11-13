// The click prototype as a view next to the test image. It draws what the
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
// The focus is marked in one of three styles, switchable in the panel, so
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
    return n.display + " · focus " + n.focus + " · sound " + last;
  }

  // ---- panel “Situation”: what the device does by itself -----------------
  mountPanel(el) {
    el.innerHTML = `
      <label>Structure <select data-id="variant"></select></label>
      <label>Focus <select data-id="focus">
        <option value="frame">Frame around the text</option>
        <option value="underline">Line under the text</option>
        <option value="bright">Only brighter text</option>
      </select></label>
      <label>Alarm <select data-id="alarm">
        <option value="">none</option>
        <option value="warning">Warning “Temp. high”</option>
        <option value="leak">Alarm “Water in device”</option>
      </select></label>
      <label class="check"><input type="checkbox" data-id="lockout"> Watchdog lockout</label>
      <label class="check"><input type="checkbox" data-id="ato"> ATO error</label>
      <button type="button" data-id="fog">Automatic fog session starts</button>
      <button type="button" data-id="maint">Maintenance from the web app</button>
      <label>Timeout <span data-id="timeout-out"></span>
        <input type="range" data-id="timeout" min="3" max="60" step="1">
      </label>
      <p class="note">Events of the simulated device:</p>
      <pre class="log" data-id="log"></pre>`;
    const q = (id) => el.querySelector('[data-id="' + id + '"]');
    this.ui = { variant: q("variant"), alarm: q("alarm"), lockout: q("lockout"), ato: q("ato"),
      maint: q("maint"), timeout: q("timeout"), timeoutOut: q("timeout-out"), log: q("log") };

    for (const key of Object.keys(HMI.structures)) {
      const o = document.createElement("option");
      o.value = key; o.textContent = HMI.structures[key].label;
      this.ui.variant.appendChild(o);
    }
    this.ui.variant.value = this.variant;
    this.ui.variant.addEventListener("change", (e) => this.setVariant(e.target.value));
    q("focus").value = this.focusStyle;
    q("focus").addEventListener("change", (e) => { this.focusStyle = e.target.value; });
    this.ui.alarm.addEventListener("change", (e) => this.sim.setAlarm(e.target.value));
    this.ui.lockout.addEventListener("change", (e) => { this.sim.lockout = e.target.checked; });
    this.ui.ato.addEventListener("change", (e) => { this.sim.atoError = e.target.checked; });
    q("fog").addEventListener("click", () => this.sim.startAutomaticFog(performance.now()));
    this.ui.maint.addEventListener("click", () => {
      if (this.sim.is("maintenance")) this.sim.endMaintenance("ended in the web app");
      else this.sim.command("start_maintenance", performance.now());
    });
    this.ui.timeout.value = this.nav.timeoutMs / 1000;
    this.ui.timeout.addEventListener("input", (e) => { this.nav.timeoutMs = +e.target.value * 1000; });
  }

  syncPanel() {
    const u = this.ui;
    if (!u || !u.log.isConnected) return;
    u.lockout.checked = this.sim.lockout;
    u.ato.checked = this.sim.atoError;
    // The alarm can also come from the overview map: the select follows it.
    const A = HMI.DeviceSim.ALARMS;
    u.alarm.value = this.sim.alarm ? Object.keys(A).find((k) => A[k].title === this.sim.alarm.title) || "" : "";
    u.maint.textContent = this.sim.is("maintenance") ? "End maintenance from the web app" : "Start maintenance from the web app";
    u.timeoutOut.textContent = Math.round(this.nav.timeoutMs / 1000) + " s";
    const log = this.sim.events.slice(-8).join("\n");
    if (u.log.textContent !== log) u.log.textContent = log;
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
    if (this.ui) this.ui.variant.value = key;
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

