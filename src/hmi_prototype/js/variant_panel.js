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
    sec.body.appendChild(u.el("p", "note", "Dark after this time without input (E64). Starting value " + T.start + " s. The fade-out lasts 0.6 s."));
    function sync() {
      if (+sl.input.value !== +V.get("timeout")) sl.set(+V.get("timeout"));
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

  return { mount, mountTiming, mountSaved, linkTools };
})();
