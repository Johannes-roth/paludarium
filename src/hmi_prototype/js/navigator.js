// The navigation after E59–E66 (ux_design/interaction_concept.md), made from a
// structure file (structures/*.js). No drawing and no DOM here, so that it can
// be tested on the computer (tests/navigation_test.js).
//
// What it does:
//   focus chain    pages and buttons are equal stations, a detent moves one on (E61)
//   end stop       no wrap-around, a sound of its own and a short bounce (E60, E66)
//   press          triggers only the station that has the focus, a page without
//                  "do" does nothing (E61)
//   preselection   a row you open yourself starts on its first real entry,
//                  never on “Back” (E62). Everything that appears by itself
//                  comes without a selection
//   never pull away  special pages that appear or vanish do not move the focus
//                  away from what you are looking at (E63)
//   waking         the first input in the dark only wakes and shows the first
//                  page of the carousel. An input during the fade-out counts as
//                  awake (E62)
//   timeout        after the timeout home: dark, or the maintenance page during
//                  maintenance. Not while a part of the component test is on (E64, E176)
//   moves          every move is reported in `move` (page, focus, open, back,
//                  end stop, wake, jump), so that the drawing can animate it
//                  (motion.js). The navigator itself does not animate
//   entering       a structure with "enter: true" (structure B) puts only the
//                  pages into the row. A press on a page with buttons enters
//                  it: the focus goes to its first button and turns only over
//                  the title and the buttons, a press on the title leaves the
//                  page again. While inside, the pagination is not shown
//                  (user, 13.11.2026)
//   results        turn() and press() return what the input did, for the
//                  protocol of the tasks (tasks.js): "wake", "endstop",
//                  "page", "focus", "nothing", "enter", "leave", "open:<row>",
//                  "back" or the command sent to the simulated device
"use strict";

