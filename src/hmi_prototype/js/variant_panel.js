// The design options in the right column (step 4): the zone grid with its
// presets and sliders, one segmented switch per building block, and the
// timeout. Every switch names the item of open_questions it serves, so that
// a decision made with it can be found there.
//
// Every switch has a mark “decided” (✓) left of its label: only for the
// user, it keeps the option chosen when it was set (variants.js, decide).
// Green: the switch shows the decided option. Amber: it shows another one
// now, the hint names the decided one.
"use strict";

HMI.variantPanel = (function () {
  const u = HMI.ui;
  const V = HMI.variants;

  // The mark ✓ before a label, and the hint for a switch that was moved away
  // from its decided option. Returns { sync } to be called after every change.
  function decidable(field, id, labelOf) {
    const label = field.querySelector(".field-label");
    const mark = u.el("button", "decide", "✓");
    mark.type = "button";
    mark.addEventListener("click", () => { mark.blur(); V.decide(id, V.decidedValue(id) === null); });
    label.insertBefore(mark, label.firstChild);
    const away = u.el("div", "decided-away");
    field.appendChild(away);
    function sync() {
      const d = V.decidedValue(id);
      const state = d === null ? "" : d === V.get(id) ? "on" : "away";
      field.dataset.decided = state;
      mark.setAttribute("aria-pressed", String(d !== null));
      mark.title = d === null ? "Mark as decided (only for you, nothing is written into decisions)"
        : "Decided: " + labelOf(d) + ". Click to remove the mark";
      away.textContent = state === "away" ? "Decided: " + labelOf(d) : "";
    }
    sync();
    return sync;
  }

  // The item of open_questions on the right of the label.
  function question(field, text) {
    const q = u.el("span", "field-q", text);
    q.title = "open_questions, “Operation on the device”: " + text;
    const label = field.querySelector(".field-label");
    label.insertBefore(q, label.querySelector(".field-value")); // a slider keeps its value on the right
  }

  function summary(changed, decided) {
    const parts = [changed ? changed + " changed" : "starting values"];
    if (decided) parts.push(decided + " ✓");
    return parts.join(" · ");
  }

  // Zone grid: presets, a slider per zone, the middle gets the rest.
  function zonesSection(onOverlay, overlayOn) {
    const sec = u.section("zones", "Zones", true);
    const presets = u.segmented(V.ZONE_PRESETS, V.get("zones"), (v) => V.set("zones", v));
    const zf = u.field("Zone grid", presets, "Status bar and pagination may have 0 rows");
    question(zf, "Zones of the screen");
    const label = (v) => { const p = V.ZONE_PRESETS.find((x) => x.value === v); return p ? p.label + " (" + v + ")" : v; };
    const syncMark = decidable(zf, "zones", label);
    sec.body.appendChild(zf);

    const NAMES = [["bar", "Status bar", 0, 10], ["top", "Top", 0, 20], ["bottom", "Bottom", 0, 16], ["pag", "Pagination", 0, 2]];
    const sliders = {};
    for (const [key, name, min, max] of NAMES) {
      sliders[key] = u.slider(name, { min, max, value: 0 }, (n) => n + (n === 1 ? " row" : " rows"), (n) => {
        const z = V.parseZones(V.get("zones"));
        z[key] = n;
        const rest = HMI.config.HEIGHT - z.bar - z.top - z.bottom - z.pag;
        if (rest < 0) { sliders[key].set(n + rest); z[key] = n + rest; } // nothing left for the middle
        V.set("zones", [z.bar, z.top, z.bottom, z.pag].join("-"));
      });
      sec.body.appendChild(sliders[key]);
    }
    const middle = u.el("div", "field-hint");
    sec.body.appendChild(middle);
    sec.body.appendChild(u.toggle("Show the zones on the matrix", overlayOn, onOverlay));

    function sync() {
      const v = V.get("zones");
      const z = V.parseZones(v);
      presets.set(v); // no preset pressed when the sliders made a grid of their own
      for (const k of Object.keys(sliders)) if (+sliders[k].input.value !== z[k]) sliders[k].set(z[k]);
      const rest = HMI.config.HEIGHT - z.bar - z.top - z.bottom - z.pag;
      middle.textContent = "Middle gets the rest: " + rest + " rows" + (z.pag ? "" : " · pagination on the lowest row");
      const preset = V.ZONE_PRESETS.find((p) => p.value === v);
      syncMark();
      sec.setSummary((preset ? preset.label : "own") + " · " + [z.bar, z.top, rest, z.bottom, z.pag].join("/") + (V.decidedValue("zones") !== null ? " · ✓" : ""));
    }
    sync();
    return { el: sec.el, sync };
  }

  // One section per group of switches.
  function blocksSection(key, title, group) {
    const sec = u.section(key, title, key === "blocks_page");
    const controls = {};
    const marks = [];
    for (const s of V.SWITCHES.filter((x) => x.group === group)) {
      controls[s.id] = u.segmented(s.options, V.get(s.id), (v) => V.set(s.id, v));
      const f = u.field(s.label, controls[s.id], s.hint);
      question(f, s.question);
      marks.push(decidable(f, s.id, (v) => (s.options.find((o) => o.value === v) || { label: v }).label));
      sec.body.appendChild(f);
    }
    function sync() {
      let changed = 0, decided = 0;
      for (const id of Object.keys(controls)) {
        controls[id].set(V.get(id));
        const d = V.decidedValue(id);
        for (const b of controls[id].querySelectorAll("button")) b.classList.toggle("decided", b.dataset.value === d);
        if (V.get(id) !== V.defaultOf(id)) changed++;
        if (d !== null) decided++;
      }
      marks.forEach((m) => m());
      sec.setSummary(summary(changed, decided));
    }
    sync();
    return { el: sec.el, sync };
  }

  // Timeout of the display (E64): moved here from the left column, it is a
  // design value, not something the device does by itself (user, 13.11.2026).
  function timingSection() {
    const T = V.TIMEOUT;
    const sec = u.section("timing", "Display on and off", true);
    const sl = u.slider(T.label, { min: T.min, max: T.max, value: +V.get("timeout") }, (n) => n + " s", (n) => V.set("timeout", n));
    question(sl, T.question);
    const syncMark = decidable(sl, "timeout", (v) => v + " s");
    sec.body.appendChild(sl);
    sec.body.appendChild(u.el("p", "note", "Dark after this time without input (E64). Starting value " + T.start + " s. Fading in and out: section “Motion”, card “Display on and off”."));
    const controls = {}, marks = [];
    for (const s of V.SWITCHES.filter((x) => x.group === "display")) {
      controls[s.id] = u.segmented(s.options, V.get(s.id), (v) => V.set(s.id, v));
      const f = u.field(s.label, controls[s.id], s.hint);
      question(f, s.question);
      marks.push(decidable(f, s.id, (v) => (s.options.find((o) => o.value === v) || { label: v }).label));
      sec.body.appendChild(f);
    }
    function sync() {
      if (+sl.input.value !== +V.get("timeout")) sl.set(+V.get("timeout"));
      for (const id of Object.keys(controls)) {
        controls[id].set(V.get(id));
        const d = V.decidedValue(id);
        for (const b of controls[id].querySelectorAll("button")) b.classList.toggle("decided", b.dataset.value === d);
      }
      marks.forEach((m) => m());
      syncMark();
      sec.setSummary("timeout " + V.get("timeout") + " s" + (V.decidedValue("timeout") !== null ? " · ✓" : ""));
    }
    sync();
    return { el: sec.el, sync };
  }

  // Link, second window and reset, in the section “Variants”.
  function linkTools(body) {
    const row = u.el("div", "btn-row");
    const out = u.el("input", "link-out");
    out.readOnly = true;
    out.hidden = true;
    row.appendChild(u.button("Copy link", () => {
      out.value = location.href;
      out.hidden = false;
      out.select();
      try { navigator.clipboard.writeText(location.href).catch(() => {}); } catch (e) { /* the selected field stays */ }
    }));
    row.appendChild(u.button("New window", () => window.open(location.href, "_blank")));
    row.appendChild(u.button("Reset", () => V.reset()));
    body.appendChild(row);
    body.appendChild(out);
    const row2 = u.el("div", "btn-row");
    const apply = u.button("Show decided ✓", () => V.applyDecided());
    apply.title = "Sets every switch marked ✓ to the option it was decided with";
    row2.appendChild(apply);
    body.appendChild(row2);
    body.appendChild(u.el("p", "note", "The variants are in the address: two windows side by side compare two of them. ✓ before a switch marks it as decided, only for you."));
    const sync = () => { apply.disabled = V.decidedCount() === 0; };
    sync();
    V.onChange(sync);
  }

  // Saved choices: remembered in the browser after every change, and as a
  // file to keep or to take to another computer (store.js).
  function savedSection() {
    const S = HMI.store;
    const sec = u.section("saved", "Saved choices", false);
    sec.body.appendChild(u.el("p", "note", "Every change is remembered in this browser: the tool opens as you left it. A link with variants in the address wins. As a file: " + S.FILE + "."));
    const row = u.el("div", "btn-row");
    row.appendChild(u.button("Save as file", () => S.exportFile()));
    const pick = u.el("input");
    pick.type = "file";
    pick.accept = ".json,application/json";
    pick.hidden = true;
    const err = u.el("p", "note error");
    pick.addEventListener("change", () => {
      if (pick.files[0]) S.importFile(pick.files[0], (m) => { err.textContent = "Not loaded: " + m; });
      pick.value = "";
    });
    row.appendChild(u.button("Load file", () => pick.click()));
    row.appendChild(u.button("Forget", () => { S.clear(); location.hash = ""; location.reload(); }));
    row.lastChild.title = "Forget everything saved in this browser and open with the starting values. The ✓ marks go too";
    sec.body.appendChild(row);
    sec.body.appendChild(pick);
    sec.body.appendChild(err);
    sec.setSummary("in this browser");
    return { el: sec.el, sync() {} };
  }

  function mount(host, { onOverlay, overlayOn }) {
    const parts = [
      zonesSection(onOverlay, overlayOn),
      blocksSection("blocks_page", "Blocks on a page", "page"),
      blocksSection("blocks_every", "Blocks on every page", "every"),
      blocksSection("sounds", "Sounds", "sound"),
    ];
    for (const p of parts) host.appendChild(p.el);
    V.onChange(() => parts.forEach((p) => p.sync()));
  }

  function mountTiming(host) {
    const t = timingSection();
    host.appendChild(t.el);
    V.onChange(() => t.sync());
  }

  function mountSaved(host) { host.appendChild(savedSection().el); }

  // ---- Motion (step 5) ------------------------------------------------------
  // One card per element that moves (variants.js, MOTION_ELEMENTS), each
  // with its style, duration and easing, and a curve: what the element does
  // over its duration. While it moves on the matrix, a dot runs along the
  // curve (motionTick). Presets at the top set the feel at once.
  const SVG = "http://www.w3.org/2000/svg";
  const M = () => HMI.motion;

  // A small curve: value over progress 0..1, from lo to hi.
  function curve(w, h, cls) {
    const svg = document.createElementNS(SVG, "svg");
    svg.setAttribute("class", "curve" + (cls ? " " + cls : ""));
    svg.setAttribute("viewBox", "0 0 " + w + " " + h);
    svg.setAttribute("width", w); svg.setAttribute("height", h);
    svg.setAttribute("preserveAspectRatio", "none");
    const base = document.createElementNS(SVG, "path"); base.setAttribute("class", "curve-base");
    const path = document.createElementNS(SVG, "path"); path.setAttribute("class", "curve-line");
    const dot = document.createElementNS(SVG, "circle"); dot.setAttribute("class", "curve-dot"); dot.setAttribute("r", "2.5");
    dot.style.display = "none";
    svg.append(base, path, dot);
    let fn = () => 0, lo = 0, hi = 1;
    const pad = 3;
    const X = (p) => pad + p * (w - 2 * pad);
    const Y = (v) => h - pad - ((v - lo) / (hi - lo)) * (h - 2 * pad);
    return {
      el: svg,
      draw(f, range = [0, 1]) {
        fn = f; [lo, hi] = range;
        let d = "";
        for (let i = 0; i <= 60; i++) d += (i ? "L" : "M") + X(i / 60).toFixed(1) + " " + Y(fn(i / 60)).toFixed(1);
        path.setAttribute("d", d);
        base.setAttribute("d", "M" + X(0) + " " + Y(0) + "L" + X(1) + " " + Y(0) + "M" + X(0) + " " + Y(1) + "L" + X(1) + " " + Y(1));
      },
      dot(p) {
        if (p === null) { dot.style.display = "none"; return; }
        dot.style.display = "";
        dot.setAttribute("cx", X(p).toFixed(1)); dot.setAttribute("cy", Y(fn(p)).toFixed(1));
      },
    };
  }

  // What an element does over its duration, for its curve.
  function curveOf(el) {
    const g = (id) => V.get(id), m = M();
    if (el === "page" || el === "level" || el === "focus") {
      if (g(el + "_style") === "cut") return { f: (p) => (p > 0 ? 1 : 0), r: [0, 1] };
      return { f: (p) => m.ease(g(el + "_ease"), p), r: [-0.08, 1.08] };
    }
    if (el === "bounce") {
      if (g("bounce_style") === "off") return { f: () => 0, r: [-0.4, 1] };
      return { f: (p) => m.bounceShape(g("bounce_style"), p), r: [-0.4, 1] };
    }
    if (el === "wake") return { f: (p) => m.ease(g("wake_ease"), p), r: [-0.08, 1.08] };
    if (el === "pag") {
      const a = +g("pag_in_ms"), b = +g("pag_hold_ms"), c = +g("pag_out_ms"), T = a + b + c;
      return { f: (p) => { const t = p * T; return t < a ? t / a : t < a + b ? 1 : c ? Math.max(0, 1 - (t - a - b) / c) : 0; }, r: [0, 1] };
    }
    const T = +g("breath_ms");
    return { f: (p) => m.breath(p * T, T, g("breath_style")), r: [0, 1] };
  }

  function optionLabel(sw, v) { return (sw.options.find((o) => o.value === v) || { label: v }).label; }
  function msText(n) { return n === 0 ? "at once" : n >= 1000 && n % 100 === 0 ? (n / 1000) + " s" : n + " ms"; }

  // The short line in the summary of a card.
  function cardSummary(el) {
    const g = (id) => V.get(id), sw = (id) => V.SWITCHES.find((x) => x.id === id);
    const ease = (id) => optionLabel(sw(id), g(id));
    if (el === "page" || el === "level" || el === "focus") {
      const st = optionLabel(sw(el + "_style"), g(el + "_style"));
      return g(el + "_style") === "cut" ? st : st + " · " + g(el + "_ms") + " ms · " + ease(el + "_ease");
    }
    if (el === "bounce") return g("bounce_style") === "off" ? "Off" : optionLabel(sw("bounce_style"), g("bounce_style")) + " · " + g("bounce_px") + " px · " + g("bounce_ms") + " ms";
    if (el === "wake") return "in " + msText(+g("wake_in_ms")) + " · out " + msText(+g("wake_out_ms")) + " · " + ease("wake_ease");
    if (el === "pag") return "in " + msText(+g("pag_in_ms")) + " · " + msText(+g("pag_hold_ms")) + " · out " + msText(+g("pag_out_ms"));
    return optionLabel(sw("breath_style"), g("breath_style")) + " · " + msText(+g("breath_ms")) + " · " + optionLabel(sw("breath_where"), g("breath_where")).toLowerCase();
  }

  // Controls that do nothing in the chosen style are dimmed, e.g. the
  // duration of a cut.
  function inactive(id) {
    const g = (k) => V.get(k);
    if (/^(page|level|focus)_(ms|ease)$/.test(id)) return g(id.split("_")[0] + "_style") === "cut";
    if (id === "bounce_px" || id === "bounce_ms") return g("bounce_style") === "off";
    if (id === "wake_ease") return +g("wake_in_ms") === 0 && +g("wake_out_ms") === 0;
    if (id === "breath_where") return V.get("status_px") === "off";
    return false;
  }

  // One control of a card: a row of options or a slider, with its mark ✓.
  function motionControl(sw) {
    if (sw.kind === "number") {
      const fmt = (n) => {
        if (sw.unit === "px") return n + " px";
        if (sw.id === "breath_ms") return (n / 1000) + " s";
        if (n === 0) return "at once";
        const fr = HMI.clock.frames(n);
        return n + " ms · " + fr + (fr === 1 ? " frame" : " frames");
      };
      const f = u.slider(sw.label, { min: sw.min, max: sw.max, step: sw.step, value: +V.get(sw.id) }, fmt, (n) => V.set(sw.id, n));
      f.title = sw.unit === "ms" && sw.id !== "breath_ms" ? "Frames of the panel at the frame rate of the emulator" : "";
      const mark = decidable(f, sw.id, (v) => fmt(+v));
      return { el: f, sync() { f.set(+V.get(sw.id)); mark(); } }; // also when only the frame rate changed
    }
    const seg = u.segmented(sw.options, V.get(sw.id), (v) => V.set(sw.id, v));
    const f = u.field(sw.label, seg, sw.hint);
    const mark = decidable(f, sw.id, (v) => optionLabel(sw, v));
    return {
      el: f,
      sync() {
        seg.set(V.get(sw.id));
        const d = V.decidedValue(sw.id);
        for (const b of seg.querySelectorAll("button")) b.classList.toggle("decided", b.dataset.value === d);
        mark();
      },
    };
  }

  const cards = {};
  function motionSection() {
    const sec = u.section("motion", "Motion", true);
    sec.body.appendChild(u.el("p", "note", "Everything that moves on the matrix, one card each. Under the matrix: slow motion, pause and single frames (P, “.”, S)."));
    const presets = u.segmented(V.MOTION_PRESETS.map((p) => ({ value: p.value, label: p.label, title: p.title })), V.motionPreset(), (v) => V.applyMotionPreset(v));
    sec.body.appendChild(u.field("Preset", presets, "Snappy is the starting value. Cut is what the prototype showed before step 5. A preset does not change “Movement” and “Breathes”"));
    const controls = [];
    const px = motionControl(V.SWITCHES.find((x) => x.id === "motion_px"));
    question(px.el, "Transitions");
    controls.push({ id: "motion_px", c: px });
    sec.body.appendChild(px.el);

    for (const el of V.MOTION_ELEMENTS) {
      const d = u.el("details", "sub mcard");
      d.dataset.key = "motion_" + el.id;
      d.open = el.id === "page"; // until the user opens or closes it (persistSections)
      const sum = u.el("summary");
      const head = u.el("span", "mcard-head");
      head.appendChild(u.el("span", "mcard-title", el.label));
      const line = u.el("span", "mcard-sum");
      head.appendChild(line);
      const mini = curve(34, 14, "mini");
      sum.append(head, mini.el);
      d.appendChild(sum);
      const body = u.el("div", "mcard-body");
      const info = u.el("div", "mcard-info");
      const q = u.el("span", "field-q", el.question);
      q.title = "open_questions, “Operation on the device”: " + el.question;
      info.append(u.el("div", "field-hint", el.hint), q);
      const big = curve(240, 48);
      body.append(info, big.el);
      const mine = [];
      for (const sw of V.SWITCHES.filter((x) => x.element === el.id)) {
        const c = motionControl(sw);
        body.appendChild(c.el);
        mine.push({ id: sw.id, c });
        controls.push({ id: sw.id, c });
      }
      d.appendChild(body);
      sec.body.appendChild(d);
      cards[el.id] = {
        big, mini,
        sync() {
          const cv = curveOf(el.id);
          big.draw(cv.f, cv.r); mini.draw(cv.f, cv.r);
          line.textContent = cardSummary(el.id);
          for (const m of mine) m.c.el.classList.toggle("inactive", inactive(m.id));
          const marked = mine.filter((m) => V.decidedValue(m.id) !== null).length;
          d.dataset.decided = marked === mine.length ? "on" : marked ? "some" : "";
        },
      };
    }
    u.persistSections(sec.body);

    function sync() {
      presets.set(V.motionPreset());
      for (const x of controls) x.c.sync();
      for (const k of Object.keys(cards)) cards[k].sync();
      const ids = controls.map((x) => x.id);
      const changed = ids.filter((id) => V.get(id) !== V.defaultOf(id)).length;
      const decided = ids.filter((id) => V.decidedValue(id) !== null).length;
      const preset = V.MOTION_PRESETS.find((p) => p.value === V.motionPreset());
      sec.setSummary((preset ? preset.label : "own") + (changed && !preset ? " · " + changed + " changed" : "") + (decided ? " · " + decided + " ✓" : ""));
    }
    sync();
    return { el: sec.el, sync };
  }

  function mountMotion(host) {
    const m = motionSection();
    host.appendChild(m.el);
    V.onChange(() => m.sync());
    HMI.clock.onChange(() => m.sync()); // the frames next to a duration follow the frame rate
  }

  // Every frame: a dot on the curve of what moves right now.
  function motionTick(list) {
    for (const k of Object.keys(cards)) {
      const a = list.find((x) => x.el === k);
      const p = a ? a.p : null;
      cards[k].big.dot(p);
      cards[k].mini.dot(p);
    }
  }

  return { mount, mountTiming, mountSaved, mountMotion, motionTick, linkTools };
})();
