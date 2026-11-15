// Loading a font into the type tester (step 7a), with the button “Load
// font”: Chrome lets a file opened by double-click read a file the user
// chooses, but not load one from the folder by itself (E220).
//
//   .bdf               bitmap font as text, read by fonts.js (parseBdf)
//   .ttf .otf .woff(2) an outline font: the browser draws every character at
//                      the chosen size in pixels, and every pixel that is at
//                      least half covered is lit. That works only for pixel
//                      fonts drawn for exactly this size, other fonts get
//                      ragged edges
//   .js                a font file of the tool, as “Save as font file” writes it
//
// Loaded fonts are kept in the browser (localStorage), so that they are still
// there at the next start. They are not in the repo: to put one there, save
// it as a font file, it goes into js/fonts/ with a <script> line in index.html.
"use strict";

HMI.fontLoader = (function () {
  const KEY = "hmi_prototype_fonts";

  const ext = (name) => (String(name).match(/\.([a-z0-9]+)$/i) || [, ""])[1].toLowerCase();
  const base = (name) => String(name).replace(/\.[^.]+$/, "");
  const idOf = (label) => "loaded_" + label.toLowerCase().replace(/[^a-z0-9]+/g, "_").replace(/^_|_$/g, "");

  function readText(file) {
    return new Promise((ok, fail) => {
      const r = new FileReader();
      r.onload = () => ok(r.result);
      r.onerror = () => fail(new Error("the file could not be read"));
      r.readAsText(file);
    });
  }
  function readBuffer(file) {
    return new Promise((ok, fail) => {
      const r = new FileReader();
      r.onload = () => ok(r.result);
      r.onerror = () => fail(new Error("the file could not be read"));
      r.readAsArrayBuffer(file);
    });
  }

  // An outline font drawn at size px into pixels (see above).
  async function rasterize(buffer, label, px) {
    const family = "hmi_" + Date.now().toString(36);
    let face;
    try {
      face = new FontFace(family, buffer);
      await face.load();
    } catch (e) { throw new Error("the browser cannot read this font"); }
    document.fonts.add(face);
    try {
      const cv = document.createElement("canvas");
      cv.width = px * 4 + 8; cv.height = px * 3;
      const ctx = cv.getContext("2d", { willReadFrequently: true });
      ctx.font = px + "px \"" + family + "\"";
      const mt = ctx.measureText("Hg");
      const ascent = Math.round(mt.fontBoundingBoxAscent || mt.actualBoundingBoxAscent || px * 0.8);
      const descent = Math.round(mt.fontBoundingBoxDescent || mt.actualBoundingBoxDescent || px * 0.2);
      const height = ascent + descent;
      if (height < 3 || height > 32) throw new Error("at " + px + " px the font is " + height + " rows high");
      // A character the font does not have is drawn by the browser from
      // another font. Drawn twice, once with a monospace and once with a
      // serif font behind it: where both pictures are the same, the
      // character is the font's own. Unless the character is missing in
      // both as well: then the browser takes the same system font both
      // times. So each picture is also compared with the one of its
      // fallback alone, and a character that looks like both fallbacks is
      // missing.
      const draw = (ch, behind, own = true) => {
        ctx.font = px + "px " + (own ? "\"" + family + "\", " : "") + behind;
        const dx = Math.round(ctx.measureText(ch).width);
        if (dx <= 0 || dx > 32) return null;
        ctx.clearRect(0, 0, cv.width, cv.height);
        ctx.fillStyle = "#fff";
        ctx.textBaseline = "alphabetic";
        ctx.fillText(ch, 0, ascent);
        const img = ctx.getImageData(0, 0, dx, height).data;
        const rows = [];
        for (let y = 0; y < height; y++) {
          let r = "";
          for (let x = 0; x < dx; x++) r += img[(y * dx + x) * 4 + 3] >= 128 ? "#" : ".";
          rows.push(r);
        }
        return rows.join("|");
      };
      const glyphs = {};
      for (let code = 32; code <= 0x2713; code++) {
        if (!HMI.fonts.keep(code)) continue;
        const ch = String.fromCodePoint(code);
        const a = draw(ch, "monospace"), b = draw(ch, "serif");
        if (a === null || a !== b) continue;
        if (code !== 32 && a === draw(ch, "monospace", false) && b === draw(ch, "serif", false)) continue; // borrowed
        glyphs[ch] = a;
      }
      if (!glyphs.A && !glyphs.a) throw new Error("the font has no letters");
      return {
        id: idOf(label + " " + px), label: label + " " + px + " px",
        note: "Loaded from an outline font, drawn at " + px + " px: every pixel at least half covered is lit.",
        license: "", source: "",
        height, ascent, gap: HMI.fonts.gapOf(glyphs), lineGap: HMI.fonts.lineGapOf(glyphs), glyphs,
      };
    } finally {
      document.fonts.delete(face);
    }
  }

  // Reads a chosen file. Returns the added font or throws an Error with the
  // reason, in words for the tool.
  async function load(file, opts = {}) {
    const e = ext(file.name);
    let spec;
    if (e === "bdf") spec = HMI.fonts.parseBdf(await readText(file), { label: base(file.name) });
    else if (e === "js") spec = HMI.fonts.parseFile(await readText(file));
    else if (["ttf", "otf", "woff", "woff2"].includes(e)) spec = await rasterize(await readBuffer(file), base(file.name), opts.px || 8);
    else throw new Error("." + (e || "?") + " is no font format the tool reads: BDF, TTF, OTF, WOFF or a font file of the tool (.js)");
    if (e === "bdf") spec.id = idOf(spec.label);
    if (!/^loaded_/.test(spec.id) && HMI.fonts.get(spec.id) && !HMI.fonts.get(spec.id).uploaded) spec.id = idOf(spec.id); // a copy of a built-in font stays apart
    spec.uploaded = true;
    const f = HMI.fonts.add(spec);
    keep();
    return f;
  }

  // The loaded fonts into the browser, and back at the start.
  function keep() {
    const specs = HMI.fonts.all().filter((f) => f.uploaded).map((f) => f.spec);
    try { localStorage.setItem(KEY, JSON.stringify(specs)); } catch (e) { /* too large or not available: kept until reload */ }
  }
  function restore() {
    let specs = [];
    try { specs = JSON.parse(localStorage.getItem(KEY) || "[]"); } catch (e) { specs = []; }
    let broken = 0;
    for (const s of Array.isArray(specs) ? specs : []) {
      try { HMI.fonts.add(Object.assign({}, s, { uploaded: true })); } catch (e) { broken++; } // a broken entry is left out
    }
    if (broken) keep(); // and is gone at the next start too
  }
  function remove(id) {
    HMI.fonts.remove(id);
    keep();
  }

  // Downloads a font as a font file of the tool (fonts.js, toFile).
  function save(font) {
    const blob = new Blob([HMI.fonts.toFile(font)], { type: "text/javascript" });
    const a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = font.id.replace(/^loaded_/, "") + ".js";
    document.body.appendChild(a);
    a.click();
    setTimeout(() => { URL.revokeObjectURL(a.href); a.remove(); }, 1000);
  }

  return { load, restore, remove, save, rasterize };
})();
