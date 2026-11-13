// Building blocks of the screen (step 4): one drawing function per block,
// each with the variants of its switch (variants.js). A page template
// (layout.js) sets which block sits in which zone. The firmware is to be
// built the same way later, so this file is nearly its template.
//
// Every block draws through a painter that clips to its zone: what does not
// fit is not drawn, and the zone is marked as overflowing. The tool shows
// that on the zone grid, so that a zone that is too small is seen at once.
//
// Colors are placeholders: white for what has the focus or is read first,
// gray for the rest, dim for what is drawn but not a station.
"use strict";

HMI.blocks = (function () {
  const f = HMI.fontPlaceholder;
  const W = HMI.config.WIDTH;
  const WHITE = [0.85, 0.85, 0.85], GRAY = [0.4, 0.4, 0.4], DIM = [0.15, 0.15, 0.15];
  const BLUE = [0, 0.3, 1];
  const TRAFFIC = { green: [0, 0.6, 0.15], yellow: [1, 0.75, 0], red: [1, 0, 0] };

  // ---- painter ---------------------------------------------------------------
  // k: brightness of the whole page, dx: a shift to the right in LEDs.
  // The transitions (motion.js) move the finished picture of the page, not
  // the painter, so dx is 0 there.
  function painter(m, k, dx = 0) {
    const p = {
      clipZone: null,
      overflow: {},
      focusRect: null, // where the focus mark is, for the glide of the focus (motion.js)
      noMark: false,   // true: the mark is only noted, motion.js draws it on its way
      clip(zone) { p.clipZone = zone; },
      set(x, y, c, a = 1) {
        const z = p.clipZone;
        if (z && (x < z.x || x >= z.x + z.w || y < z.y || y >= z.y + z.h)) { p.overflow[z.name] = true; return; }
        m.set(x + dx, y, c[0] * k * a, c[1] * k * a, c[2] * k * a);
      },
      // Text in the placeholder font, scale 2 doubles every pixel. The gap
      // between two characters stays one LED, so that a doubled value still
      // fits the width (see advance).
      text(s, x, y, c, scale = 1) {
        for (const ch of s) {
          const rows = f.glyph(ch);
          for (let gy = 0; gy < f.height; gy++) for (let gx = 0; gx < f.width; gx++) {
            if (rows[gy][gx] !== "#") continue;
            for (let sy = 0; sy < scale; sy++) for (let sx = 0; sx < scale; sx++) p.set(x + gx * scale + sx, y + gy * scale + sy, c);
          }
          x += advance(scale);
        }
      },
    };
    return p;
  }

  // Step from one character to the next: the glyph scaled, plus one dark LED.
  const advance = (scale = 1) => f.width * scale + (f.advance - f.width);
  const textW = (s, scale = 1) => (s.length ? s.length * advance(scale) - 1 : 0);
  const textH = (scale = 1) => f.height * scale;
  // Top padding in a zone: two rows where the focus frame needs them.
  const pad = (z) => (z.h >= 9 ? 2 : z.h >= 7 ? 1 : 0);
  const maxChars = (w) => Math.floor((w - 4 + 1) / f.advance);

  // Marks the focus around a block of text (switch “Focus”).
  function mark(p, x, y, w, h, style) {
    if (style === "frame" || style === "underline") p.focusRect = { x, y, w, h, style };
    if (p.noMark) return;
    if (style === "frame") {
      for (let i = x - 2; i <= x + w + 1; i++) { p.set(i, y - 2, WHITE); p.set(i, y + h + 1, WHITE); }
      for (let j = y - 1; j <= y + h; j++) { p.set(x - 2, j, WHITE); p.set(x + w + 1, j, WHITE); }
    } else if (style === "underline") {
      for (let i = x - 1; i <= x + w; i++) p.set(i, y + h + 1, WHITE);
    }
  }

  // ---- blocks in the zones of a page ------------------------------------------

  // Title: up to as many lines as the zone holds. A page that is itself
  // pressed (menu entry, “Back”, “Menu”) has the focus on its title: what a
  // press does is always written (E61).
  function title(p, z, v, sim, o) {
    if (!z.h) return;
    let t = v.title;
    if (v.page.kind === "back") t = "‹ " + (o.back_label === "target" && v.backTo ? v.backTo : t);
    if (v.page.opens && o.opens_sign === "arrow") t += " ›";
    const lines = f.wrap(t, maxChars(z.w));
    const y0 = z.y + pad(z);
    const w = Math.max(...lines.map((l) => textW(l)));
    const x0 = o.title_align === "center" ? Math.floor((z.w - w) / 2) : 2;
    const focused = v.page.do && v.pageFocus;
    const c = o.focus === "bright" && v.page.do && !focused ? GRAY : WHITE;
    lines.forEach((line, i) => {
      const x = o.title_align === "center" ? Math.floor((z.w - textW(line)) / 2) : 2;
      p.text(line, x, y0 + i * 6, c);
    });
    if (focused) mark(p, x0, y0, w, lines.length * 6 - 1, o.focus);
  }

  // Second text: the alarm text, the state of a part, the second line of a
  // menu entry (switch “Second line of a menu entry”).
  function text(p, z, v, sim, o) {
    if (!z.h || !v.body) return;
    if (v.page.kind === "entry" && o.entry_body === "hide") return;
    const lines = f.wrap(v.body, maxChars(z.w));
    const y0 = z.y + Math.min(2, pad(z));
    lines.forEach((line, i) => {
      const x = o.title_align === "center" ? Math.floor((z.w - textW(line)) / 2) : 2;
      p.text(line, x, y0 + i * 6, GRAY);
    });
  }

  // Placeholder icon: a dim box with the first letter, until the icon editor.
  function icon(p, x, y, size, letter) {
    for (let i = 0; i < size; i++) {
      p.set(x + i, y, DIM); p.set(x + i, y + size - 1, DIM);
      p.set(x, y + i, DIM); p.set(x + size - 1, y + i, DIM);
    }
    if (size >= 7) p.text(letter, x + Math.floor((size - 3) / 2), y + Math.floor((size - 5) / 2), GRAY);
  }

  // Large value of a status page, with the placeholder icon on its left
  // (switches “Value on status pages” and “Icon”). A status page has no
  // buttons, so its template gives the value the bottom zone too (layout.js,
  // “grow”): the large value needs 10 rows, the middle alone has at most 8.
  function value(p, z, v, sim, o) {
    if (!z.h || !v.body) return;
    const scale = o.value === "normal" ? 1 : 2;
    const h = textH(scale);
    const isize = o.icon === "left" ? Math.max(h, Math.min(7, z.h)) : 0;
    const tall = Math.max(h, isize);
    const y = z.y + Math.max(0, Math.floor((z.h - tall) / 2));
    let x = 2;
    if (isize) {
      icon(p, x, y, isize, (v.title || "?")[0]);
      x += isize + 3;
    }
    const ty = y + Math.floor((tall - h) / 2);
    // “Number large”: the number doubled, the unit after the first space in
    // the normal font, on the same baseline.
    const cut = o.value === "number" ? v.body.indexOf(" ") : -1;
    if (cut < 0) { p.text(v.body, x, ty, WHITE, scale); return; }
    const num = v.body.slice(0, cut), unit = v.body.slice(cut + 1);
    p.text(num, x, ty, WHITE, 2);
    p.text(unit, x + textW(num, 2) + 3, ty + h - textH(1), GRAY);
  }

  // Remaining time of the maintenance or an action (switch “Countdown”):
  // as m:ss, as a bar that empties, or both. With both, the bar is 2 rows
  // high where the zone has 8 rows, else 1, so that it fits into 7.
  function countdown(p, z, v, sim, o) {
    if (!z.h) return;
    let x = 2;
    const style = o.countdown;
    const bh = style === "both" ? (z.h >= 8 ? 2 : 1) : 3;
    const tall = style === "both" ? 6 + bh : style === "bar" ? 3 : 5;
    const y0 = z.y + Math.max(0, Math.floor((z.h - tall) / 2));
    if (o.icon === "left") {
      const is = Math.max(5, Math.min(7, z.h));
      icon(p, x, y0 + Math.floor((tall - is) / 2), is, (v.title || "?")[0]);
      x += is + 3;
    }
    if (style !== "bar" && v.body) p.text(v.body, x, y0, WHITE);
    if (style !== "text" && v.countdown) {
      const by = style === "both" ? y0 + 6 : y0;
      const bw = z.w - 2 - x;
      const share = v.countdown.total > 0 ? Math.max(0, Math.min(1, v.countdown.left / v.countdown.total)) : 0;
      const fill = Math.ceil(share * bw);
      for (let i = 0; i < bw; i++) for (let j = 0; j < bh; j++) p.set(x + i, by + j, i < fill ? GRAY : DIM, i < fill ? 1 : 0.6);
    }
  }

  // Buttons in one row (switch “Buttons”), the focused one marked.
  function buttons(p, z, v, sim, o) {
    if (!z.h || !v.buttons.length) return;
    const widths = v.buttons.map((b) => textW(b.label));
    const sum = widths.reduce((a, b) => a + b, 0);
    const n = v.buttons.length;
    let gap = 4, x = 2;
    if (o.buttons === "spread" && n > 1) gap = Math.max(2, Math.floor((z.w - 4 - sum) / (n - 1)));
    if (o.buttons === "center") x = Math.max(2, Math.floor((z.w - (sum + gap * (n - 1))) / 2));
    if (o.buttons === "left") gap = Math.max(2, Math.min(5, Math.floor((z.w - 4 - sum) / Math.max(1, n - 1))));
    const y = z.y + pad(z);
    v.buttons.forEach((b, i) => {
      let c = b.focus ? WHITE : b.inert ? DIM : GRAY;
      if (o.focus === "bright" && !b.focus && !b.inert) c = DIM.map((q) => q * 1.8);
      p.text(b.label, x, y, c);
      if (b.focus) mark(p, x, y, widths[i], 5, o.focus);
      x += widths[i] + gap;
    });
  }

  // ---- blocks on every page -------------------------------------------------------

  // Pagination: one dot per page, special pages in their color, the menu as a
  // dash (open_questions, “Pagination”). Buttons do not count (E61).
  function pagination(p, z, v, sim, o) {
    const a = o.pagination === "always" ? 1 : o.pagination === "off" ? 0 : v.paginationAlpha;
    if (a <= 0 || !z.h) return;
    const colors = {
      alarm: sim.alarm && sim.alarm.level === "warning" ? TRAFFIC.yellow : TRAFFIC.red,
      red: TRAFFIC.red, blue: BLUE, white: [1, 1, 1],
    };
    const widths = v.pages.map((pg) => (pg.dot === "dash" ? 2 : 1));
    const total = widths.reduce((s, w) => s + w, 0) + 2 * (v.pages.length - 1);
    let x = Math.floor((W - total) / 2);
    const y = z.y + z.h - 1;
    v.pages.forEach((pg, i) => {
      const c = colors[pg.dot] || [1, 1, 1];
      const lvl = (i === v.pageIndex ? 1 : 0.25) * a;
      for (let w = 0; w < widths[i]; w++) p.set(x + w, y, c, lvl);
      x += widths[i] + 2;
    });
  }

  // Maintenance visible on every page (E64), switch “Maintenance everywhere”.
  function maintenance(p, v, sim, o, t) {
    if (!sim.is("maintenance")) return;
    const H = HMI.config.HEIGHT;
    const style = o.maintenance;
    if (style === "dot") p.set(W - 1, 0, BLUE);
    else if (style === "blink") { if (Math.floor(t / 500) % 2 === 0) p.set(W - 1, 0, BLUE); }
    else if (style === "line") for (let x = 0; x < W; x++) p.set(x, 0, BLUE, 0.6);
    else if (style === "frame") {
      for (let x = 0; x < W; x++) { p.set(x, 0, BLUE, 0.5); p.set(x, H - 1, BLUE, 0.5); }
      for (let y = 1; y < H - 1; y++) { p.set(0, y, BLUE, 0.5); p.set(W - 1, y, BLUE, 0.5); }
    }
  }

  // Status pixels in the traffic-light color on every page, drawn last so that
  // they stay visible over the maintenance indicator (E124). Switch “Status
  // pixels on every page”.
  // With “Breathes: on every page too” they breathe like in the dark, but
  // never below 30 %, so that they stay readable (switches of “Breathing”).
  function statusPixels(p, v, sim, o, t = 0) {
    if (o.status_px === "off") return;
    const H = HMI.config.HEIGHT;
    const c = TRAFFIC[sim.trafficLight()];
    const a = o.breath_where === "every" ? 0.3 + 0.7 * HMI.motion.breath(t, Number(o.breath_ms), o.breath_style) : 1;
    if (o.status_px === "corner") p.set(W - 1, H - 1, c, a);
    else for (let y = 12; y < 20; y++) p.set(W - 1, y, c, a);
  }

  // Status bar at the top, if the zone grid has one (switch “Status bar shows”).
  function statusBar(p, z, v, sim, o, now) {
    if (!z.h || o.status_bar === "empty") return;
    const y = z.y + Math.max(0, Math.floor((z.h - 1 - 5) / 2));
    let s = "";
    if (o.status_bar === "temp") s = sim.text("temperature", now);
    else s = v.row.toUpperCase() + " " + (v.pageIndex + 1) + "/" + v.pages.length;
    p.text(s, 1, y, GRAY);
  }

  return {
    painter, mark, title, text, value, countdown, buttons,
    pagination, maintenance, statusPixels, statusBar,
    COLORS: { WHITE, GRAY, DIM, BLUE, TRAFFIC },
  };
})();
