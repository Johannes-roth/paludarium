// The click prototype as a view next to the test image. It draws what the
// navigator says, with the placeholder font and a placeholder layout: the
// zones and building blocks follow in step 4, transitions in step 5.
//
// Layout on 64 × 32 (placeholder):
//   rows  1–11  title, up to two lines
//   rows 14–18  body (value, countdown)
//   rows 20–26  buttons, the focused one filled
//   row  30     pagination while turning
//   pixel 63/0  maintenance is running (form open, open_questions)
"use strict";

HMI.scenes = HMI.scenes || {};

HMI.scenes.prototype = class {
  static label = "Prototype (navigation)";

  constructor() {
    this.sim = new HMI.DeviceSim();
    this.variant = Object.keys(HMI.structures)[0];
    this.nav = new HMI.Navigator(HMI.structures[this.variant], this.sim, performance.now());
    this.ui = null;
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
    this.ui.variant.addEventListener("change", (e) => {
      this.variant = e.target.value;
      const t = this.nav.timeoutMs;
      this.nav = new HMI.Navigator(HMI.structures[this.variant], this.sim, performance.now());
      this.nav.timeoutMs = t;
    });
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
    if (!this.sim.alarm) u.alarm.value = "";
    u.maint.textContent = this.sim.is("maintenance") ? "End maintenance from the web app" : "Start maintenance from the web app";
    u.timeoutOut.textContent = Math.round(this.nav.timeoutMs / 1000) + " s";
    const log = this.sim.events.slice(-8).join("\n");
    if (u.log.textContent !== log) u.log.textContent = log;
  }

  // ---- drawing ------------------------------------------------------------
  draw(m, t) {
    this.nav.tick(t);
    this.syncPanel();
    m.clear();
    const v = this.nav.view(t);
    if (v.display === "dark") { this.drawIdle(m, t); return; }

    const f = HMI.fontPlaceholder;
    const k = v.brightness;
    const dx = v.bounce; // end stop: the page bounces one pixel (E60)
    const text = (s, x, y, c) => f.draw(m, s, x + dx, y, c[0] * k, c[1] * k, c[2] * k);
    const box = (x, y, w, h, c) => {
      for (let i = 0; i < w; i++) for (let j = 0; j < h; j++) m.set(x + dx + i, y + j, c[0] * k, c[1] * k, c[2] * k);
    };
    const WHITE = [0.85, 0.85, 0.85], GRAY = [0.45, 0.45, 0.45], DIM = [0.18, 0.18, 0.18], BLACK = [0, 0, 0];

    // Title. A page that is itself pressed (menu entry, “Back”, “Menu”) is drawn
    // like a focused button: what a press does is always written (E61).
    let title = v.title;
    if (v.page.kind === "back") title = "‹ " + title;
    if (v.page.opens) title = title + " ›";
    const lines = f.wrap(title, 15).slice(0, 2);
    lines.forEach((line, i) => {
      const y = 1 + i * 7;
      if (v.page.do) {
        box(0, y - 1, f.textWidth(line) + 2, 7, WHITE);
        text(line, 1, y, BLACK);
      } else {
        text(line, 1, y, WHITE);
      }
    });

    if (v.body) text(v.body.slice(0, 16), 1, 14, GRAY);

    // Buttons in one row, the focused one filled.
    let x = 0;
    for (const b of v.buttons) {
      const w = f.textWidth(b.label) + 2;
      if (b.focus) { box(x, 20, w, 7, WHITE); text(b.label, x + 1, 21, BLACK); }
      else text(b.label, x + 1, 21, b.inert ? DIM : GRAY);
      x += w + 2;
    }

    this.drawPagination(m, v, k);

    // Maintenance visible on every page (E64), placeholder form.
    if (this.sim.is("maintenance")) m.set(63, 0, 0, 0.3 * k, 1 * k);
  }

  // Pagination: one dot per page, special pages in their color, the menu as a
  // dash (open_questions, “Pagination”). Buttons do not count (E61).
  drawPagination(m, v, k) {
    const a = v.paginationAlpha * k;
    if (a <= 0) return;
    const colors = {
      alarm: this.sim.alarm && this.sim.alarm.level === "warning" ? [1, 0.75, 0] : [1, 0, 0],
      red: [1, 0, 0], blue: [0, 0.3, 1], white: [1, 1, 1],
    };
    const widths = v.pages.map((p) => (p.dot === "dash" ? 2 : 1));
    const total = widths.reduce((s, w) => s + w, 0) + 2 * (v.pages.length - 1);
    let x = Math.floor((64 - total) / 2);
    v.pages.forEach((p, i) => {
      const c = colors[p.dot] || [1, 1, 1];
      const lvl = i === v.pageIndex ? 1 : 0.25;
      for (let w = 0; w < widths[i]; w++) m.set(x + w, 30, c[0] * lvl * a, c[1] * lvl * a, c[2] * lvl * a);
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