HMI.Navigator = class {
  // Starting values from open_questions, “Operation on the device”.
  // The prototype sets them from the switches (variants.js), these are
  // the defaults for the tests.
  static TIMEOUT_MS = 15000;          // “Display on and off”: dark after 15 s without input
  static FADE_MS = 600;               // fade-out before dark
  static PAGINATION_IN_MS = 0;        // “Pagination”: appears at once …
  static PAGINATION_HOLD_MS = 1500;   // … stays 1.5 s …
  static PAGINATION_FADE_MS = 300;    // … and fades out in 0.3 s

  constructor(structure, sim, now = 0) {
    this.st = structure;
    this.sim = sim;
    this.timeoutMs = HMI.Navigator.TIMEOUT_MS;
    this.fadeMs = HMI.Navigator.FADE_MS;
    this.pagInMs = HMI.Navigator.PAGINATION_IN_MS;
    this.pagHoldMs = HMI.Navigator.PAGINATION_HOLD_MS;
    this.pagOutMs = HMI.Navigator.PAGINATION_FADE_MS;
    this.warningHolds = true;   // switch “Warning keeps the display on” (variants.js)
    this.display = "dark";      // "on", "fading" or "dark"
    this.row = structure.home.row;
    this.focus = null;          // id of the station with the focus: "row/page" or "row/page/button"
    this.pageIndex = 0;         // index of the focused page, for when it vanishes
    this.stack = [];            // where each opened row was opened from, for “Back”
    this.inside = null;         // structure with "enter": the page station entered, or null
    this.lastInput = now;
    this.fadeStart = 0;
    this.paginationAt = -Infinity;
    this.paginationShown = -Infinity; // when the pagination last appeared, for its fade-in
    this.move = null;           // { seq, type, dir, t }: the last move, for the transitions
    this.moveSeq = 0;
    this.sounds = [];           // interaction sounds (E66), shown in the status line for now
    this.goHome(now);
    if (this.homeLit()) this.display = "on";
  }

  // ---- reading the structure -------------------------------------------
  holds(cond) { return !cond || this.sim.is(cond); }
  rowAvailable(rowId) { return this.holds(this.st.rows[rowId].when); }
  // The pages of a row that exist right now. A status page that shows the
  // warning or the alarm about its value (field "alert", switch “Warning
  // about a value”) stands at the far left meanwhile, where the alarm page
  // would stand: hard left stays the most important thing (E60).
  pages(rowId) {
    const all = this.st.rows[rowId].pages.filter((p) => this.holds(p.when));
    const front = all.filter((p) => this.alerted(p));
    return front.length ? front.concat(all.filter((p) => !front.includes(p))) : all;
  }
  alerted(page) { return !!page.alert && this.sim.is("alert:" + page.alert); }
  buttons(page) { return (page.buttons || []).filter((b) => this.holds(b.when)); }

  // A page that a press enters (structure with "enter"): it has buttons a press can reach.
  enterable(page) { return !!this.st.enter && !page.do && this.buttons(page).some((b) => !b.inert); }

  // The focus chain of a row: every page, followed by its buttons (E61).
  // With "enter": only the pages, or inside a page its title and its buttons.
  chain(rowId) {
    const out = [];
    if (this.st.enter) {
      const pid = this.inside && this.inside.split("/")[0] === rowId ? this.inside.split("/")[1] : null;
      for (const p of this.pages(rowId)) {
        if (pid && p.id !== pid) continue;
        out.push({ id: rowId + "/" + p.id, page: p, button: null, pressable: !!p.do || this.enterable(p) });
        if (pid) for (const b of this.buttons(p)) if (!b.inert) out.push({ id: rowId + "/" + p.id + "/" + b.id, page: p, button: b, pressable: !!b.do });
      }
      return out;
    }
    for (const p of this.pages(rowId)) {
      out.push({ id: rowId + "/" + p.id, page: p, button: null, pressable: !!p.do });
      for (const b of this.buttons(p)) {
        if (!b.inert) out.push({ id: rowId + "/" + p.id + "/" + b.id, page: p, button: b, pressable: !!b.do });
      }
    }
    return out;
  }

  current() { return this.chain(this.row).find((s) => s.id === this.focus) || null; }
  pageId(rowId, page) { return rowId + "/" + page.id; }

  // First real entry of a row: the first page that is not “Back” (E62).
  preselect(rowId) {
    const p = this.pages(rowId).find((pg) => pg.kind !== "back");
    return this.pageId(rowId, p);
  }

  homeLit() { const l = this.st.home.lit; return !!l && this.sim.is(l.when); }
  homeFocus() {
    const h = this.st.home;
    if (this.homeLit()) return h.row + "/" + h.lit.page;
    return this.pageId(h.row, this.pages(h.row)[0]); // the most important page (E62)
  }

  fill(text, now) {
    return (text || "").replace(/\{([^}]+)\}/g, (_, key) => this.sim.text(key, now));
  }

  // ---- the structure as a graph (also for the overview map) ---------------
  // Where every row is opened from: rowId -> { row, station, page, button },
  // found breadth first from the home row, so the shortest way wins. The home
  // row has none. Rows that nothing opens are missing.
  static openers(st) {
    const out = {};
    const queue = [st.home.row];
    const seen = new Set(queue);
    while (queue.length) {
      const rowId = queue.shift();
      for (const p of st.rows[rowId].pages) {
        const stations = [{ station: rowId + "/" + p.id, page: p, button: null, do: p.do }]
          .concat((p.buttons || []).map((b) => ({ station: rowId + "/" + p.id + "/" + b.id, page: p, button: b, do: b.do })));
        for (const s of stations) {
          if (!s.do || !s.do.startsWith("open:")) continue;
          const target = s.do.slice(5);
          if (seen.has(target)) continue;
          seen.add(target);
          out[target] = { row: rowId, station: s.station, page: s.page, button: s.button };
          queue.push(target);
        }
      }
    }
    return out;
  }

  // The openers from the home row down to rowId, outermost first.
  static pathTo(st, rowId) {
    const op = HMI.Navigator.openers(st);
    const path = [];
    for (let r = rowId; r !== st.home.row; r = op[r].row) {
      if (!op[r]) throw new Error("no way to the row " + rowId);
      path.unshift(op[r]);
    }
    return path;
  }

  // Every condition that must hold for a station to be reachable: its row,
  // its page and button, and the same for every station on the way there.
  static conditionsFor(st, stationId) {
    const [rowId, pageId, buttonId] = stationId.split("/");
    const out = [];
    const add = (rowOrNull, page, button) => {
      if (rowOrNull && rowOrNull.when) out.push(rowOrNull.when);
      if (page && page.when) out.push(page.when);
      if (button && button.when) out.push(button.when);
    };
    for (const o of HMI.Navigator.pathTo(st, rowId)) add(st.rows[o.row], o.page, o.button);
    const row = st.rows[rowId];
    const page = row.pages.find((p) => p.id === pageId);
    // A button id can appear twice with opposite conditions (the switch of the
    // component test): the first one counts.
    const button = buttonId ? (page.buttons || []).find((b) => b.id === buttonId) : null;
    if (!page) throw new Error("unknown station " + stationId);
    add(row, page, button);
    return [...new Set(out)];
  }

  // Opens the prototype directly at a station, as if the way there had been
  // walked: the stack for “Back” is filled, the display is on. Used by the
  // overview map. The conditions must already hold (conditionsFor).
  openAt(stationId, now) {
    this.resolve(now);
    const cur = this.current();
    const rowId = stationId.split("/")[0];
    if (cur) this.leave(cur.page, now);
    this.stack = HMI.Navigator.pathTo(this.st, rowId).map((o) => ({
      row: o.row, focus: o.station,
      pageIndex: Math.max(0, this.pages(o.row).findIndex((p) => p.id === o.page.id)),
    }));
    this.row = rowId;
    this.focus = stationId;
    this.inside = this.st.enter && stationId.split("/").length === 3 ? stationId.split("/").slice(0, 2).join("/") : null;
    this.display = "on";
    this.lastInput = now;
    this.showPagination(now);
    this.moved("jump", 0, now);
    this.resolve(now);
  }

  // ---- moving ------------------------------------------------------------
  leave(page, now) { if (page && page.onLeave) this.sim.command(page.onLeave, now); }

  goHome(now) {
    const cur = this.current();
    if (cur) this.leave(cur.page, now);
    this.row = this.st.home.row;
    this.stack = [];
    this.inside = null;
    this.focus = this.homeFocus();
    this.updateIndex();
  }

  updateIndex() {
    const pid = this.focus.split("/")[1];
    const i = this.pages(this.row).findIndex((p) => p.id === pid);
    if (i >= 0) this.pageIndex = i;
  }

  // After every change of the simulated device: is the row still there, is the
  // focused station still there? Special pages come and go without moving the
  // focus away from what you look at (E63).
  resolve(now) {
    this.sim.tick(now);
    while (!this.rowAvailable(this.row)) {
      // e.g. the component test ends with the maintenance (E65)
      const prev = this.stack.pop() || { row: this.st.home.row, focus: "", pageIndex: 0 };
      this.row = prev.row; this.focus = prev.focus; this.pageIndex = prev.pageIndex;
      this.inside = null;
    }
    // Entered a page that went, or whose last button went: back to the row.
    if (this.inside) {
      const [r, pid] = this.inside.split("/");
      const page = r === this.row ? this.pages(r).find((p) => p.id === pid) : null;
      if (!page || !this.enterable(page)) { this.inside = null; if (page) this.focus = r + "/" + pid; }
    }
    const chain = this.chain(this.row);
    if (!chain.some((s) => s.id === this.focus)) {
      const parts = (this.focus || "").split("/");
      const pageStation = this.row + "/" + parts[1];
      if (parts.length === 3 && chain.some((s) => s.id === pageStation)) {
        this.focus = pageStation;                    // the button went, the page stays
      } else {
        const pages = this.pages(this.row);          // the page went: the one now in its place
        const i = Math.max(0, Math.min(pages.length - 1, this.pageIndex));
        this.focus = this.pageId(this.row, pages[i]);
      }
    }
    this.updateIndex();
  }

  moved(type, dir, now) { this.move = { seq: ++this.moveSeq, type, dir, t: now }; }

  // The pagination appears on a turn; it fades in only when it was gone.
  showPagination(now) {
    if (this.paginationLevel(now) <= 0) this.paginationShown = now;
    this.paginationAt = now;
  }
  paginationLevel(now) {
    const dt = now - this.paginationAt;
    if (dt < this.pagHoldMs) return 1;
    if (dt < this.pagHoldMs + this.pagOutMs) return 1 - (dt - this.pagHoldMs) / this.pagOutMs;
    return 0;
  }

  sound(name, now, dir = 1) {
    this.sounds.push({ sound: name, t: now, dir });
    if (this.sounds.length > 20) this.sounds.shift();
  }

  // Every input goes through here. In the dark it only wakes (E62).
  beginInput(now) {
    this.resolve(now);
    if (this.display === "dark") {
      this.display = "on";
      this.lastInput = now;
      this.goHome(now);
      this.moved("wake", 0, now);
      return false;
    }
    this.display = "on"; // also during the fade-out: counts as awake (E62)
    this.lastInput = now;
    return true;
  }

  turn(dir, now) {
    if (!this.beginInput(now)) return "wake";
    const chain = this.chain(this.row);
    const i = chain.findIndex((s) => s.id === this.focus);
    const j = i + dir;
    if (j < 0 || j >= chain.length) {
      this.sound("end stop", now);
      this.moved("endstop", dir, now);
      return "endstop";
    }
    const newPage = chain[j].page !== chain[i].page;
    if (newPage) this.leave(chain[i].page, now); // E65
    this.focus = chain[j].id;
    this.updateIndex();
    this.sound("detent", now, dir);
    this.moved(newPage ? "page" : "focus", dir, now);
    this.showPagination(now);
    return newPage ? "page" : "focus";
  }

  press(now) {
    if (!this.beginInput(now)) return "wake";
    const s = this.current();
    if (!s || !s.pressable) return "nothing"; // E61: a page without a button does nothing
    this.sound("click", now);
    if (!s.button && this.inside) { this.inside = null; this.moved("focus", -1, now); this.showPagination(now); return "leave"; } // leaves the page
    if (!s.button && this.enterable(s.page)) {                    // enters the page: the focus on its first button
      this.inside = s.id;
      this.focus = this.chain(this.row)[1].id;
      this.moved("focus", 1, now);
      return "enter";
    }
    const what = s.button ? s.button.do : s.page.do;
    this.run(what, s, now);
    return what;
  }

  run(what, station, now) {
    if (what.startsWith("open:") || what === "back") this.inside = null;
    if (what.startsWith("open:")) {
      this.leave(station.page, now);
      this.stack.push({ row: this.row, focus: this.focus, pageIndex: this.pageIndex });
      this.row = what.slice(5);
      this.focus = this.preselect(this.row); // E62
      this.moved("open", 1, now);
    } else if (what === "back") {
      this.leave(station.page, now);
      const prev = this.stack.pop();
      if (prev) { this.row = prev.row; this.focus = prev.focus; this.pageIndex = prev.pageIndex; }
      else { this.row = this.st.home.row; this.focus = this.homeFocus(); }
      this.moved("back", -1, now);
    } else if (this.sim.command(what, now) !== false) {
      this.sound("confirm", now); // carried out, not refused
    }
    this.resolve(now);
  }

  // Called every frame: clocks, timeout and fade-out (E64).
  tick(now) {
    this.resolve(now);
    // The escalation of a warning or an alarm turns the matrix on by itself
    // (alarms, “Times per level”). Like waking: the first page. While someone
    // operates, the page stays (E63).
    if (this.sim.takeWake() && this.display !== "on") {
      this.display = "on"; this.lastInput = now; this.goHome(now); this.moved("wake", 0, now);
    }
    if (this.homeLit() && this.display !== "on") {
      // Maintenance started (e.g. from the web app): the display does not go dark.
      this.display = "on"; this.lastInput = now; this.goHome(now);
    }
    if (this.display === "on" && !this.sim.keepsAwake(this.warningHolds) && now - this.lastInput >= this.timeoutMs) {
      if (this.homeLit()) {
        if (this.row !== this.st.home.row || this.focus !== this.homeFocus()) { this.goHome(now); this.moved("jump", 0, now); }
        this.lastInput = now;
      } else {
        this.display = "fading"; this.fadeStart = now;
      }
    }
    if (this.display === "fading" && now - this.fadeStart >= this.fadeMs) {
      this.display = "dark";
      this.goHome(now);
    }
  }

  // ---- for the status line of the tool -------------------------------------
  // The focus chain of the current row with readable labels.
  chainView(now) {
    return this.chain(this.row).map((s) => ({
      id: s.id,
      label: this.fill(s.button ? s.button.label : s.page.title, now) || (s.button ? s.button.id : s.page.id),
      button: !!s.button,
      focus: s.id === this.focus,
    }));
  }

  // What the timeout will do next (E64, E176):
  //   { state: "dark" }                     dark, the next input wakes
  //   { state: "fading" }                   fading out
  //   { state: "held", why }                stays on, why in words
  //   { state: "home", ms }                 goes home in ms (maintenance: home is lit)
  //   { state: "on", ms }                   goes dark in ms
  timeoutView(now) {
    if (this.display === "dark") return { state: "dark" };
    if (this.display === "fading") return { state: "fading" };
    const why = this.sim.keepsAwake(this.warningHolds);
    if (why) return { state: "held", why };
    const ms = Math.max(0, this.timeoutMs - (now - this.lastInput));
    if (this.homeLit()) {
      const atHome = this.row === this.st.home.row && this.focus === this.homeFocus();
      return atHome ? { state: "held", why: "maintenance page is home" } : { state: "home", ms };
    }
    return { state: "on", ms };
  }

  // Title of the page that “Back” returns to, for the variant “‹ Destination”.
  backTarget(now) {
    const prev = this.stack[this.stack.length - 1];
    if (!prev) return null;
    const [rowId, pageId] = prev.focus.split("/");
    const page = this.st.rows[rowId].pages.find((p) => p.id === pageId);
    return page ? this.fill(page.title, now) : null;
  }

  // Everything the drawing needs, nothing it has to work out itself.
  view(now) {
    const s = this.current();
    const page = s.page;
    let pagAlpha = this.inside ? 0 : this.paginationLevel(now);
    if (this.pagInMs > 0) pagAlpha *= Math.max(0, Math.min(1, (now - this.paginationShown) / this.pagInMs));
    let brightness = this.display === "on" ? 1 : 0;
    if (this.display === "fading") brightness = this.fadeMs > 0 ? Math.max(0, 1 - (now - this.fadeStart) / this.fadeMs) : 0;
    return {
      display: this.display,
      brightness,
      row: this.row,
      level: this.st.rows[this.row].level,
      page,
      pageFocus: !s.button,
      // The title has the focus mark: a page that is pressed itself, or the
      // title of an entered page, whose press leaves it.
      titleFocus: !s.button && (!!page.do || !!this.inside),
      inside: !!this.inside,
      title: this.fill(page.title, now),
      body: this.fill(page.body, now),
      buttons: this.buttons(page).map((b) => ({
        id: b.id, label: this.fill(b.label, now), inert: !!b.inert, focus: !!s.button && s.button.id === b.id,
      })),
      pages: this.pages(this.row),
      pageIndex: this.pageIndex,
      countdown: page.countdown ? this.sim.countdown(page.countdown, now) : null,
      // The icon of the page, by the running action where it has one per action.
      icon: page.icon && typeof page.icon === "object" ? (this.sim.action ? page.icon[this.sim.action.id] || null : null) : page.icon || null,
      backTo: page.kind === "back" ? this.backTarget(now) : null,
      // The alert of the value of this page: { dir, color }, or null.
      alert: this.alerted(page) ? this.sim.alertOf(page.alert) : null,
      // For the chevrons: is there a page to turn to, and the last turn.
      prevPage: this.pageIndex > 0,
      nextPage: this.pageIndex < this.pages(this.row).length - 1,
      lastTurn: this.move && this.move.type === "page" ? { dir: this.move.dir, t: this.move.t } : null,
      paginationAlpha: pagAlpha,
    };
  }
};
