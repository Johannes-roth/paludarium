// The switches of variants.js in the right column (step 4): the zone grid
// with its presets and sliders, then one segmented switch per building block.
// Every switch names the item of open_questions it serves, so that a
// decision made with it can be found there.
"use strict";

HMI.variantPanel = (function () {
  const u = HMI.ui;
  const V = HMI.variants;

  // Zone grid: presets, a slider per zone, the middle gets the rest.
  function zonesSection(onOverlay, overlayOn) {
    const sec = u.section("zones", "Zones", true);
    const presets = u.segmented(V.ZONE_PRESETS, V.get("zones"), (v) => V.set("zones", v));
    const zf = u.field("Zone grid", presets, "Status bar and pagination may have 0 rows");
    const zq = u.el("span", "field-q", "Zones of the screen");
    zq.title = "open_questions, “Operation on the device”: Zones of the screen";
    zf.querySelector(".field-label").appendChild(zq);
    sec.body.appendChild(zf);

    const NAMES = [["bar", "Status bar", 0, 10], ["top", "Top", 0, 20], ["bottom", "Bottom", 0, 16], ["pag", "Pagination", 0, 2]];
    const sliders = {};
    for (const [key, label, min, max] of NAMES) {
      sliders[key] = u.slider(label, { min, max, value: 0 }, (n) => n + (n === 1 ? " row" : " rows"), (n) => {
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
      sec.setSummary((preset ? preset.label : "own") + " · " + [z.bar, z.top, rest, z.bottom, z.pag].join("/"));
    }
    sync();
    return { el: sec.el, sync };
  }

  // One section per group of switches.
  function blocksSection(key, title, group) {
    const sec = u.section(key, title, key === "blocks_page");
    const controls = {};
    for (const s of V.SWITCHES.filter((x) => x.group === group)) {
      controls[s.id] = u.segmented(s.options, V.get(s.id), (v) => V.set(s.id, v));
      const f = u.field(s.label, controls[s.id], s.hint);
      // The item of open_questions on the right of the label.
      const q = u.el("span", "field-q", s.question);
      q.title = "open_questions, “Operation on the device”: " + s.question;
      f.querySelector(".field-label").appendChild(q);
      sec.body.appendChild(f);
    }
    function sync() {
      let changed = 0;
      for (const id of Object.keys(controls)) {
        controls[id].set(V.get(id));
        if (V.get(id) !== V.defaultOf(id)) changed++;
      }
      sec.setSummary(changed ? changed + " changed" : "starting values");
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
    body.appendChild(u.el("p", "note", "The variants are in the address: two windows side by side compare two of them."));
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

  return { mount, linkTools };
})();
