// Icons of the matrix (step 7b): the list of icons, drawing an icon in the
// size that fits, and writing the whole set as an icon file. No DOM, so that
// it can be tested without a browser (tests/icon_test.js). The editor is in
// icon_editor.js.
//
// An icon is bitmap data the firmware can take over (E220), in the format of
// the fonts (fonts.js): its rows from top to bottom separated by "|", "#" lit
// and "." dark. One icon can have several sizes, e.g. 7 rows for the normal
// value and 10 for the large one; a page takes the largest that fits
// (pick). It is drawn in one color, the page gives the color (gray, or the
// state with the switch “Status color in the page: Icon”).
//
// The set in the repo is js/icons/set.js. What is drawn in the editor is
// kept in this browser and replaces the set of the repo until “Back to the
// set of the repo”; “Save icons as file” writes it as a new js/icons/set.js.
"use strict";

HMI.icons = (function () {
  const KEY = "hmi_prototype_icons";
  let list = [];
  let repo = [];        // the specs of the repo, for “Back to the set of the repo”
  let edited = false;   // true: the set comes from this browser
  const listeners = [];

  // spec: { id, label, note, sizes: { "<w>x<h>": "rows|..." } }
  function make(spec) {
    const sizes = {};
    for (const s of Object.values(spec.sizes || {})) {
      const rows = s.split("|");
      const b = { w: rows[0].length, h: rows.length, rows };
      sizes[b.w + "x" + b.h] = b;
    }
    return { id: spec.id, label: spec.label || spec.id, note: spec.note || "", sizes };
  }

  const toSpec = (icon) => ({
    id: icon.id, label: icon.label, note: icon.note,
    sizes: Object.fromEntries(Object.entries(icon.sizes).map(([k, b]) => [k, b.rows.join("|")])),
  });

  function emit() { for (const f of listeners) f(); }

  // Called by the file of the repo set, one icon each.
  function add(spec) {
    const icon = make(spec);
    repo = repo.filter((s) => s.id !== spec.id).concat([toSpec(icon)]);
    if (!edited) list = list.filter((i) => i.id !== icon.id).concat([icon]);
    return icon;
  }

  function get(id) { return list.find((i) => i.id === id) || null; }

  // The bitmaps of an icon from the smallest to the largest.
  function bitmaps(icon) {
    return Object.values(icon.sizes).sort((a, b) => a.h - b.h || a.w - b.w);
  }

  // The largest bitmap no higher than maxH, else the smallest one (it then
  // overflows its zone and is marked like any block that does not fit).
  function pick(id, maxH) {
    const icon = typeof id === "string" ? get(id) : id;
    if (!icon) return null;
    const bs = bitmaps(icon);
    if (!bs.length) return null;
    const fit = bs.filter((b) => b.h <= maxH);
    return fit.length ? fit[fit.length - 1] : bs[0];
  }

  // Draws a bitmap with its top left corner at x, y; set(x, y) lights a pixel.
  function draw(set, b, x, y) {
    for (let r = 0; r < b.h; r++) for (let c = 0; c < b.w; c++) if (b.rows[r][c] === "#") set(x + c, y + r);
  }

  // ---- editing (icon_editor.js) ----------------------------------------------
  // Every change goes through here, so that the set is kept in the browser.
  function change(fn) {
    fn(list);
    edited = true;
    keep();
    emit();
  }

  // Rows that do not match the size of the key are refused (false), so that
  // a bitmap never lands under the key of another size.
  function setRows(id, key, rows) {
    const [w, h] = String(key).split("x").map(Number);
    if (!rows || rows.length !== h || rows.some((r) => r.length !== w)) return false;
    change(() => {
      const icon = get(id);
      if (!icon) return;
      icon.sizes[key] = { w, h, rows: rows.slice() };
    });
    return true;
  }

  function addSize(id, w, h) {
    const key = w + "x" + h;
    change(() => {
      const icon = get(id);
      if (!icon || icon.sizes[key]) return;
      // Starts from the nearest size, scaled by nearest neighbor, so that a
      // larger size does not begin empty.
      const from = pick(icon, h);
      const rows = [];
      for (let r = 0; r < h; r++) {
        let s = "";
        for (let c = 0; c < w; c++) {
          const fr = from ? Math.floor(r * from.h / h) : -1, fc = from ? Math.floor(c * from.w / w) : -1;
          s += from && from.rows[fr][fc] === "#" ? "#" : ".";
        }
        rows.push(s);
      }
      icon.sizes[key] = { w, h, rows };
    });
    return key;
  }

  function removeSize(id, key) {
    change(() => { const icon = get(id); if (icon && Object.keys(icon.sizes).length > 1) delete icon.sizes[key]; });
  }

  // An id for a new icon from its name that no icon has yet: “Drop” gives
  // drop, then drop_2, a name without letters icon, icon_2 …
  function freeId(label) {
    const base = String(label).toLowerCase().replace(/[^a-z0-9]+/g, "_").replace(/^_|_$/g, "") || "icon";
    let id = base;
    for (let n = 2; get(id); n++) id = base + "_" + n;
    return id;
  }

  function create(id, label, w = 7, h = 7) {
    if (get(id)) return get(id);
    change((l) => l.push(make({ id, label, sizes: { [w + "x" + h]: Array(h).fill(".".repeat(w)).join("|") } })));
    return get(id);
  }

  function remove(id) { change(() => { list = list.filter((i) => i.id !== id); }); }

  function rename(id, label) { change(() => { const icon = get(id); if (icon) icon.label = label; }); }

  // ---- kept in the browser ------------------------------------------------------
  function keep() {
    try { localStorage.setItem(KEY, JSON.stringify(list.map(toSpec))); } catch (e) { /* kept until reload */ }
  }

  // At the start, after the set of the repo: the set of this browser, if any.
  function restore() {
    let specs = null;
    try { specs = JSON.parse(localStorage.getItem(KEY) || "null"); } catch (e) { specs = null; }
    if (!Array.isArray(specs)) return;
    try { list = specs.map(make); edited = true; } catch (e) { /* broken: the repo set stays */ }
    emit();
  }

  function backToRepo() {
    try { localStorage.removeItem(KEY); } catch (e) { /* ignore */ }
    list = repo.map(make);
    edited = false;
    emit();
  }

  // ---- the set as an icon file ----------------------------------------------------
  function toFile() {
    const out = [
      "// The icons of the matrix (README, “Icon editor”), drawn in the icon editor of",
      "// the HMI prototype. Format: js/icons.js. One HMI.icons.add per icon, each",
      "// size of an icon its rows from top to bottom, \"#\" lit, \".\" dark.",
      "\"use strict\";",
      "",
    ];
    for (const icon of list) {
      out.push("HMI.icons.add({");
      out.push("  id: " + JSON.stringify(icon.id) + ",");
      out.push("  label: " + JSON.stringify(icon.label) + ",");
      if (icon.note) out.push("  note: " + JSON.stringify(icon.note) + ",");
      out.push("  sizes: {");
      for (const b of bitmaps(icon)) {
        out.push("    " + JSON.stringify(b.w + "x" + b.h) + ": [");
        for (const r of b.rows) out.push("      " + JSON.stringify(r) + ",");
        out.push("    ].join(\"|\"),");
      }
      out.push("  },", "});", "");
    }
    return out.join("\n");
  }

  // Reads an icon file back (“Load icons file”). The file is not run: only
  // its data are read.
  function parseFile(text) {
    const specs = [];
    const re = /HMI\.icons\.add\((\{[\s\S]*?\n\})\);/g;
    let m;
    while ((m = re.exec(String(text)))) {
      const json = m[1]
        .replace(/^\s*\/\/.*$/gm, "")
        .replace(/\[([^\]]*)\]\.join\("\|"\)/g, (_, inner) => JSON.stringify(JSON.parse("[" + inner.replace(/,\s*$/, "") + "]").join("|")))
        .replace(/^(\s*)([a-zA-Z_][a-zA-Z0-9_]*):/gm, "$1\"$2\":")
        .replace(/,(\s*[}\]])/g, "$1");
      let spec;
      try { spec = JSON.parse(json); } catch (e) { throw new Error("the icon file could not be read: " + e.message); }
      specs.push(spec);
    }
    if (!specs.length) throw new Error("not an icon file of the tool (no HMI.icons.add)");
    return specs;
  }

  // A loaded set replaces the one of this browser. Two icons with one id
  // are refused: the pages would find only the first.
  function load(specs) {
    const ids = specs.map((s) => s && s.id);
    const twice = ids.find((id, k) => ids.indexOf(id) !== k);
    if (twice !== undefined) throw new Error("two icons have the id " + twice);
    const made = specs.map(make);
    change(() => { list = made; });
  }

  return {
    add, get, pick, draw, bitmaps, setRows, freeId, addSize, removeSize, create, remove, rename,
    restore, backToRepo, toFile, parseFile, load,
    all: () => list.slice(),
    get edited() { return edited; },
    onChange: (f) => listeners.push(f),
  };
})();
