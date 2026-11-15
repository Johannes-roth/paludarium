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
  const W = HMI.config.WIDTH;
  const WHITE = [0.85, 0.85, 0.85], GRAY = [0.4, 0.4, 0.4], DIM = [0.15, 0.15, 0.15];
  const BLUE = [0, 0.3, 1];
  // What can be pressed, with the look “Color” (switch “What can be pressed”):
  // no traffic-light color and not the blue of the maintenance.
  const ACCENT = [0.1, 0.75, 0.9];
  const TRAFFIC = { green: [0, 0.6, 0.15], yellow: [1, 0.75, 0], red: [1, 0, 0] };

  // ---- painter ---------------------------------------------------------------
  // k: brightness of the whole page, dx: a shift to the right in LEDs.
  // The transitions (motion.js) move the finished picture of the page, not
  // the painter, so dx is 0 there.
  // font: the font of the switch “Font” (fonts.js), the placeholder when none
  // is given.
  function painter(m, k, dx = 0, font) {
    const f = font || HMI.fonts.forSwitch("placeholder");
    const p = {
      font: f,
      clipZone: null,
      overflow: {},    // zone name -> true, or why it overflows, e.g. "2 lines, room for 1"
      reason: null,    // set by a block before it draws what may not fit
      focusRect: null, // where the focus mark is, for the glide of the focus (motion.js)
      noMark: false,   // true: the mark is only noted, motion.js draws it on its way
      clip(zone) { p.clipZone = zone; p.reason = null; },
      set(x, y, c, a = 1) {
        const z = p.clipZone;
        if (z && (x < z.x || x >= z.x + z.w || y < z.y || y >= z.y + z.h)) {
          if (p.overflow[z.name] === undefined || p.overflow[z.name] === true) p.overflow[z.name] = p.reason || true;
          return;
        }
        m.set(x + dx, y, c[0] * k * a, c[1] * k * a, c[2] * k * a);
      },
      // Text in the font of the page, y is the top of its cell. Scale 2
      // doubles every pixel, the gap between two characters stays one LED,
      // so that a doubled value still fits the width (fonts.js, advance).
      text(s, x, y, c, scale = 1) {
        f.draw((px, py) => p.set(px, py, c), s, x, y, scale);
      },
    };
    return p;
  }

  // Sizes of text in the font of the painter: width, height of the cell,
  // and the room for text in a zone, 2 LEDs free on each side.
  const textW = (p, s, scale = 1) => p.font.textWidth(s, scale);
  const textH = (p, scale = 1) => p.font.height * scale;
  const lineH = (p) => p.font.lineHeight;
  // Top padding in a zone: two rows where the focus frame needs them.
  const pad = (z) => (z.h >= 9 ? 2 : z.h >= 7 ? 1 : 0);
  const room = (z) => z.w - 4;
  // Left edge of text in a zone, and the x that centers a width in it. The
  // zones of a page are narrower with the chevrons (layout.js, inset).
  const left = (z) => z.x + 2;
  const centered = (z, w) => z.x + Math.floor((z.w - w) / 2);

  // Lines of text one line height apart from y0 that fit into the zone, and
  // the reason for the zone grid when they do not all fit (user, 13.11.2026:
  // “why does it say overflows?”).
  function linesReason(p, z, y0, n) {
    const fits = Math.max(0, Math.floor((z.y + z.h - y0 + p.font.lineGap) / lineH(p)));
    return n > fits ? n + " lines, room for " + fits : null;
  }

  // Color of the state of what the page shows (switch “Status color in the
  // page”): a measured value by its own state, an alarm by its level. Null
  // for pages without a state (structure field “state”).
  function stateColor(v, sim, o, where) {
    if (o.status_color !== where || !v.page.state || !sim.stateOf) return null;
    const k = sim.stateOf(v.page.state);
    return k ? TRAFFIC[k] : null;
  }

  // Signs of a change of level (switch “Signs of a change of level”): up and
  // down like the motion of a change of level, or left and right as before.
  const signs = (o) => (o.level_sign === "horizontal" ? { back: "‹", opens: "›" } : { back: "˄", opens: "˅" });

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

  // The look of everything a press triggers, focused or not (switch “What can
  // be pressed”), so that a button is told apart from a text that only
  // informs (user, 15.11.2026). The focus mark is drawn over it. The rect is
  // the one of the focus mark.
  //   box        a dim frame, the focus frame is the same frame lit
  //   brackets   the left and the right side of that frame: [Seen]
  //   dotted     a dotted line under the text, the focus line is solid
  //   color      nothing here: the text has the accent color (pressColor)
  function pressLook(p, x, y, w, h, o) {
    const c = [0.3, 0.3, 0.3];
    const x0 = x - 2, x1 = x + w + 1, y0 = y - 2, y1 = y + h + 1;
    if (o.press_look === "box") {
      for (let i = x0; i <= x1; i++) { p.set(i, y0, c); p.set(i, y1, c); }
      for (let j = y0 + 1; j < y1; j++) { p.set(x0, j, c); p.set(x1, j, c); }
    } else if (o.press_look === "brackets") {
      for (const [cx, sx] of [[x0, 1], [x1, -1]]) {
        for (let j = y0; j <= y1; j++) p.set(cx, j, GRAY);
        p.set(cx + sx, y0, GRAY); p.set(cx + sx, y1, GRAY);
      }
    } else if (o.press_look === "dotted") {
      for (let i = x; i < x + w; i += 2) p.set(i, y1, GRAY);
    }
  }
  // Color of a text a press triggers: white with the focus, else gray, or
  // dimmer with the focus “Bright”. With the look “Color” the accent color.
  function pressColor(o, focused) {
    if (o.press_look === "color") return focused ? ACCENT : ACCENT.map((q) => q * 0.55);
    if (focused) return WHITE;
    return o.focus === "bright" ? DIM.map((q) => q * 1.8) : GRAY;
  }
  // Rows a pressable text needs under its top padding: its height and what
  // the focus mark or the look adds below.
  const boxed = (o) => o.focus === "frame" || o.press_look === "box" || o.press_look === "brackets";

  // A small arrow up or down, 5 × 5 LEDs times scale (the alert next to a
  // value, “more” in a stack of buttons at scale 0: 3 × 2).
  const ARROW = ["..#..", ".###.", "#.#.#", "..#..", "..#.."];
  function arrow(p, x, y, up, c, scale = 1) {
    ARROW.forEach((row, j) => {
      const r = up ? j : ARROW.length - 1 - j;
      for (let i = 0; i < row.length; i++) if (row[i] === "#") {
        for (let a = 0; a < scale; a++) for (let b = 0; b < scale; b++) p.set(x + i * scale + a, y + r * scale + b, c);
      }
    });
    return 5 * scale;
  }
  function tick(p, x, y, up, c) { // 3 × 2, “more above” or “more below”
    p.set(x + 1, up ? y : y + 1, c); p.set(x, up ? y + 1 : y, c); p.set(x + 2, up ? y + 1 : y, c);
  }

  // ---- blocks in the zones of a page ------------------------------------------

  // Title: up to as many lines as the zone holds. A page that is itself
  // pressed (menu entry, “Back”, “Menu”) has the focus on its title: what a
  // press does is always written (E61).
  function title(p, z, v, sim, o) {
    if (!z.h) return;
    let t = v.title;
    const sg = signs(o);
    if (v.page.kind === "back") t = sg.back + " " + (o.back_label === "target" && v.backTo ? v.backTo : t);
    if (v.page.opens && o.opens_sign === "arrow") t += " " + sg.opens;
    const lines = p.font.wrap(t, room(z));
    const y0 = z.y + pad(z);
    const w = Math.max(...lines.map((l) => textW(p, l)));
    const x0 = o.title_align === "center" ? centered(z, w) : left(z);
    const pressable = !!v.page.do || !!v.inside;
    const focused = v.titleFocus !== undefined ? v.titleFocus : pressable && v.pageFocus;
    let c = o.focus === "bright" && pressable && !focused ? GRAY : WHITE;
    if (pressable && o.press_look === "color") c = pressColor(o, focused);
    c = stateColor(v, sim, o, "title") || c;
    const bar = stateColor(v, sim, o, "line");
    const block = lines.length * lineH(p) - p.font.lineGap;
    if (bar) for (let y = y0; y < y0 + block; y++) p.set(Math.max(z.x, x0 - 2), y, bar);
    p.reason = linesReason(p, z, y0, lines.length) || (focused && o.focus !== "bright" ? "no room for the focus mark" : null);
    lines.forEach((line, i) => {
      const x = o.title_align === "center" ? centered(z, textW(p, line)) : left(z);
      p.text(line, x, y0 + i * lineH(p), c);
    });
    if (pressable) pressLook(p, x0, y0 + p.font.capTop, w, block - p.font.capTop, o);
    if (focused) mark(p, x0, y0 + p.font.capTop, w, block - p.font.capTop, o.focus);
  }

  // Second text: the alarm text, the state of a part, the second line of a
  // menu entry (switch “Second line of a menu entry”).
  function text(p, z, v, sim, o) {
    if (!z.h || !v.body) return;
    if (v.page.kind === "entry" && o.entry_body === "hide") return;
    const lines = p.font.wrap(v.body, room(z));
    const y0 = z.y + Math.min(2, pad(z));
    const c = stateColor(v, sim, o, "value") || GRAY;
    p.reason = linesReason(p, z, y0, lines.length);
    lines.forEach((line, i) => {
      const x = o.title_align === "center" ? centered(z, textW(p, line)) : left(z);
      p.text(line, x, y0 + i * lineH(p), c);
    });
  }

  // The icon of a page (js/icons/, step 7b) in the largest size no higher
  // than `want`, or null when the page names none or the icon is missing.
  // The size that fits, or the one the page names in iconKey (the preview of
  // the icon editor shows the size being drawn).
  function iconBitmap(v, want) {
    if (!v.icon || !HMI.icons) return null;
    const i = v.iconKey ? HMI.icons.get(v.icon) : null;
    if (i && i.sizes[v.iconKey]) return i.sizes[v.iconKey];
    return HMI.icons.pick(v.icon, want);
  }

  // Draws the icon of the page into a box `size` rows high, centered in it,
  // and returns its width. Without an icon of its own: the placeholder, a dim
  // box with the first letter. color: the status color (switch “Status color
  // in the page”: Icon), else gray like the rest that is not read first.
  function icon(p, x, y, size, v, color) {
    const b = iconBitmap(v, size);
    if (b) {
      HMI.icons.draw((px, py) => p.set(px, py, color || GRAY), b, x, y + Math.floor((size - b.h) / 2));
      return b.w;
    }
    placeholderIcon(p, x, y, size, (v.title || "?")[0], color);
    return size;
  }

  function placeholderIcon(p, x, y, size, letter, color) {
    const box = color || DIM;
    for (let i = 0; i < size; i++) {
      p.set(x + i, y, box); p.set(x + i, y + size - 1, box);
      p.set(x, y + i, box); p.set(x + size - 1, y + i, box);
    }
    // The letter in the placeholder font: it has to fit into the box.
    const ph = HMI.fonts.forSwitch("placeholder");
    if (size >= 7) ph.draw((px, py) => p.set(px, py, color || GRAY), letter.toUpperCase(), x + Math.floor((size - 3) / 2), y + Math.floor((size - 5) / 2));
  }

  // Large value of a status page, with the placeholder icon on its left
  // (switches “Value on status pages” and “Icon”). A status page has no
  // buttons, so its template gives the value the bottom zone too (layout.js,
  // “grow”): the large value needs 10 rows, the middle alone has at most 8.
  function value(p, z, v, sim, o) {
    if (!z.h || !v.body) return;
    const scale = o.value === "normal" ? 1 : 2;
    const h = textH(p, scale);
    // The box of the icon: as high as the value, at least 7 rows where the
    // zone has them. An icon of its own may be smaller or larger than it.
    const isize = o.icon === "left" ? Math.max(h, Math.min(7, z.h)) : 0;
    const ib = isize ? iconBitmap(v, isize) : null;
    const ibox = ib ? Math.max(ib.h, h) : isize;
    const tall = Math.max(h, ibox);
    const y = z.y + Math.max(0, Math.floor((z.h - tall) / 2));
    const ty = y + Math.floor((tall - h) / 2);
    const sc = stateColor(v, sim, o, "value");
    // “Number large”: the number doubled, the unit after the first space in
    // the normal font, on the same baseline.
    const cut = o.value === "number" ? v.body.indexOf(" ") : -1;
    let num = cut < 0 ? v.body : v.body.slice(0, cut), unit = cut < 0 ? "" : v.body.slice(cut + 1);
    const nscale = cut < 0 ? scale : 2;
    // The alert of the value while a warning or an alarm is about it and has
    // no page of its own (switch “Warning about a value”): an arrow up or
    // down or the words, in the color of its level (user, 15.11.2026).
    const al = v.alert;
    const alc = al ? TRAFFIC[al.color] : null;
    const words = al && o.alert_mark === "text" ? (al.dir === "low" ? "too low" : "too high") : null;
    const alw = !al ? 0 : words ? textW(p, words) : 5;
    // Everything in one line, measured first, so that it can be centered
    // (switch “Value”).
    const iw = isize ? (ib ? ib.w : isize) + 3 : 0;
    let nw = textW(p, num, nscale), uw = unit ? 3 + textW(p, unit) : 0;
    let total = iw + nw + uw + (al ? 3 + alw : 0);
    // The words leave the unit out where the line is full: “28.4 too high”
    // (user, 15.11.2026).
    if (words && total > room(z) && v.body.includes(" ")) {
      num = v.body.slice(0, v.body.indexOf(" ")); unit = "";
      nw = textW(p, num, nscale); uw = 0;
      total = iw + nw + 3 + alw;
    }
    // The words go under the value where the line has no room for them.
    const below = !!words && total > room(z);
    if (below) total -= 3 + alw;
    let x = o.value_align === "center" ? Math.max(left(z), centered(z, total)) : left(z);
    if (isize) x += icon(p, x, y, ib ? tall : isize, v, stateColor(v, sim, o, "icon")) + 3;
    p.text(num, x, ty, sc || WHITE, nscale);
    x += nw;
    // The unit on the baseline of the doubled number.
    if (unit) { p.text(unit, x + 3, ty + p.font.ascent * 2 - p.font.ascent, sc || GRAY); x += uw; }
    if (!al) return;
    if (words && below) {
      p.reason = "no room for “" + words + "”";
      const wx = o.value_align === "center" ? centered(z, alw) : left(z);
      p.text(words, wx, y + tall + 1, alc);
    } else if (words) p.text(words, x + 3, ty + (nscale - 1) * p.font.ascent, alc);
    else arrow(p, x + 3, ty + Math.max(0, Math.floor((h - 5) / 2)), al.dir !== "low", alc);
  }

  // Remaining time of the maintenance or an action (switch “Countdown”):
  // as m:ss, as a bar that empties, or both. With both, the bar is 2 rows
  // high where the zone has 8 rows, else 1, so that it fits into 7.
  function countdown(p, z, v, sim, o) {
    if (!z.h) return;
    let x = left(z);
    const style = o.countdown;
    const bh = style === "both" ? (z.h >= 8 ? 2 : 1) : 3;
    const tall = style === "both" ? lineH(p) + bh : style === "bar" ? 3 : textH(p);
    const y0 = z.y + Math.max(0, Math.floor((z.h - tall) / 2));
    if (o.icon === "left") {
      const is = Math.max(5, Math.min(7, z.h));
      x += icon(p, x, y0 + Math.floor((tall - is) / 2), is, v, stateColor(v, sim, o, "icon")) + 3;
    }
    if (style !== "bar" && v.body) p.text(v.body, x, y0, WHITE);
    if (style !== "text" && v.countdown) {
      const by = style === "both" ? y0 + lineH(p) : y0;
      const bw = z.x + z.w - 2 - x;
      const share = v.countdown.total > 0 ? Math.max(0, Math.min(1, v.countdown.left / v.countdown.total)) : 0;
      const fill = Math.ceil(share * bw);
      for (let i = 0; i < bw; i++) for (let j = 0; j < bh; j++) p.set(x + i, by + j, i < fill ? GRAY : DIM, i < fill ? 1 : 0.6);
    }
  }

  // Buttons in one row or one under the other (switch “Buttons”), the
  // focused one marked, all of them in the look of “What can be pressed”.
  function buttons(p, z, v, sim, o) {
    if (!z.h || !v.buttons.length) return;
    const widths = v.buttons.map((b) => textW(p, b.label));
    const one = (b, i, x, y) => {
      p.text(b.label, x, y, b.inert ? DIM : pressColor(o, b.focus));
      const h = textH(p) - p.font.capTop;
      // A button that can no longer be pressed (“Seen” after the press) loses the look.
      if (!b.inert) pressLook(p, x, y + p.font.capTop, widths[i], h, o);
      if (b.focus) mark(p, x, y + p.font.capTop, widths[i], h, o.focus);
    };
    if (o.buttons === "stack") return stack(p, z, v, o, widths, one);
    const sum = widths.reduce((a, b) => a + b, 0);
    const n = v.buttons.length;
    // Two boxes side by side share an edge, like a row of keys: the row
    // stays as short as it can. Brackets keep a dark LED between them.
    const min = o.press_look === "box" ? 3 : o.press_look === "brackets" ? 5 : 2;
    let gap = o.press_look === "box" ? 3 : Math.max(4, min), x = left(z);
    if (o.buttons === "spread" && n > 1) gap = Math.max(min, Math.floor((z.w - 4 - sum) / (n - 1)));
    if (o.buttons === "center") x = Math.max(left(z), centered(z, sum + gap * (n - 1)));
    if (o.buttons === "left" && o.press_look !== "box") gap = Math.max(min, Math.min(5, Math.floor((z.w - 4 - sum) / Math.max(1, n - 1))));
    const y = z.y + pad(z);
    v.buttons.forEach((b, i) => { one(b, i, x, y); x += widths[i] + gap; });
  }

  // Buttons one under the other (user, 15.11.2026). As many as the zone
  // holds: with more, the list moves so that the focused one is seen, and a
  // small sign at the right edge says that there are more above or below.
  function stack(p, z, v, o, widths, one) {
    const n = v.buttons.length, h = textH(p);
    const under = boxed(o) ? 2 : o.focus === "underline" || o.press_look === "dotted" ? 2 : 0;
    const pitch = h + (boxed(o) ? 4 : under ? 3 : 2);
    const y0 = z.y + pad(z);
    const fits = Math.max(1, Math.floor((z.h - pad(z) - h - under) / pitch) + 1);
    const f = v.buttons.findIndex((b) => b.focus);
    const first = Math.max(0, Math.min(n - fits, f - fits + 1));
    for (let i = first; i < Math.min(n, first + fits); i++) one(v.buttons[i], i, left(z), y0 + (i - first) * pitch);
    const mx = z.x + z.w - 5;
    if (first > 0) tick(p, mx, z.y + 1, true, GRAY);
    if (first + fits < n) tick(p, mx, z.y + z.h - 3, false, GRAY);
  }

  // ---- blocks on every page -------------------------------------------------------

  // Pagination: one dot per page, special pages in their color, the menu a
  // dot like the others or apart from them (switch “Menu in the pagination”,
  // open_questions, “Pagination”). Buttons do not count (E61).
  function pagination(p, z, v, sim, o) {
    // Inside an entered page (structure B) the pagination is never shown: the
    // turns go over the buttons, not over the pages (user, 13.11.2026).
    const a = v.inside ? 0 : o.pagination === "always" ? 1 : o.pagination === "off" ? 0 : v.paginationAlpha;
    if (a <= 0 || !z.h) return;
    const colors = {
      alarm: sim.alarm && sim.alarm.level === "warning" ? TRAFFIC.yellow : TRAFFIC.red,
      red: TRAFFIC.red, blue: BLUE, white: [1, 1, 1],
    };
    // The gap before each dot: 2 dark LEDs, 5 before the menu when it stands apart.
    const gaps = v.pages.map((pg, i) => (i === 0 ? 0 : pg.dot === "menu" && v.pages[i - 1].dot !== "menu" && o.pag_menu === "apart" ? 5 : 2));
    const total = v.pages.length + gaps.reduce((s, g) => s + g, 0);
    let x = Math.floor((W - total) / 2);
    const y = z.y + z.h - 1;
    v.pages.forEach((pg, i) => {
      x += gaps[i];
      // A status page that shows the alert of its value has the dot of the alarm.
      const c = pg.alert && sim.is("alert:" + pg.alert) ? colors.alarm : colors[pg.dot] || [1, 1, 1];
      const lvl = (i === v.pageIndex ? 1 : 0.25) * a;
      p.set(x, y, c, lvl);
      x += 1;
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

  // Chevrons at the left and the right edge while there is a page to turn
  // to (switch “Chevrons”, user, 15.11.2026). None at an end stop, and none
  // inside an entered page (structure B), where the turns go over the
  // buttons. With motion: after a turn the chevron of its direction lights
  // up and is pulled one LED along with the page, then comes back.
  const CHEVRON_MS = 260;
  function chevrons(p, Z, v, sim, o, t = 0) {
    if (o.chevrons === "off" || v.inside) return;
    const y0 = Z.top.y, y1 = Z.bottom.y + Z.bottom.h;
    const y = Math.floor((y0 + y1) / 2);
    const turn = o.chevrons === "motion" && v.lastTurn ? v.lastTurn : null;
    const q = turn ? (t - turn.t) / CHEVRON_MS : 1;
    const pulse = q >= 0 && q < 1 ? Math.sin(Math.PI * q) : 0; // 0 → 1 → 0
    const side = (dir) => {
      const k = turn && turn.dir === dir ? pulse : 0;
      const c = GRAY.map((g, i) => g * 0.7 + (WHITE[i] - g * 0.7) * k);
      const shift = k > 0.5 ? -dir : 0;
      // “‹” or “›”, 3 LEDs wide and 5 high, its tip on the outermost column.
      const tip = (dir < 0 ? 0 : W - 1) + shift;
      for (let j = -2; j <= 2; j++) p.set(tip - dir * Math.abs(j), y + j, c);
    };
    if (v.prevPage) side(-1);
    if (v.nextPage) side(1);
  }

  // Status bar at the top, if the zone grid has one (switches “Status bar
  // shows” and “Status bar look”). “Where” names only the row: the position
  // in it is what the pagination shows (user, 13.11.2026). Inverted: a lit
  // bar over the whole height of the zone, the text dark in it.
  function statusBar(p, z, v, sim, o, now) {
    if (!z.h) return;
    const inv = o.status_bar_look === "inverted";
    if (inv) for (let y = z.y; y < z.y + z.h; y++) for (let x = 0; x < W; x++) p.set(x, y, GRAY);
    if (o.status_bar === "empty") return;
    const y = z.y + Math.max(0, Math.floor((z.h - (inv ? 0 : 1) - textH(p)) / 2));
    const s = o.status_bar === "temp" ? sim.text("temperature", now) : v.row.toUpperCase();
    p.text(s, inv ? 2 : 1, y, inv ? [0, 0, 0] : GRAY);
  }

  return {
    painter, mark, title, text, value, countdown, buttons,
    pagination, maintenance, statusPixels, statusBar, chevrons, CHEVRON_MS,
    COLORS: { WHITE, GRAY, DIM, BLUE, TRAFFIC },
  };
})();
