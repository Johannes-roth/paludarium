// Pixel fonts of the matrix (step 7a): the list of fonts, how a text is
// measured, broken into lines and drawn, reading a BDF file, and writing a
// font back as a font file of the tool. No DOM, so that it can be tested
// without a browser (tests/type_test.js). Loading a TTF font needs the
// browser and is in font_loader.js.
//
// A font is bitmap data the firmware can take over (E220): one string per
// character, its rows from top to bottom separated by "|", "#" lit and "."
// dark. Every row is as wide as the step to the next character, its empty
// column(s) on the right included, and every character has the same number
// of rows: the height of the font, ascent (above the baseline) and descent
// (below it) together. A font file in js/fonts/ registers itself with
// HMI.fonts.add({ ... }).
//
// Characters a font does not have are drawn as a box and named in the type
// tester, so that a missing sign is never taken for the design. A font
// without small letters draws them as capitals.
"use strict";

HMI.fonts = (function () {
  const list = [];
  const byId = {};
  const listeners = [];

  // Characters a font file keeps: printable ASCII, Latin-1 and the signs the
  // interface uses. A BDF font often has thousands, the rest is left out.
  const SIGNS = "°·‹›˄˅–—…×→←↑↓✓";
  function keep(code) {
    return (code >= 32 && code <= 126) || (code >= 160 && code <= 255) || SIGNS.includes(String.fromCodePoint(code));
  }

  // ---- a font from its data --------------------------------------------------
  // spec: { id, label, note, license, source, height, ascent, gap, lineGap,
  //         glyphs: { ch: "rows|..." }, uploaded }
  // A font whose data do not fit together is refused with an Error that says
  // why: drawing it would break every page (a loaded or kept font file).
  function make(spec) {
    if (!spec || typeof spec.glyphs !== "object" || !spec.glyphs) throw new Error("the font has no characters");
    const height = spec.height;
    if (!Number.isInteger(height) || height < 3 || height > 32) throw new Error("the font is " + height + " rows high, 3 to 32 are possible");
    if (spec.ascent !== undefined && !(Number.isInteger(spec.ascent) && spec.ascent >= 0 && spec.ascent <= height)) throw new Error("the ascent " + spec.ascent + " does not fit the height " + height);
    const glyphs = {};
    for (const [ch, s] of Object.entries(spec.glyphs)) {
      const rows = typeof s === "string" ? s.split("|") : [];
      const bad = rows.length !== height ? rows.length + " rows instead of " + height
        : !rows[0].length || rows.some((r) => r.length !== rows[0].length) ? "rows of different widths"
        : rows.some((r) => /[^#.]/.test(r)) ? "signs other than # and ." : "";
      if (bad) throw new Error("the character “" + ch + "” has " + bad);
      glyphs[ch] = { w: rows[0].length, rows };
    }
    const ascent = spec.ascent !== undefined ? spec.ascent : height;
    const gap = spec.gap !== undefined ? spec.gap : 1;
    const lineGap = spec.lineGap !== undefined ? spec.lineGap : 1;
    const hasLower = Object.keys(glyphs).some((c) => c >= "a" && c <= "z");
    // Width of the box for a missing character: like an "M" or the widest one.
    const boxW = glyphs.M ? glyphs.M.w : Math.max(2, ...Object.values(glyphs).map((g) => g.w));
    const capRows = glyphs.H ? glyphs.H.rows.findIndex((r) => r.includes("#")) : 0;
    const capTop = capRows < 0 ? 0 : capRows;
    const box = (() => {
      const rows = [];
      for (let y = 0; y < height; y++) {
        let r = "";
        for (let x = 0; x < boxW; x++) {
          const inside = y >= capTop && y < ascent && x < boxW - gap;
          const edge = y === capTop || y === ascent - 1 || x === 0 || x === boxW - gap - 1;
          r += inside && edge ? "#" : ".";
        }
        rows.push(r);
      }
      return { w: boxW, rows, missing: true };
    })();

    const font = {
      id: spec.id, label: spec.label || spec.id, note: spec.note || "", license: spec.license || "", source: spec.source || "",
      uploaded: !!spec.uploaded,
      height, ascent, descent: height - ascent, gap, lineGap,
      capTop, // empty rows above the capitals: the focus mark starts below them
      lineHeight: height + lineGap,
      glyphs,
      has(ch) { return !!glyphs[ch] || (!hasLower && !!glyphs[ch.toUpperCase()]); },
      glyph(ch) {
        return glyphs[ch] || (!hasLower && glyphs[ch.toUpperCase()]) || box;
      },
      // Step to the next character. Scaled, the gap stays one gap, so that a
      // doubled value still fits the width (blocks.js, value).
      advance(ch, scale = 1) { const w = this.glyph(ch).w; return (w - gap) * scale + gap; },
      // Width of a text from its first lit column to the end of its last
      // character, without the gap after it.
      textWidth(text, scale = 1) {
        let w = 0;
        for (const ch of text) w += this.advance(ch, scale);
        return w ? w - gap : 0;
      },
      // Breaks a text at spaces into lines of at most maxPx pixels. A word
      // longer than the line stays whole: it overflows and is marked.
      wrap(text, maxPx) {
        const lines = [];
        let line = "";
        for (const word of String(text).split(" ")) {
          if (!line) line = word;
          else if (this.textWidth(line + " " + word) <= maxPx) line += " " + word;
          else { lines.push(line); line = word; }
        }
        if (line) lines.push(line);
        return lines;
      },
      // Characters of a text the font does not have, each once.
      missing(text) {
        const out = [];
        for (const ch of text) if (!this.has(ch) && !out.includes(ch)) out.push(ch);
        return out;
      },
      // Draws a text with the top of its cell at x, y. set(x, y) lights one
      // pixel; scale 2 doubles every pixel of a character.
      draw(set, text, x, y, scale = 1) {
        for (const ch of text) {
          const g = this.glyph(ch);
          for (let gy = 0; gy < height; gy++) {
            const row = g.rows[gy];
            for (let gx = 0; gx < g.w; gx++) {
              if (row[gx] !== "#") continue;
              for (let sy = 0; sy < scale; sy++) for (let sx = 0; sx < scale; sx++) set(x + gx * scale + sx, y + gy * scale + sy);
            }
          }
          x += this.advance(ch, scale);
        }
      },
      // Characters per line of the given width, counted with an "n": a
      // typical small letter. For a fixed-width font it is exact.
      perLine(maxPx) {
        const a = this.advance(hasLower ? "n" : "N");
        return Math.floor((maxPx + gap) / a);
      },
      spec,
    };
    return font;
  }

  // Adds a font, or replaces the one with the same id.
  function add(spec) {
    const f = make(spec);
    const i = list.findIndex((x) => x.id === f.id);
    if (i >= 0) list[i] = f; else list.push(f);
    byId[f.id] = f;
    for (const fn of listeners) fn("add", f);
    return f;
  }

  function remove(id) {
    const i = list.findIndex((x) => x.id === id);
    if (i < 0) return;
    list.splice(i, 1);
    delete byId[id];
    for (const fn of listeners) fn("remove", { id });
  }

  // ---- BDF ------------------------------------------------------------------
  // BDF (Glyph Bitmap Distribution Format) is a text format for bitmap
  // fonts: a header with the size of the font, then every character with its
  // box and its rows as hexadecimal numbers. Many free pixel fonts come as BDF.
  // Returns the data of a font (spec) or throws an Error that says why not.
  function parseBdf(text, meta = {}) {
    const lines = String(text).split(/\r?\n/);
    if (!/^STARTFONT\b/.test(lines[0] || "")) throw new Error("not a BDF file (it does not begin with STARTFONT)");
    let fontAscent = null, fontDescent = null, bbox = null, name = "", family = "", copyright = "";
    let i = 0;
    const chars = [];
    for (; i < lines.length; i++) {
      const l = lines[i];
      const [key, ...rest] = l.trim().split(/\s+/);
      if (key === "FONT") name = rest.join(" ");
      else if (key === "FAMILY_NAME") family = rest.join(" ").replace(/^"|"$/g, "");
      else if (key === "COPYRIGHT") copyright = rest.join(" ").replace(/^"|"$/g, "");
      else if (key === "FONT_ASCENT") fontAscent = +rest[0];
      else if (key === "FONT_DESCENT") fontDescent = +rest[0];
      else if (key === "FONTBOUNDINGBOX") bbox = rest.map(Number);
      else if (key === "STARTCHAR") {
        const c = { enc: -1, dx: null, bbx: null, rows: [] };
        for (i++; i < lines.length && !/^ENDCHAR/.test(lines[i]); i++) {
          const [k, ...r] = lines[i].trim().split(/\s+/);
          if (k === "ENCODING") c.enc = +r[0];
          else if (k === "DWIDTH") c.dx = +r[0];
          else if (k === "BBX") c.bbx = r.map(Number);
          else if (k === "BITMAP") {
            for (i++; i < lines.length && !/^ENDCHAR/.test(lines[i]); i++) c.rows.push(lines[i].trim());
            i--;
          }
        }
        chars.push(c);
      }
    }
    if (fontAscent === null && bbox) fontAscent = bbox[1] + bbox[3];
    if (fontDescent === null && bbox) fontDescent = -bbox[3];
    if (fontAscent === null || fontDescent === null) throw new Error("the BDF file names no FONT_ASCENT and FONT_DESCENT");
    const height = fontAscent + fontDescent;
    if (height < 3 || height > 32) throw new Error("the font is " + height + " rows high, the matrix has 32");

    const glyphs = {};
    let clipped = 0;
    for (const c of chars) {
      if (c.enc < 0 || !keep(c.enc) || !c.bbx) continue;
      const [bw, bh, bx, by] = c.bbx;
      const dx = c.dx !== null ? c.dx : bbox ? bbox[0] : bw;
      if (dx <= 0) continue;
      const cell = [];
      for (let y = 0; y < height; y++) cell.push(new Array(dx).fill("."));
      c.rows.forEach((hex, r) => {
        const bits = hex.split("").map((h) => parseInt(h, 16).toString(2).padStart(4, "0")).join("");
        const yPix = by + bh - 1 - r;           // above the baseline is positive
        const row = fontAscent - 1 - yPix;      // row in the cell, 0 at the top
        for (let j = 0; j < bw; j++) {
          if (bits[j] !== "1") continue;
          const col = bx + j;
          if (row < 0 || row >= height || col < 0 || col >= dx) { clipped++; continue; }
          cell[row][col] = "#";
        }
      });
      glyphs[String.fromCodePoint(c.enc)] = cell.map((r) => r.join("")).join("|");
    }
    if (!Object.keys(glyphs).length) throw new Error("the BDF file has no characters the matrix can show");
    const label = meta.label || family || name || "BDF font";
    return {
      id: meta.id || "bdf_" + label.toLowerCase().replace(/[^a-z0-9]+/g, "_"),
      label,
      note: meta.note || (name ? "BDF " + name : "BDF"),
      license: meta.license || copyright,
      source: meta.source || "",
      height, ascent: fontAscent, gap: gapOf(glyphs), lineGap: lineGapOf(glyphs),
      glyphs,
      clipped,
    };
  }

  // The empty columns on the right of the letters, the most common count:
  // what lies between two characters (1 in most pixel fonts).
  function gapOf(glyphs) {
    const count = {};
    for (const ch of "ABCDEFGHKLMNOPRSTUVWXYZabcdeghknopqsuvxyz") {
      const g = glyphs[ch];
      if (!g) continue;
      const rows = g.split("|");
      const w = rows[0].length;
      let right = -1;
      for (const r of rows) right = Math.max(right, r.lastIndexOf("#"));
      if (right < 0) continue;
      const n = w - 1 - right;
      count[n] = (count[n] || 0) + 1;
    }
    let best = 1, most = 0;
    for (const [n, k] of Object.entries(count)) if (k > most) { most = k; best = +n; }
    return best;
  }

  // One dark row between two lines, unless the capitals already leave one
  // free at the top of the cell: then a descender never touches the next line.
  function lineGapOf(glyphs) {
    const h = glyphs.H || glyphs.A;
    if (!h) return 1;
    return h.split("|")[0].includes("#") ? 1 : 0;
  }

  // ---- a font as a font file of the tool ----------------------------------------
  // The file registers the font like the built-in ones, so that a font chosen
  // in the type tester can be put into js/fonts/ and the index.html.
  function toFile(font) {
    const s = font.spec;
    const head = {
      id: s.id.replace(/^loaded_/, ""), label: s.label, note: s.note || "", license: s.license || "", source: s.source || "",
      height: font.height, ascent: font.ascent, gap: font.gap, lineGap: font.lineGap,
    };
    const out = [];
    out.push("// Font “" + s.label + "”, " + font.height + " rows (" + font.ascent + " above the baseline, " + font.descent + " below).");
    if (s.note) out.push("// " + s.note);
    if (s.license) out.push("// License: " + s.license);
    out.push("// Written by the type tester of the HMI prototype (README, “Type tester”). Format: js/fonts.js.");
    out.push("\"use strict\";", "", "HMI.fonts.add({");
    for (const [k, v] of Object.entries(head)) out.push("  " + k + ": " + JSON.stringify(v) + ",");
    out.push("  glyphs: {");
    const keys = Object.keys(font.glyphs).sort((a, b) => a.codePointAt(0) - b.codePointAt(0));
    for (const ch of keys) out.push("    " + JSON.stringify(ch) + ": " + JSON.stringify(font.glyphs[ch].rows.join("|")) + ",");
    out.push("  },", "});", "");
    return out.join("\n");
  }

  // Reads a font file written by toFile back (Load font with a .js file).
  // The file is not run: only the object in it is read, as JSON-like data.
  function parseFile(text) {
    const m = String(text).match(/HMI\.fonts\.add\((\{[\s\S]*\})\);?\s*$/);
    if (!m) throw new Error("not a font file of the tool (no HMI.fonts.add)");
    // Keys without quotes and the trailing commas of toFile, made into JSON.
    const json = m[1]
      .replace(/^\s*\/\/.*$/gm, "")
      .replace(/^(\s*)([a-zA-Z_][a-zA-Z0-9_]*):/gm, "$1\"$2\":")
      .replace(/,(\s*[}\]])/g, "$1");
    let spec;
    try { spec = JSON.parse(json); } catch (e) { throw new Error("the font file could not be read: " + e.message); }
    if (!spec.glyphs || !spec.height) throw new Error("the font file has no glyphs or no height");
    return spec;
  }

  // The font the switch “Font” of the prototype names (variants.js): a font
  // id, or "tester" for the font chosen in the type tester, which can be a
  // loaded one. A font that is not there (a loaded one that was removed)
  // falls back to the placeholder.
  let testerId = null;
  function forSwitch(v) {
    const id = v === "tester" ? testerId : v;
    return byId[id] || byId.placeholder || list[0];
  }

  return {
    SIGNS, keep, make, add, remove, parseBdf, parseFile, toFile, gapOf, lineGapOf, forSwitch,
    setTester(id) { testerId = id; },
    get tester() { return testerId; },
    get: (id) => byId[id] || null,
    all: () => list.slice(),
    onChange: (f) => listeners.push(f),
  };
})();
