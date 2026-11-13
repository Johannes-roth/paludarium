// The switches for comparing variants (step 4): one switch per open question
// of open_questions, “Operation on the device”, with the variants named there.
// Every switch is “block X: variant A or B” (README, “Building blocks, page
// templates and zones”), so that a decision on one block applies on every page.
//
// The values are starting points of the tool, not decisions: the first option
// of each switch is what the prototype showed before step 4.
//
// The chosen values are in the address after “#” (only those that differ from
// the first option), so that two windows side by side show two variants and a
// link shows someone else exactly the same one.
"use strict";

HMI.variants = (function () {
  // Zone grid: rows of the status bar, the top, the bottom and the pagination,
  // the middle gets the rest of the 32 rows. Written as "bar-top-bottom-pag".
  const ZONE_PRESETS = [
    { value: "0-14-9-1", label: "No bar", title: "No status bar: two title lines at the top, 8 rows for the value" },
    { value: "6-9-9-1", label: "Bar 6", title: "Status bar in the 3 × 5 font with one row of space: 6 of 32 rows" },
    { value: "8-9-9-1", label: "Bar 8", title: "Status bar in a 5 × 7 font with one row of space: 8 of 32 rows, a quarter of the screen" },
  ];

  // group: "page" = blocks of a page, "every" = blocks on every page
  // question: the item of open_questions, “Operation on the device”, it serves
  const SWITCHES = [
    { id: "focus", group: "page", label: "Focus", question: "Mental model of the navigation",
      hint: "Inverted text cannot be read on the LEDs (user, 12.11.2026)",
      options: [
        { value: "frame", label: "Frame", title: "Frame around the text" },
        { value: "underline", label: "Line", title: "Line under the text" },
        { value: "bright", label: "Bright", title: "Only brighter text, the others dimmer" },
      ] },
    { id: "title_align", group: "page", label: "Title", question: "Zones of the screen",
      options: [
        { value: "left", label: "Left" },
        { value: "center", label: "Centered" },
      ] },
    { id: "value", group: "page", label: "Value on status pages", question: "Pixel font and labels",
      hint: "Large: the placeholder font doubled, 7 px per character. Number large: the unit stays small",
      options: [
        { value: "normal", label: "Normal" },
        { value: "large", label: "Large" },
        { value: "number", label: "Number large", title: "The number doubled, the unit in the normal font, e.g. 24.6 large and °C small" },
      ] },
    { id: "icon", group: "page", label: "Icon on status pages", question: "Icon language",
      hint: "A box with the first letter holds the place until the icon editor (step 7)",
      options: [
        { value: "none", label: "None" },
        { value: "left", label: "Left of the value" },
      ] },
    { id: "countdown", group: "page", label: "Countdown", question: "Actions",
      hint: "Maintenance and a running action",
      options: [
        { value: "text", label: "m:ss" },
        { value: "bar", label: "Bar" },
        { value: "both", label: "Both" },
      ] },
    { id: "buttons", group: "page", label: "Buttons", question: "Zones of the screen",
      options: [
        { value: "left", label: "Left" },
        { value: "spread", label: "Spread" },
        { value: "center", label: "Centered" },
      ] },
    { id: "opens_sign", group: "page", label: "Entry that opens a row", question: "Mental model of the navigation",
      options: [
        { value: "arrow", label: "Menu ›", title: "A sign “›” after entries that open a row" },
        { value: "none", label: "Menu", title: "No sign" },
      ] },
    { id: "back_label", group: "page", label: "“Back”", question: "Mental model of the navigation",
      options: [
        { value: "back", label: "‹ Back" },
        { value: "target", label: "‹ Destination", title: "Shows where it goes, e.g. “‹ Menu”" },
      ] },
    { id: "entry_body", group: "page", label: "Second line of a menu entry", question: "Mental model of the navigation",
      hint: "e.g. “running 9:41” under “Fog”",
      options: [
        { value: "show", label: "Shown" },
        { value: "hide", label: "Hidden" },
      ] },

    { id: "pagination", group: "every", label: "Pagination", question: "Pagination",
      hint: "Starting value: appears when turning, 1.5 s, fades in 0.3 s",
      options: [
        { value: "turning", label: "While turning" },
        { value: "always", label: "Always" },
        { value: "off", label: "Off" },
      ] },
    { id: "maintenance", group: "every", label: "Maintenance everywhere", question: "Make maintenance visible everywhere",
      hint: "The status pixels must stay recognizable for a leak alarm during maintenance (E124)",
      options: [
        { value: "dot", label: "Dot" },
        { value: "blink", label: "Blinking", title: "Blinking dot, 1 s" },
        { value: "line", label: "Line", title: "Line along the top edge" },
        { value: "frame", label: "Frame", title: "Frame around the screen" },
      ] },
    { id: "status_px", group: "every", label: "Status pixels on every page", question: "Alarms on the device",
      hint: "Traffic light: green ok, yellow warning, red alarm (device_use)",
      options: [
        { value: "off", label: "Off", title: "Only in the dark idle state" },
        { value: "corner", label: "Corner", title: "One pixel at the bottom right" },
        { value: "edge", label: "Edge", title: "A short line on the right edge" },
      ] },
    { id: "status_bar", group: "every", label: "Status bar shows", question: "Zones of the screen",
      hint: "Only with a zone grid that has a bar",
      options: [
        { value: "temp", label: "Temperature" },
        { value: "where", label: "Where", title: "Row and position, e.g. “MENU 2/6”" },
        { value: "empty", label: "Empty" },
      ] },
  ];

  // Timeout of the display (E64, open_questions, “Display on and off”): a
  // number of seconds, not a switch, but a design value like the others.
  const TIMEOUT = { id: "timeout", label: "Timeout", question: "Display on and off", min: 3, max: 60, start: 15 };

  const byId = {};
  for (const s of SWITCHES) byId[s.id] = s;
  const values = {};
  for (const s of SWITCHES) values[s.id] = s.options[0].value;
  values.zones = ZONE_PRESETS[0].value;
  values.timeout = String(TIMEOUT.start);
  const listeners = [];

  // Decided: the user's own marks, one per switch, with the option that was
  // chosen when the mark was set. Only for the user (user, 13.11.2026): they
  // are kept with the saved choices, never in the address, and nothing is
  // written into decisions.md from them.
  const decided = {};

  function valid(id, v) {
    if (id === "zones") return parseZones(v) !== null;
    if (id === "timeout") { const n = Number(v); return Number.isInteger(n) && n >= TIMEOUT.min && n <= TIMEOUT.max; }
    return !!byId[id] && byId[id].options.some((o) => o.value === v);
  }

  // "6-8-9-1" -> { bar, top, bottom, pag }, null if it does not fit in 32 rows.
  function parseZones(v) {
    const n = String(v).split("-").map(Number);
    if (n.length !== 4 || n.some((x) => !Number.isInteger(x) || x < 0)) return null;
    const [bar, top, bottom, pag] = n;
    if (bar + top + bottom + pag > HMI.config.HEIGHT || pag > 2) return null;
    return { bar, top, bottom, pag };
  }

  function defaultOf(id) {
    if (id === "zones") return ZONE_PRESETS[0].value;
    if (id === "timeout") return String(TIMEOUT.start);
    return byId[id].options[0].value;
  }

  function emit(id, v) { for (const f of listeners) f(id, v); }

  function set(id, v, silent) {
    v = String(v);
    if (!valid(id, v) || values[id] === v) return;
    values[id] = v;
    if (HMI.urlState) HMI.urlState.set(id, v === defaultOf(id) ? null : v);
    if (!silent) emit(id, v);
  }

  // At the start: first the saved choices (store.js), then the address, which
  // wins, so that a link opens exactly its variants. The address then shows
  // every value that differs from the starting value.
  function restore(saved) {
    const fromStore = (saved && saved.variants) || {};
    for (const id of Object.keys(values)) if (id in fromStore && valid(id, String(fromStore[id]))) values[id] = String(fromStore[id]);
    for (const [id, v] of Object.entries((saved && saved.decided) || {})) if (id in values && valid(id, String(v))) decided[id] = String(v);
    if (!HMI.urlState) return;
    for (const id of Object.keys(values)) {
      const v = HMI.urlState.get(id);
      if (v !== null && valid(id, v)) values[id] = v;
      HMI.urlState.set(id, values[id] === defaultOf(id) ? null : values[id]); // an old or mistyped link: the value before counts
    }
  }
  // Kept for the tests and older callers: only the address.
  function fromUrl() { restore(null); }

  function reset() {
    for (const id of Object.keys(values)) set(id, defaultOf(id));
  }

  // Marks a switch as decided with its current option, or removes the mark.
  function decide(id, on) {
    if (!(id in values)) return;
    if (on) decided[id] = values[id]; else delete decided[id];
    emit("decided", id);
  }
  // Sets every decided switch to the option it was decided with.
  function applyDecided() {
    for (const [id, v] of Object.entries(decided)) set(id, v);
  }

  return {
    SWITCHES, ZONE_PRESETS, TIMEOUT, values, parseZones, set, fromUrl, restore, reset, defaultOf,
    get: (id) => values[id],
    onChange: (f) => listeners.push(f),
    // A copy of all values, for drawing (drawView) and for tests.
    snapshot: () => Object.assign({}, values),
    decide, applyDecided,
    decidedValue: (id) => (id in decided ? decided[id] : null),
    decidedCount: () => Object.keys(decided).length,
    total: () => Object.keys(values).length,
    decidedSnapshot: () => Object.assign({}, decided),
  };
})();
