// Zones and page templates (step 4).
//
// Zones: the 32 rows of the matrix are cut into horizontal strips, from top
// to bottom: status bar, top, middle, bottom, pagination. The status bar and
// the pagination may have 0 rows, the middle gets what the others leave. The
// numbers come from the switch “Zone grid” (variants.js). Without a row of
// its own the pagination lies on the lowest row of the bottom zone.
//
// Page templates: a template sets which block sits in which zone. A page
// names its template in the structure file (field “template”), otherwise
// its kind decides. The blocks themselves are in blocks.js.
"use strict";

HMI.layout = (function () {
  const W = HMI.config.WIDTH, H = HMI.config.HEIGHT;

  // { bar, top, middle, bottom, pag }, each { name, x, y, w, h }, h may be 0.
  // inset: columns kept free at the left and the right of the page, for the
  // chevrons (INSET). The status bar and the pagination keep the whole width.
  const INSET = 3;
  function zones(spec, inset = 0) {
    const z = typeof spec === "string" ? HMI.variants.parseZones(spec) : spec;
    const middle = H - z.bar - z.top - z.bottom - z.pag;
    let y = 0;
    const strip = (name, h) => { const r = { name, x: 0, y, w: W, h }; y += h; return r; };
    const out = {};
    out.bar = strip("bar", z.bar);
    const page = (name, h) => Object.assign(strip(name, h), { x: inset, w: W - 2 * inset });
    out.top = page("top", z.top);
    out.middle = page("middle", middle);
    out.bottom = page("bottom", z.bottom);
    out.pag = z.pag ? strip("pag", z.pag) : { name: "pag", x: 0, y: H - 1, w: W, h: 1, overlay: true };
    return out;
  }

  // Which block sits in which zone (README, “Page templates”). “buttons”
  // always sits in the bottom zone, where the focus chain goes on (E61).
  // grow: on a page without buttons the block of the middle gets the bottom
  // zone too (zonesOf), so that a large value has room.
  const TEMPLATES = {
    status: { top: "title", middle: "value", bottom: "buttons", grow: true }, // icon and value: temperature, conductivity
    text: { top: "title", middle: "text", bottom: "buttons" },        // text and buttons: alarm, lockout, ATO error, info, test
    action: { top: "title", middle: "countdown", bottom: "buttons" }, // remaining time and “Stop”: action, maintenance
    entry: { top: "title", middle: "text", bottom: "buttons" },       // menu entry, “Back”, “Menu”: the title is pressed
  };

  const BY_KIND = { special: "text", status: "status", entry: "entry", back: "entry", test: "text" };

  function templateOf(page) {
    return page.template || BY_KIND[page.kind] || "text";
  }

  // The zone each block of a template draws in, for one page. With “grow”
  // and no buttons the middle reaches down over the bottom zone.
  // Returns { top, middle, bottom } zones (bottom null when it is taken) and
  // the block names per zone for the zone grid.
  function placement(Z, tpl, hasButtons) {
    const grow = tpl.grow && !hasButtons && Z.bottom.h > 0;
    if (!grow) return { zone: { top: Z.top, middle: Z.middle, bottom: Z.bottom }, blocks: { top: tpl.top, middle: tpl.middle, bottom: tpl.bottom } };
    const middle = Object.assign({}, Z.middle, { h: Z.middle.h + Z.bottom.h });
    return { zone: { top: Z.top, middle, bottom: null }, blocks: { top: tpl.top, middle: tpl.middle, bottom: tpl.middle + " (no buttons)" } };
  }

  // The zones for a set of switches: narrower with the chevrons.
  const zonesFor = (o) => zones(o.zones, o.chevrons && o.chevrons !== "off" ? INSET : 0);

  return { zones, zonesFor, INSET, TEMPLATES, templateOf, placement };
})();
