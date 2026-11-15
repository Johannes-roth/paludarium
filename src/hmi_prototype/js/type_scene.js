// The tab “Type & icons”, half “Type” (step 7a): pixel fonts side by side
// with every interface text, the texts too long for one line marked red
// (README, “Type tester”). The half “Icons” is the icon editor (step 7b,
// icon_editor.js); a switch at the top of the left column chooses the half.
// On the matrix one text in one font, in the real look of the
// emulator; turning goes from text to text, a press to the next font that is
// compared. Under the matrix the sheet: one row per text, one column per font.
//
// The fonts are in js/fonts/ (fonts.js), “Load font” adds one from a file
// (font_loader.js). The texts come from the glossary (interface_texts.js),
// from the pages of the prototype, or are typed in.
"use strict";

HMI.scenes = HMI.scenes || {};

let pageTextsCache = null; // HMI.scenes.type.pageTexts

HMI.scenes.type = class {
  static label = "Type & icons";

  constructor() {
    const builtIn = HMI.fonts.all().filter((f) => !f.uploaded).map((f) => f.id);
    this.st = Object.assign({
      font: "fixed_5x7",   // the font on the matrix and of the switch “Font: Tester”
      compare: builtIn,    // the fonts in the sheet
      source: "glossary",  // glossary, pages or own
      all: false,          // glossary: also rejected texts and Apple's names
      own: "Start maintenance\nWater in device\nSeen",
      caps: false,         // all texts in capitals
      width: 60,           // room for a line: 60 = 2 LEDs free on each side
      cell: 2,             // pixels per LED in the sheet
      i: 0,                // the text on the matrix
      mode: "type",        // the half of the tab: type or icons
      icon: null,          // the icon being drawn (icon_editor.js)
      size: null,          // its size, e.g. "7x7"
      preview: "status",   // the icon on the matrix: status, action or alone
    }, (HMI.store && HMI.store.get("typeTester")) || {});
    if (!HMI.fonts.get(this.st.font)) this.st.font = "placeholder";
    HMI.fonts.setTester(this.st.font);
    this.main = null;
    this.ui = {};
    this.icons = HMI.IconEditor ? new HMI.IconEditor(this.st, () => this.keep()) : null;
  }
  get iconMode() { return this.st.mode === "icons" && !!this.icons; }

  // ---- state ------------------------------------------------------------------
  font() { return HMI.fonts.get(this.st.font) || HMI.fonts.forSwitch("placeholder"); }
  compared() { return this.st.compare.map((id) => HMI.fonts.get(id)).filter(Boolean); }

  keep() { if (HMI.store) HMI.store.save({ typeTester: Object.assign({}, this.st) }); }

  set(part, redraw = true) {
    Object.assign(this.st, part);
    if ("font" in part) HMI.fonts.setTester(this.st.font);
    this.keep();
    if (redraw) this.refresh();
  }

  // The texts of the chosen source: { text, where }.
  texts() {
    let list;
    if (this.st.source === "pages") list = HMI.scenes.type.pageTexts();
    else if (this.st.source === "own") list = this.st.own.split("\n").map((t) => t.trim()).filter(Boolean).map((text) => ({ text, where: "your own text" }));
    else list = (HMI.interfaceTexts || []).filter((t) => this.st.all || (!t.rejected && !t.foreign));
    return list.map((t) => Object.assign({}, t, { shown: this.st.caps ? t.text.toUpperCase() : t.text }));
  }

  // Every text the pages of the prototype show, in the example state of the
  // overview map: titles, second lines and buttons, with the signs of the
  // starting values (˄ Back, Menu ˅). Each text once.
  // The pages do not change while the tool runs, so the list is made once:
  // with the source “Pages” the matrix asks for it in every frame.
  static pageTexts() {
    if (pageTextsCache) return pageTextsCache;
    const out = [], seen = new Set();
    const addText = (text, where) => {
      if (!text || seen.has(text)) return;
      seen.add(text);
      out.push({ text, where });
    };
    for (const key of Object.keys(HMI.structures || {})) {
      const st = HMI.structures[key];
      const sim = HMI.DeviceSim.example(0);
      const nav = new HMI.Navigator(st, sim, 0);
      for (const rowId of Object.keys(st.rows)) {
        for (const page of st.rows[rowId].pages) {
          nav.openAt(rowId + "/" + page.id, 0);
          const v = nav.view(0);
          let title = v.title;
          if (v.page.kind === "back") title = "˄ " + title;
          if (v.page.opens) title += " ˅";
          addText(title, "title of " + rowId + "/" + page.id);
          if (v.body) addText(v.body, "second line of " + rowId + "/" + page.id);
          for (const b of v.buttons) addText(b.label, "button on " + rowId + "/" + page.id);
        }
      }
    }
    pageTextsCache = out;
    return out;
  }

  // ---- the encoder -----------------------------------------------------------------
  turn(dir) {
    if (this.iconMode) return this.icons.turn(dir);
    const n = this.texts().length;
    const i = Math.max(0, Math.min(n - 1, this.st.i + dir)); // end stop (E60)
    if (i !== this.st.i) { this.st.i = i; this.keep(); this.markCurrent(true); }
  }

  // A press: the next font that is compared.
  press() {
    if (this.iconMode) return this.icons.press();
    const ids = this.compared().map((f) => f.id);
    if (!ids.length) return;
    const k = ids.indexOf(this.st.font);
    this.set({ font: ids[(k + 1) % ids.length] });
  }

  current() {
    const list = this.texts();
    if (!list.length) return null;
    if (this.st.i >= list.length) this.st.i = list.length - 1;
    return { t: list[this.st.i], i: this.st.i, n: list.length };
  }

  // What a text does in a font: its width, its lines, missing characters.
  // shown: the lines that fit the 32 rows of the matrix whole, from row 2.
  static measure(font, text, room) {
    const w = font.textWidth(text);
    const lines = font.wrap(text, room);
    const word = lines.some((l) => font.textWidth(l) > room); // a word alone is too long
    const shown = lines.filter((l, k) => 2 + k * font.lineHeight + font.height <= 32).length;
    return { w, lines, long: w > room, word, shown, missing: font.missing(text) };
  }

  status() {
    if (this.iconMode) return this.icons.status();
    const c = this.current();
    if (!c) return "no texts";
    const f = this.font();
    const r = HMI.scenes.type.measure(f, c.t.shown, this.st.width);
    return "text " + (c.i + 1) + " of " + c.n + " · " + f.label + " · " + r.w + " px, room for " + this.st.width +
      (r.long ? " · " + r.lines.length + " lines" : "") + (r.shown < r.lines.length ? ", " + r.shown + " fit the matrix" : "") + (r.missing.length ? " · missing " + r.missing.join(" ") : "");
  }

  // ---- the matrix ---------------------------------------------------------------------
  // The text as a title would show it: from 2 LEDs on the left, broken into
  // lines at spaces. Lines after the first have a red mark on the left edge,
  // what still does not fit the room is drawn red.
  draw(m, t) {
    if (this.iconMode) { this.icons.draw(m, t); return; }
    m.clear();
    const c = this.current();
    if (!c) return;
    const f = this.font();
    const room = this.st.width;
    const x0 = (64 - room) / 2;
    const lines = f.wrap(c.t.shown, room);
    lines.forEach((line, k) => {
      const y = 2 + k * f.lineHeight;
      if (y + f.height > m.h) return;
      f.draw((x, yy) => {
        const out = x >= x0 + room;
        if (out) m.set(x, yy, 1, 0, 0); else m.set(x, yy, 0.85, 0.85, 0.85);
      }, line, x0, y);
      if (k > 0) for (let yy = y; yy < y + f.height; yy++) m.set(0, yy, 1, 0, 0);
    });
    const shown = lines.filter((l, k) => 2 + k * f.lineHeight + f.height <= m.h).length;
    if (shown < lines.length && shown > 0) {
      const y = 2 + (shown - 1) * f.lineHeight;
      for (let yy = y; yy < y + f.height; yy++) m.set(m.w - 1, yy, 1, 0, 0);
    }
  }

  // ---- left column ------------------------------------------------------------------------
  mountLeft(col) {
    const u = HMI.ui;
    this.ui.mode = u.segmented([
      { value: "type", label: "Type", title: "Pixel fonts with every interface text (type tester)" },
      { value: "icons", label: "Icons", title: "Draw the icons pixel by pixel (icon editor)" },
    ], this.st.mode, (v) => this.set({ mode: v }));
    const modeBox = u.el("div", "mode-box");
    modeBox.appendChild(this.ui.mode);
    col.appendChild(modeBox);
    this.ui.typeBox = u.el("div");
    this.ui.iconBox = u.el("div");
    col.appendChild(this.ui.typeBox);
    col.appendChild(this.ui.iconBox);
    if (this.icons) {
      const pv = u.section("icon_preview", "Preview", true);
      this.ui.preview = u.segmented([
        { value: "status", label: "Status", title: "Temperature, the icon left of the value. An icon higher than 7 rows with the large value" },
        { value: "action", label: "Action", title: "A running fog session with its countdown" },
        { value: "alone", label: "Alone", title: "Every size of the icon side by side, the one being drawn bright" },
      ], this.st.preview, (v) => this.set({ preview: v }));
      pv.body.appendChild(u.field("On the matrix", this.ui.preview));
      pv.body.appendChild(u.el("p", "note", "The pages use the design options of the click-through, with “Icon on status pages: Left of the value”."));
      this.icons.mountLeft(this.ui.iconBox);
      this.ui.iconBox.appendChild(pv.el);
    }
    col = this.ui.typeBox;
    const fonts = u.section("type_fonts", "Fonts", true);
    this.ui.fonts = fonts;
    this.ui.fontList = u.el("div", "font-list");
    fonts.body.appendChild(this.ui.fontList);

    const file = u.el("input");
    file.type = "file";
    file.accept = ".bdf,.ttf,.otf,.woff,.woff2,.js";
    file.hidden = true;
    const msg = u.el("p", "note font-msg");
    file.addEventListener("change", async () => {
      const chosen = file.files && file.files[0];
      file.value = "";
      file.blur();
      if (!chosen) return;
      msg.textContent = "reading " + chosen.name + " …";
      msg.dataset.bad = "";
      try {
        const f = await HMI.fontLoader.load(chosen, { px: this.st.px || 8 });
        const compare = this.st.compare.includes(f.id) ? this.st.compare : this.st.compare.concat(f.id);
        this.set({ font: f.id, compare });
        msg.textContent = "Loaded: " + f.label + ", " + Object.keys(f.glyphs).length + " characters.";
      } catch (e) {
        msg.textContent = "Not loaded: " + e.message + ".";
        msg.dataset.bad = "1";
      }
    });
    const row = u.el("div", "btn-row");
    row.appendChild(u.button("Load font …", () => file.click()));
    row.appendChild(u.button("Save as font file", () => HMI.fontLoader.save(this.font())));
    fonts.body.appendChild(row);
    fonts.body.appendChild(file);
    const px = u.slider("Size of TTF and OTF", { min: 5, max: 16, value: this.st.px || 8 }, (n) => n + " px", (n) => this.set({ px: n }, false));
    fonts.body.appendChild(px);
    fonts.body.appendChild(msg);
    fonts.body.appendChild(u.el("p", "note", "BDF, TTF, OTF, WOFF or a font file of the tool. A loaded font stays in this browser. For the repo: “Save as font file” saves the font on the matrix as a file for js/fonts/."));

    const texts = u.section("type_texts", "Texts", true);
    this.ui.texts = texts;
    this.ui.source = u.segmented([
      { value: "glossary", label: "Glossary", title: "The interface texts of the glossary, project/glossary.md" },
      { value: "pages", label: "Pages", title: "Every title, second line and button of the pages of the prototype, in the example state of the overview map" },
      { value: "own", label: "Own", title: "Texts you type in, one per line" },
    ], this.st.source, (v) => { this.set({ source: v, i: 0 }); });
    texts.body.appendChild(u.field("Texts from", this.ui.source));
    this.ui.all = u.toggle("Also rejected texts and Apple's names", this.st.all, (v) => this.set({ all: v, i: 0 }));
    texts.body.appendChild(this.ui.all);
    const own = u.el("textarea", "own-texts");
    own.rows = 6;
    own.value = this.st.own;
    own.spellcheck = false;
    own.addEventListener("input", () => this.set({ own: own.value }));
    this.ui.own = own;
    texts.body.appendChild(own);
    texts.body.appendChild(u.toggle("All in capitals", this.st.caps, (v) => this.set({ caps: v })));
    texts.body.appendChild(u.field("Room for a line", u.segmented([
      { value: "60", label: "60 LEDs", title: "2 LEDs free on each side, like the titles of the pages" },
      { value: "64", label: "64 LEDs", title: "The whole width" },
    ], String(this.st.width), (v) => this.set({ width: +v }))));
    texts.body.appendChild(u.field("Pictures in the sheet", u.segmented([
      { value: "2", label: "2 px" }, { value: "3", label: "3 px" },
    ], String(this.st.cell), (v) => this.set({ cell: +v }))));

    const how = u.section("type_about", "How to read it", false);
    how.body.innerHTML = `<ul class="plain">
      <li><b>Turn</b> goes from text to text, <b>press</b> to the next font that is compared. The matrix shows the text as a title: broken into lines, a red mark left of every further line.</li>
      <li><b>Sheet</b> under the matrix: every text in one line per font. <span class="bad">Red</span>: too long for one line, the part beyond the room in red. <span class="warn">Amber</span>: the font lacks a character, it is drawn as a box.</li>
      <li>A click on a picture puts that text and font on the matrix, a click on the name of a font only the font.</li>
      <li>On the pages of the prototype: switch “Font” under “Blocks on every page”, “Tester” is the font on the matrix here.</li>
    </ul>`;

    col.appendChild(fonts.el);
    col.appendChild(texts.el);
    col.appendChild(how.el);
    HMI.fonts.onChange(() => this.refresh());
    this.refresh();
  }

  fontList() {
    const u = HMI.ui;
    const box = this.ui.fontList;
    if (!box) return;
    box.innerHTML = "";
    for (const f of HMI.fonts.all()) {
      const line = u.el("div", "font-row");
      line.dataset.on = String(f.id === this.st.font);
      const cb = u.el("input");
      cb.type = "checkbox";
      cb.checked = this.st.compare.includes(f.id);
      cb.title = "In the sheet";
      cb.addEventListener("change", () => {
        cb.blur();
        const compare = cb.checked ? HMI.fonts.all().map((x) => x.id).filter((id) => id === f.id || this.st.compare.includes(id))
          : this.st.compare.filter((id) => id !== f.id);
        this.set({ compare });
      });
      line.appendChild(cb);
      const name = u.button(f.label, () => this.set({ font: f.id }), "font-name");
      name.title = "On the matrix" + (f.note ? ": " + f.note : "");
      line.appendChild(name);
      if (f.uploaded) {
        const x = u.button("×", () => {
          HMI.fontLoader.remove(f.id);
          const compare = this.st.compare.filter((id) => id !== f.id);
          this.set({ compare, font: this.st.font === f.id ? "fixed_5x7" : this.st.font });
        }, "font-x");
        x.title = "Remove the loaded font from this browser";
        line.appendChild(x);
      }
      line.appendChild(u.el("div", "font-info", HMI.scenes.type.info(f, this.st.width)));
      box.appendChild(line);
    }
  }

  // “12 per line · capitals 4 × 6 · 7 rows”: what the names of
  // open_questions, “Pixel font and labels”, compare.
  static info(f, room) {
    const g = f.glyph("H");
    let top = -1, bottom = -1, right = -1, left = 99;
    g.rows.forEach((r, y) => {
      if (r.includes("#")) { if (top < 0) top = y; bottom = y; left = Math.min(left, r.indexOf("#")); right = Math.max(right, r.lastIndexOf("#")); }
    });
    const caps = top < 0 ? "" : " · capitals " + (right - left + 1) + " × " + (bottom - top + 1);
    return f.perLine(room) + " per line" + caps + " · " + f.height + " rows" + (f.uploaded ? " · loaded" : "");
  }

  // ---- the sheet under the matrix ------------------------------------------------------------
  mountMain(el) {
    this.main = HMI.ui.el("div");
    el.appendChild(this.main);
    if (this.icons) {
      this.iconMain = HMI.ui.el("div", "icon-editor");
      el.appendChild(this.iconMain);
      this.icons.mountMain(this.iconMain);
    }
    this.refresh();
  }

  refresh() {
    if (this.ui.mode) {
      this.ui.mode.set(this.st.mode);
      this.ui.typeBox.hidden = this.iconMode;
      this.ui.iconBox.hidden = !this.iconMode;
      if (this.ui.preview) this.ui.preview.set(this.st.preview);
    }
    if (this.main) this.main.hidden = this.iconMode;
    if (this.iconMain) this.iconMain.hidden = !this.iconMode;
    if (this.icons) this.icons.refresh();
    this.fontList();
    if (this.ui.source) {
      this.ui.source.set(this.st.source);
      this.ui.all.hidden = this.st.source !== "glossary";
      this.ui.own.hidden = this.st.source !== "own";
      this.ui.fonts.setSummary(this.compared().length + " compared · " + this.font().label);
      this.ui.texts.setSummary(this.texts().length + " texts" + (this.st.caps ? " · capitals" : ""));
    }
    this.sheet();
  }

  sheet() {
    const el = this.main;
    if (!el) return;
    const u = HMI.ui;
    const S = HMI.scenes.type;
    const fonts = this.compared();
    const list = this.texts();
    const room = this.st.width;
    const cell = this.st.cell;
    el.innerHTML = "";
    const head = u.el("div", "type-head");
    const longCount = fonts.map((f) => list.filter((t) => S.measure(f, t.shown, room).long).length);
    head.appendChild(u.el("span", "", list.length + " texts · room for a line " + room + " LEDs"));
    el.appendChild(head);
    if (!fonts.length) { el.appendChild(u.el("p", "note", "No font is compared: tick one under “Fonts” on the left.")); return; }

    const table = u.el("table", "type-sheet");
    const tr = u.el("tr");
    tr.appendChild(u.el("th", "", "Text"));
    tr.appendChild(u.el("th", "num", "chars"));
    fonts.forEach((f, k) => {
      const th = u.el("th", "font-head");
      th.dataset.on = String(f.id === this.st.font);
      const b = u.button(f.label, () => this.set({ font: f.id }), "font-name");
      th.appendChild(b);
      th.appendChild(u.el("div", "font-info", S.info(f, room)));
      const miss = [];
      for (const t of list) for (const ch of f.missing(t.shown)) if (!miss.includes(ch)) miss.push(ch);
      th.appendChild(u.el("div", longCount[k] ? "bad" : "good", longCount[k] + " of " + list.length + " too long"));
      if (miss.length) th.appendChild(u.el("div", "warn", "missing: " + miss.join(" ")));
      tr.appendChild(th);
    });
    const thead = u.el("thead");
    thead.appendChild(tr);
    table.appendChild(thead);
    const tbody = u.el("tbody");
    this.rows = [];
    list.forEach((t, i) => {
      const row = u.el("tr");
      const td = u.el("td", "type-text");
      td.appendChild(u.el("div", "", t.shown));
      td.appendChild(u.el("div", "where", t.where + (t.rejected ? " · rejected" : "")));
      row.appendChild(td);
      row.appendChild(u.el("td", "num", String([...t.shown].length)));
      for (const f of fonts) {
        const r = S.measure(f, t.shown, room);
        const c = u.el("td", "type-cell" + (r.long ? " long" : "") + (r.missing.length ? " missing" : ""));
        c.appendChild(S.picture(f, t.shown, room, cell));
        c.title = f.label + ": " + r.w + " px, room for " + room +
          (r.long ? "\n" + r.lines.length + " lines: " + r.lines.join(" | ") + (r.word ? "\na word alone is too long for the line" : "") : "") +
          (r.missing.length ? "\nmissing: " + r.missing.join(" ") : "");
        c.addEventListener("click", () => { this.st.i = i; this.set({ font: f.id }); });
        row.appendChild(c);
      }
      tbody.appendChild(row);
      this.rows.push(row);
    });
    table.appendChild(tbody);
    el.appendChild(table);
    this.markCurrent(false);
  }

  markCurrent(scroll) {
    if (!this.rows) return;
    this.rows.forEach((r, i) => r.classList.toggle("current", i === this.st.i));
    const r = this.rows[this.st.i];
    if (scroll && r && r.scrollIntoView) r.scrollIntoView({ block: "nearest" });
  }

  // One text in one line, as the LEDs of the matrix and 16 more on the right,
  // so that one sees how far it overflows. The room in white, beyond it red,
  // the edge of the matrix as a line.
  static picture(f, text, room, cell) {
    const W = 64 + 16, H = f.height + 2;
    const cv = document.createElement("canvas");
    cv.width = W * cell; cv.height = H * cell;
    cv.style.width = cv.width + "px"; cv.style.height = cv.height + "px";
    const ctx = cv.getContext("2d");
    ctx.fillStyle = "#050505";
    ctx.fillRect(0, 0, cv.width, cv.height);
    ctx.fillStyle = "#1a0606";
    ctx.fillRect(64 * cell, 0, 16 * cell, cv.height); // beyond the matrix
    const x0 = (64 - room) / 2;
    f.draw((x, y) => {
      if (x >= W) return;
      ctx.fillStyle = x >= x0 + room ? "#ff3030" : "#e6e6e6";
      ctx.fillRect(x * cell, y * cell, cell, cell);
    }, text, x0, 1);
    return cv;
  }
};
