// The icon editor (step 7b), the second half of the tab “Type & icons”:
// icons drawn pixel by pixel in every size they have (icons.js). On the
// matrix the icon on a page of the prototype, in the real look; turning goes
// from icon to icon, a press to the next size.
//
// Painting: a click lights a dark pixel or darkens a lit one, dragging goes
// on with the same. Every change is kept in this browser at once (icons.js).
"use strict";

HMI.IconEditor = class {
  constructor(st, keep) {
    this.st = st;          // the state of the tab: icon, size, preview (type_scene.js)
    this.keepState = keep; // saves the state of the tab
    this.undo = [];        // earlier states of the bitmap being drawn: { id, key, rows }
    this.ui = {};
    this.cell = 22;        // pixels per LED in the editor
    this.check();
    HMI.icons.onChange(() => { this.check(); this.refresh(); });
  }

  // The chosen icon and size, or the first that exists.
  icon() { return HMI.icons.get(this.st.icon); }
  bitmap() { const i = this.icon(); return i ? i.sizes[this.st.size] || null : null; }
  check() {
    const all = HMI.icons.all();
    if (!this.icon() && all.length) this.st.icon = all[0].id;
    const i = this.icon();
    if (i && !i.sizes[this.st.size]) this.st.size = HMI.icons.bitmaps(i).map((b) => b.w + "x" + b.h)[0];
    // Another icon or size, also after “Remove size” or “Delete icon”: the steps back belong to the bitmap before.
    const sel = this.st.icon + "/" + this.st.size;
    if (sel !== this.sel) this.undo = [];
    this.sel = sel;
  }
  choose(part) {
    Object.assign(this.st, part);
    if ("icon" in part || "size" in part) this.undo = [];
    this.check();
    this.keepState();
    this.refresh();
  }

  // ---- the encoder -----------------------------------------------------------------
  turn(dir) {
    const ids = HMI.icons.all().map((i) => i.id);
    const k = ids.indexOf(this.st.icon);
    const n = Math.max(0, Math.min(ids.length - 1, k + dir)); // end stop (E60)
    if (n !== k) this.choose({ icon: ids[n] });
  }
  press() {
    const i = this.icon();
    if (!i) return;
    const keys = HMI.icons.bitmaps(i).map((b) => b.w + "x" + b.h);
    this.choose({ size: keys[(keys.indexOf(this.st.size) + 1) % keys.length] });
  }
  status() {
    const i = this.icon(), b = this.bitmap();
    if (!i || !b) return "no icon";
    const ids = HMI.icons.all().map((x) => x.id);
    return "icon " + (ids.indexOf(i.id) + 1) + " of " + ids.length + " · " + i.label + " · " + b.w + " × " + b.h + (HMI.icons.edited ? " · drawn in this browser" : "");
  }

  // ---- the matrix: the icon on a page ------------------------------------------------
  // “Status page”: Temperature with the value as the switch “Value on status
  // pages” has it, the icon left of it. “Action page”: a fog session with
  // its countdown. “Alone”: every size of the icon side by side.
  draw(m, t) {
    m.clear();
    const i = this.icon();
    if (!i) return;
    if (this.st.preview === "alone") {
      let x = 2;
      for (const b of HMI.icons.bitmaps(i)) {
        const y = Math.floor((m.h - b.h) / 2);
        const k = b.w + "x" + b.h === this.st.size ? 0.85 : 0.4;
        HMI.icons.draw((px, py) => m.set(px, py, k, k, k), b, x, y);
        x += b.w + 4;
      }
      return;
    }
    const S = HMI.scenes.prototype;
    if (!this.nav) {
      this.sim = HMI.DeviceSim.example(0);
      this.nav = new HMI.Navigator(HMI.structures.a, this.sim, 0);
    }
    this.nav.openAt(this.st.preview === "action" ? "carousel/action" : "carousel/temperature", 0);
    const v = this.nav.view(0);
    v.icon = i.id;
    v.paginationAlpha = 0;
    const o = Object.assign(HMI.variants.snapshot(), { icon: "left" });
    // On the status page the size being drawn is the one shown, whatever
    // the font (iconKey, blocks.js): the value is made large for an icon
    // higher than 7 rows, as the switch “Value on status pages” would. The
    // action page picks the size that fits its zone (blocks.js, countdown),
    // at most 7 rows.
    if (this.st.preview === "status") v.iconKey = this.st.size;
    const b = this.bitmap();
    if (b && this.st.preview === "status" && b.h > 7 && o.value === "normal") o.value = "large";
    if (b && this.st.preview === "status" && b.h <= 7 && o.value !== "normal") o.value = "normal";
    this.frame = S.drawView(m, v, this.sim, o, t);
  }

  // ---- left column ------------------------------------------------------------------
  mountLeft(box) {
    const u = HMI.ui;
    const list = u.section("icon_list", "Icons", true);
    this.ui.list = list;
    this.ui.items = u.el("div", "icon-list");
    list.body.appendChild(this.ui.items);
    const name = u.el("input", "icon-new");
    name.type = "text";
    name.placeholder = "Name of a new icon";
    const add = u.button("New icon", () => {
      const label = name.value.trim();
      if (!label) { name.focus(); return; }
      const id = HMI.icons.freeId(label);
      HMI.icons.create(id, label);
      name.value = "";
      this.choose({ icon: id });
    });
    name.addEventListener("keydown", (e) => { if (e.key === "Enter") { e.preventDefault(); add.click(); } });
    const row = u.el("div", "btn-row");
    row.appendChild(name);
    row.appendChild(add);
    list.body.appendChild(row);

    const set = u.section("icon_set", "Icon set", true);
    this.ui.set = set;
    const file = u.el("input");
    file.type = "file";
    file.accept = ".js";
    file.hidden = true;
    const msg = u.el("p", "note font-msg");
    file.addEventListener("change", () => {
      const chosen = file.files && file.files[0];
      file.value = "";
      file.blur();
      if (!chosen) return;
      const r = new FileReader();
      r.onload = () => {
        try {
          HMI.icons.load(HMI.icons.parseFile(r.result));
          this.undo = []; // a new set: the steps back belong to the old one
          this.refresh();
          msg.textContent = "Loaded: " + HMI.icons.all().length + " icons.";
          msg.dataset.bad = "";
        } catch (e) { msg.textContent = "Not loaded: " + e.message + "."; msg.dataset.bad = "1"; }
      };
      r.readAsText(chosen);
    });
    const b1 = u.el("div", "btn-row");
    b1.appendChild(u.button("Save icons as file", () => this.save()));
    b1.appendChild(u.button("Load icons file …", () => file.click()));
    set.body.appendChild(b1);
    set.body.appendChild(file);
    this.ui.back = u.button("Back to the set of the repo", () => { this.undo = []; HMI.icons.backToRepo(); });
    set.body.appendChild(this.ui.back);
    set.body.appendChild(msg);
    set.body.appendChild(u.el("p", "note", "What you draw is kept in this browser and shown on the pages of the prototype. For the repo: “Save icons as file” writes the whole set as js/icons/set.js."));

    box.appendChild(list.el);
    box.appendChild(set.el);
  }

  save() {
    const blob = new Blob([HMI.icons.toFile()], { type: "text/javascript" });
    const a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = "set.js";
    document.body.appendChild(a);
    a.click();
    setTimeout(() => { URL.revokeObjectURL(a.href); a.remove(); }, 1000);
  }

  // ---- the editor under the matrix -------------------------------------------------------
  mountMain(el) {
    const u = HMI.ui;
    this.main = el;
    const head = u.el("div", "icon-head");
    this.ui.label = u.el("input", "icon-label");
    this.ui.label.type = "text";
    this.ui.label.title = "Name of the icon";
    this.ui.label.addEventListener("change", () => { const i = this.icon(); if (i && this.ui.label.value.trim()) HMI.icons.rename(i.id, this.ui.label.value.trim()); this.ui.label.blur(); });
    head.appendChild(this.ui.label);
    this.ui.id = u.el("span", "note");
    head.appendChild(this.ui.id);
    this.ui.del = u.button("Delete icon", () => {
      const i = this.icon();
      if (i) HMI.icons.remove(i.id);
    });
    head.appendChild(this.ui.del);
    el.appendChild(head);

    this.ui.sizes = u.el("div", "icon-sizes");
    el.appendChild(this.ui.sizes);

    const work = u.el("div", "icon-work");
    this.ui.canvas = u.el("canvas", "icon-grid");
    work.appendChild(this.ui.canvas);
    const tools = u.el("div", "icon-tools");
    const tool = (label, title, fn) => { const b = u.button(label, () => this.edit(fn)); b.title = title; tools.appendChild(b); return b; };
    this.ui.undo = u.button("Undo", () => this.back());
    this.ui.undo.title = "The step before (Ctrl+Z)";
    tools.appendChild(this.ui.undo);
    tool("Clear", "All dark", (r) => r.map((x) => x.replace(/#/g, ".")));
    tool("Invert", "Lit becomes dark and dark lit", (r) => r.map((x) => x.replace(/[#.]/g, (c) => (c === "#" ? "." : "#"))));
    tool("Mirror ↔", "Left and right swapped", (r) => r.map((x) => x.split("").reverse().join("")));
    tool("Mirror ↕", "Top and bottom swapped", (r) => r.slice().reverse());
    tool("←", "Everything one LED to the left", (r) => r.map((x) => x.slice(1) + "."));
    tool("→", "Everything one LED to the right", (r) => r.map((x) => "." + x.slice(0, -1)));
    tool("↑", "Everything one LED up", (r) => r.slice(1).concat([".".repeat(r[0].length)]));
    tool("↓", "Everything one LED down", (r) => [".".repeat(r[0].length)].concat(r.slice(0, -1)));
    work.appendChild(tools);
    el.appendChild(work);
    el.appendChild(u.el("p", "note", "Click lights or darkens a pixel, drag to go on. On the matrix: the icon on a page, “Preview” on the left. Turning goes from icon to icon, a press to the next size."));

    this.paint();
    window.addEventListener("keydown", (e) => {
      if (this.main.hidden || this.main.offsetParent === null) return;
      const t = e.target;
      if (t && (t.tagName === "INPUT" || t.tagName === "TEXTAREA")) return; // their own undo
      if ((e.ctrlKey || e.metaKey) && e.key === "z") { e.preventDefault(); this.back(); }
    });
    this.refresh();
  }

  // Painting with the mouse on the grid.
  paint() {
    const cv = this.ui.canvas;
    let value = null;
    const at = (e) => {
      const r = cv.getBoundingClientRect();
      return { c: Math.floor((e.clientX - r.left) / this.cell), r: Math.floor((e.clientY - r.top) / this.cell) };
    };
    const put = (e) => {
      const b = this.bitmap();
      if (!b) return;
      const { c, r } = at(e);
      if (r < 0 || c < 0 || r >= b.h || c >= b.w) return;
      if (value === null) {
        value = b.rows[r][c] === "#" ? "." : "#";
        this.remember(b);
      }
      if (b.rows[r][c] === value) return;
      const rows = b.rows.slice();
      rows[r] = rows[r].slice(0, c) + value + rows[r].slice(c + 1);
      HMI.icons.setRows(this.icon().id, this.st.size, rows);
    };
    cv.addEventListener("mousedown", (e) => { if (e.button === 0) { e.preventDefault(); value = null; put(e); } });
    cv.addEventListener("mousemove", (e) => { if (value !== null && e.buttons & 1) put(e); });
    window.addEventListener("mouseup", () => { value = null; });
  }

  edit(fn) {
    const b = this.bitmap();
    if (!b) return;
    this.remember(b);
    HMI.icons.setRows(this.icon().id, this.st.size, fn(b.rows.slice()));
  }

  remember(b) { this.undo.push({ id: this.icon().id, key: this.st.size, rows: b.rows.slice() }); }

  // One step back, only into the icon and size it was taken from.
  back() {
    const step = this.undo.pop();
    if (!step) return;
    const i = HMI.icons.get(step.id);
    if (!i || !i.sizes[step.key]) { this.undo = []; this.refresh(); return; }
    HMI.icons.setRows(step.id, step.key, step.rows);
  }

  refresh() {
    this.list();
    if (!this.main) return;
    const u = HMI.ui;
    const i = this.icon(), b = this.bitmap();
    this.ui.label.value = i ? i.label : "";
    this.ui.id.textContent = i ? "id " + i.id + (i.note ? " · " + i.note : "") : "";
    this.ui.del.disabled = !i;
    this.ui.undo.disabled = !this.undo.length;
    if (this.ui.back) this.ui.back.disabled = !HMI.icons.edited;
    if (this.ui.set) this.ui.set.setSummary(HMI.icons.edited ? "drawn in this browser" : "as in the repo");

    // Sizes: one chip per size, then a new size.
    const box = this.ui.sizes;
    box.innerHTML = "";
    if (i) {
      for (const bm of HMI.icons.bitmaps(i)) {
        const key = bm.w + "x" + bm.h;
        const chip = u.button(bm.w + " × " + bm.h, () => this.choose({ size: key }), "size-chip");
        chip.setAttribute("aria-pressed", String(key === this.st.size));
        box.appendChild(chip);
      }
      const w = u.el("input", "size-in"); w.type = "number"; w.min = 1; w.max = 32; w.value = b ? b.w : 7; w.title = "Width in LEDs";
      const h = u.el("input", "size-in"); h.type = "number"; h.min = 1; h.max = 32; h.value = b ? b.h : 7; h.title = "Height in LEDs";
      box.appendChild(w); box.appendChild(u.el("span", "note", "×")); box.appendChild(h);
      box.appendChild(u.button("Add size", () => {
        const ww = Math.max(1, Math.min(32, Math.round(+w.value))), hh = Math.max(1, Math.min(32, Math.round(+h.value)));
        const key = HMI.icons.addSize(i.id, ww, hh);
        this.choose({ size: key });
      }));
      const rm = u.button("Remove size", () => HMI.icons.removeSize(i.id, this.st.size));
      rm.disabled = Object.keys(i.sizes).length < 2;
      box.appendChild(rm);
    }

    // The grid: every LED as a square, lit white, the center lines faint.
    const cv = this.ui.canvas;
    const c = this.cell;
    if (!b) { cv.width = cv.height = 0; return; }
    cv.width = b.w * c + 1; cv.height = b.h * c + 1;
    const ctx = cv.getContext("2d");
    ctx.fillStyle = "#060606";
    ctx.fillRect(0, 0, cv.width, cv.height);
    for (let r = 0; r < b.h; r++) for (let k = 0; k < b.w; k++) {
      ctx.fillStyle = b.rows[r][k] === "#" ? "#e6e6e6" : "#151517";
      ctx.fillRect(k * c + 1, r * c + 1, c - 1, c - 1);
    }
    ctx.fillStyle = "rgba(77,163,255,0.35)";
    if (b.w > 2) ctx.fillRect(Math.floor(b.w / 2) * c + (b.w % 2 ? Math.floor(c / 2) : 0), 0, 1, cv.height);
    if (b.h > 2) ctx.fillRect(0, Math.floor(b.h / 2) * c + (b.h % 2 ? Math.floor(c / 2) : 0), cv.width, 1);
  }

  // The list in the left column: every icon with its sizes as small pictures.
  list() {
    const u = HMI.ui;
    const box = this.ui.items;
    if (!box) return;
    box.innerHTML = "";
    for (const i of HMI.icons.all()) {
      const row = u.el("button", "icon-item");
      row.type = "button";
      row.dataset.on = String(i.id === this.st.icon);
      row.addEventListener("click", () => { row.blur(); this.choose({ icon: i.id }); });
      const pics = u.el("span", "icon-pics");
      for (const b of HMI.icons.bitmaps(i)) pics.appendChild(HMI.IconEditor.picture(b, 2));
      row.appendChild(pics);
      row.appendChild(u.el("span", "icon-name", i.label));
      row.appendChild(u.el("span", "font-info", HMI.icons.bitmaps(i).map((b) => b.w + "×" + b.h).join(" · ")));
      box.appendChild(row);
    }
    this.ui.list.setSummary(HMI.icons.all().length + " icons" + (HMI.icons.edited ? " · drawn here" : ""));
  }

  static picture(b, cell) {
    const cv = document.createElement("canvas");
    cv.width = b.w * cell; cv.height = b.h * cell;
    const ctx = cv.getContext("2d");
    ctx.fillStyle = "#e6e6e6";
    HMI.icons.draw((x, y) => ctx.fillRect(x * cell, y * cell, cell, cell), b, 0, 0);
    return cv;
  }
};
