// The overview map (step 3), the tab “Overview map”: every structure file as
// a map of its rows and pages, made from the same data as the prototype, so that both cannot drift
// apart. Every page is a real small 64 × 32 picture, drawn with the same
// function as the prototype (prototype_scene.js, drawView).
//
//   rows      one strip per row, the levels from top to bottom. A row opened
//             from another one follows right below it
//   ‹ ›       turn: between neighboring pages, the bar at both ends is the
//             end stop (E60). The buttons of a page lie between it and the
//             next page in the focus chain (E61), they are listed under it
//   press     solid arrow from the station that opens a row to the entry the
//             row starts on (preselection, E62)
//   back      dashed arrow from “Back” to where the row was opened
//   click     on a page or a button opens the prototype exactly there. What
//             the page needs (an alarm, the maintenance, …) is made to hold
//             in the simulated device, the events say what was changed
//
// The pictures show an example state in which every page exists
// (DeviceSim.example). Pages that do not exist in the current situation of
// the prototype are dim, the station with the focus is framed.
// One structure at a time, the one of the prototype, so that its rows have
// the whole width (user, 15.11.2026). “All” puts every structure file side by
// side, each as wide as it is, and the view scrolls sideways.
"use strict";

HMI.OverviewMap = class {
  static CELL = 2;          // CSS pixels per LED in the pictures, switchable 2–4
  static REDRAW_MS = 1000;  // pictures (countdowns) and look of the matrix
  static MARK_MS = 200;     // focus and dimming after the prototype

  constructor(el, app) {
    this.el = el;
    this.app = app;          // { matrix, scenes, showScene(key), showTab(name) }
    this.cell = HMI.OverviewMap.CELL;
    this.show = "one";       // "one": the structure of the prototype · "all": every structure
    this.shown = null;       // the structure built with "one"
    this.onFollow = null;    // (key): the prototype changed its structure, the map followed
    this.cards = [];         // { variant, row, page, el, canvas, matrix, chips: [{ el, station, button }] }
    this.lastDraw = -Infinity;
    this.lastMark = -Infinity;
    this.build();
    window.addEventListener("resize", () => this.drawArrows());
  }

  // The tab was opened: the arrows need the layout, which a hidden tab lacks.
  onShow() {
    this.draw(HMI.clock.now());
    this.mark(HMI.clock.now());
    requestAnimationFrame(() => this.drawArrows());
  }

  // Size of the pictures in CSS pixels per LED.
  setCell(n) {
    this.cell = n;
    this.build();
  }

  // One structure or all of them.
  setShow(show) {
    this.show = show;
    this.build();
  }
  // The structure of the prototype, the one shown with "one".
  current() {
    const scene = this.app.scenes.prototype;
    return scene && HMI.structures[scene.variant] ? scene.variant : Object.keys(HMI.structures)[0];
  }

  // Rows in the order of the map: the home row first, every opened row right
  // below the row it is opened from.
  static rowOrder(st) {
    const op = HMI.Navigator.openers(st);
    const out = [];
    const visit = (rowId) => {
      out.push(rowId);
      // children in the order of their openers within the row
      const kids = Object.keys(op).filter((r) => op[r].row === rowId);
      const pos = (r) => st.rows[rowId].pages.indexOf(op[r].page);
      kids.sort((a, b) => pos(a) - pos(b)).forEach(visit);
    };
    visit(st.home.row);
    for (const r of Object.keys(st.rows)) if (!out.includes(r)) out.push(r); // not reachable: still shown
    return out;
  }

  build() {
    const stop = () => {
      const s = document.createElement("span");
      s.className = "map-stop"; s.title = "end stop";
      s.style.height = (HMI.config.HEIGHT * this.cell) + "px";
      return s;
    };
    this.el.innerHTML = "";
    this.cards = [];
    // Fills the labels of the buttons ({alarm_second} and the like).
    this.example = new HMI.Navigator(HMI.structures[Object.keys(HMI.structures)[0]], HMI.DeviceSim.example(0), 0);
    this.maps = [];
    this.shown = this.show === "all" ? null : this.current();
    this.el.classList.toggle("all", this.show === "all");
    for (const key of this.show === "all" ? Object.keys(HMI.structures) : [this.shown]) {
      const st = HMI.structures[key];
      const op = HMI.Navigator.openers(st);
      const wrap = document.createElement("div");
      wrap.className = "map-variant";
      wrap.innerHTML = '<h3></h3><div class="map-scroll"><div class="map-inner"><svg class="map-arrows"></svg></div></div>';
      wrap.querySelector("h3").textContent = st.label;
      const inner = wrap.querySelector(".map-inner");
      const map = { key, st, inner, svg: wrap.querySelector("svg"), rows: {} };

      for (const rowId of HMI.OverviewMap.rowOrder(st)) {
        const row = st.rows[rowId];
        const rowEl = document.createElement("div");
        rowEl.className = "map-row";
        const head = document.createElement("div");
        head.className = "map-row-head";
        let h = "Level " + row.level + " · " + rowId;
        if (op[rowId]) h += " · opened by “" + (op[rowId].button ? op[rowId].button.label : op[rowId].page.title) + "”";
        if (row.when) h += " · only when " + row.when;
        head.textContent = h;
        rowEl.appendChild(head);
        const pagesEl = document.createElement("div");
        pagesEl.className = "map-pages";
        pagesEl.appendChild(stop());
        row.pages.forEach((page, i) => {
          if (i > 0) { const t = document.createElement("span"); t.className = "map-turn"; t.textContent = "‹ ›"; t.title = "turn"; t.style.paddingTop = (12 * this.cell) + "px"; pagesEl.appendChild(t); }
          pagesEl.appendChild(this.card(key, st, rowId, page));
        });
        pagesEl.appendChild(stop());
        rowEl.appendChild(pagesEl);
        inner.appendChild(rowEl);
        map.rows[rowId] = rowEl;
      }
      this.el.appendChild(wrap);
      this.maps.push(map);
    }
    this.draw(HMI.clock.now());
    // Arrows need the finished layout.
    requestAnimationFrame(() => this.drawArrows());
  }

  card(variant, st, rowId, page) {
    const el = document.createElement("div");
    el.className = "map-page";
    el.style.width = (HMI.config.WIDTH * this.cell) + "px";
    const station = rowId + "/" + page.id;
    el.dataset.station = station;
    const canvas = document.createElement("canvas");
    el.appendChild(canvas);
    const m = new HMI.Matrix(canvas);
    m.setCellSize(this.cell);
    const cap = document.createElement("div");
    cap.className = "map-cap";
    cap.textContent = page.id + " · " + HMI.layout.templateOf(page) + (page.when ? " · only when " + page.when : "");
    el.appendChild(cap);
    const over = document.createElement("div");
    over.className = "map-over";
    el.appendChild(over);
    const c = { variant, row: rowId, page, el, canvas, matrix: m, over, chips: [] };
    canvas.addEventListener("click", () => this.open(variant, station, []));
    for (const b of page.buttons || []) {
      const chip = document.createElement("button");
      chip.type = "button";
      chip.className = "map-chip" + (b.inert ? " inert" : "");
      // The label as the example state fills it, the condition as a tooltip.
      chip.textContent = this.example.fill(b.label, HMI.clock.now()) || b.label;
      chip.title = (b.inert ? "drawn, but not a station (a press cannot reach it)" : "press: " + b.do)
        + (b.when ? " · only when " + b.when : "");
      // An inert button opens its page in the state that shows it.
      const target = b.inert ? station : station + "/" + b.id;
      chip.addEventListener("click", (e) => { e.currentTarget.blur(); this.open(variant, target, b.when ? [b.when] : []); });
      el.appendChild(chip);
      c.chips.push({ el: chip, station: station + "/" + b.id, button: b });
    }
    this.cards.push(c);
    return el;
  }

  open(variant, station, extra) {
    this.app.scenes.prototype.openAt(variant, station, extra);
    if (this.app.showTab) this.app.showTab("prototype"); else this.app.showScene("prototype");
  }

  // ---- every frame (app.js), throttled ------------------------------------
  tick(now) {
    if (now - this.lastDraw >= HMI.OverviewMap.REDRAW_MS) this.draw(now);
    if (now - this.lastMark >= HMI.OverviewMap.MARK_MS) this.mark(now);
  }

  // The pictures: the example state, the prototype opened at each page.
  draw(now) {
    this.lastDraw = now;
    const live = this.app.matrix;
    const opts = HMI.variants.snapshot();
    const navs = {};
    for (const c of this.cards) {
      if (!navs[c.variant]) {
        const sim = HMI.DeviceSim.example(now);
        navs[c.variant] = { sim, nav: new HMI.Navigator(HMI.structures[c.variant], sim, now) };
      }
      const { sim, nav } = navs[c.variant];
      const m = c.matrix;
      m.look = live.look === "led" ? "flat" : live.look; // round dots are mush at 2 px per LED
      m.depthBits = live.depthBits;
      m.oeClocks = live.oeClocks;
      m.adapted = live.adapted;
      m.diffusionMm = live.diffusionMm;
      m.roomLight = live.roomLight;
      m.clear();
      nav.openAt(c.row + "/" + c.page.id, now);
      const res = HMI.scenes.prototype.drawView(m, nav.view(now), sim, opts, now);
      m.render();
      // Zones the page does not fit into, so that the map shows them all at once.
      const over = Object.keys(res.overflow);
      const t = over.length ? "overflows: " + over.map((z) => z + (typeof res.overflow[z] === "string" ? " (" + res.overflow[z] + ")" : "")).join(", ") : "";
      if (c.over.textContent !== t) c.over.textContent = t;
    }
  }

  // Focus and dimming after the current situation of the prototype.
  mark(now) {
    this.lastMark = now;
    const scene = this.app.scenes.prototype;
    if (!scene) return;
    // The prototype has another structure now: the map follows it.
    if (this.show === "one" && this.shown !== this.current()) {
      this.build();
      if (this.onFollow) this.onFollow(this.shown);
    }
    const nav = scene.nav;
    const awake = nav.display !== "dark";
    for (const c of this.cards) {
      const mine = c.variant === scene.variant;
      const exists = mine && nav.rowAvailable(c.row) && nav.pages(c.row).includes(c.page);
      c.el.classList.toggle("absent", !exists);
      const station = c.row + "/" + c.page.id;
      c.el.classList.toggle("focus", mine && awake && nav.focus === station);
      const present = exists ? nav.buttons(c.page) : [];
      for (const ch of c.chips) {
        ch.el.classList.toggle("absent", !present.includes(ch.button));
        ch.el.classList.toggle("focus", mine && awake && present.includes(ch.button) && nav.focus === ch.station);
      }
    }
  }

  // ---- arrows for press and back ------------------------------------------
  // Lines go at right angles through the gaps between the rows. Every arrow
  // gets a lane of its own, so that none lies on another.
  drawArrows() {
    for (const map of this.maps) {
      const { st, inner, svg } = map;
      const base = inner.getBoundingClientRect();
      if (!base.width) continue;
      svg.setAttribute("width", inner.scrollWidth);
      svg.setAttribute("height", inner.scrollHeight);
      const box = (el) => { const r = el.getBoundingClientRect(); return { x: r.left - base.left, y: r.top - base.top, w: r.width, h: r.height }; };
      const cardOf = (rowId, pageId) => map.rows[rowId].querySelector('.map-page[data-station="' + rowId + "/" + pageId + '"]');
      const rowBox = (rowId) => box(map.rows[rowId]);
      const op = HMI.Navigator.openers(st);
      let parts = '<defs><marker id="ah-' + map.key + '" viewBox="0 0 8 8" refX="7" refY="4" markerWidth="7" markerHeight="7" orient="auto-start-reverse">'
        + '<path d="M0,0 L8,4 L0,8 z" fill="currentColor"/></marker></defs>';
      let lane = 0;
      for (const target of Object.keys(op)) {
        const o = op[target];
        // source: the chip of the button, or the page itself
        const srcCard = cardOf(o.row, o.page.id);
        let src = box(srcCard);
        if (o.button) {
          const chip = [...srcCard.querySelectorAll(".map-chip")].find((e) => e.textContent.startsWith(o.button.label));
          if (chip) src = box(chip);
        }
        const firstReal = st.rows[target].pages.find((p) => p.kind !== "back");
        const dst = box(cardOf(target, firstReal.id));
        const backPage = st.rows[target].pages.find((p) => p.kind === "back");
        const srcRow = rowBox(o.row), dstRow = rowBox(target);
        const below = srcRow.y + srcRow.h; // gap under the source row
        const above = dstRow.y;            // gap over the target row
        const adjacent = Math.abs(above - below) < 80;
        const gutter = 6 + lane * 7;

        // press: down from the source, into the target
        const l1 = lane;
        const sx = src.x + src.w / 2 + 6, sy = src.y + src.h;
        const tx = dst.x + dst.w / 2 + 6, ty = dst.y;
        const yA = below + 10 + l1 * 6;
        let pts = adjacent
          ? [[sx, sy], [sx, yA], [tx, yA], [tx, ty]]
          : [[sx, sy], [sx, yA], [gutter, yA], [gutter, above - 10 - l1 * 6], [tx, above - 10 - l1 * 6], [tx, ty]];
        parts += path(pts, "press", false, map.key, "press: opens " + target);
        lane++;

        // back: from “Back” up to where the row was opened
        if (backPage) {
          const b = box(cardOf(target, backPage.id));
          const bx = b.x + b.w / 2 - 6, by = b.y;
          const ex = src.x + src.w / 2 - 6, ey = src.y + src.h;
          const yB = adjacent ? below + 10 + lane * 6 : above - 10 - lane * 6;
          const g2 = 6 + lane * 7;
          pts = adjacent
            ? [[bx, by], [bx, yB], [ex, yB], [ex, ey]]
            : [[bx, by], [bx, yB], [g2, yB], [g2, below + 10 + lane * 6], [ex, below + 10 + lane * 6], [ex, ey]];
          parts += path(pts, "back", true, map.key, "back: to " + o.station);
          lane++;
        }
      }
      svg.innerHTML = parts;
    }

    function path(pts, cls, dashed, key, title) {
      const d = "M" + pts.map((p) => p[0].toFixed(1) + "," + p[1].toFixed(1)).join(" L");
      return '<path class="map-arrow ' + cls + '" d="' + d + '"' + (dashed ? ' stroke-dasharray="4 3"' : "")
        + ' marker-end="url(#ah-' + key + ')"><title>' + title + "</title></path>";
    }
  }
};
