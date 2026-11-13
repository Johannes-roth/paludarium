// The switches for comparing variants (step 4): one switch per open question
// of open_questions, “Operation on the device”, with the variants named there.
// Every switch is “block X: variant A or B” (README, “Building blocks, page
// templates and zones”), so that a decision on one block applies on every page.
//
// The values are starting points of the tool, not decisions: the first option
// of each switch is what the prototype showed before step 4. The switches of
// the motion (step 5) name their own start, the preset “Snappy”.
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

  // ---- motion (step 5) -------------------------------------------------------
  // One card per element that moves (motion.js), each with its style, its
  // duration and its easing curve. Unlike the switches above, the starting
  // values are not what the prototype showed before, but the preset
  // “Snappy”: the user wants the motion to feel snappy and modern (user,
  // 13.11.2026). The preset “Cut” is what the prototype showed before step 5.
  const EASE = [
    { value: "linear", label: "Linear" },
    { value: "out", label: "Out", title: "Ease out: fast start, soft stop (cubic)" },
    { value: "inout", label: "In-out", title: "Ease in-out: soft start and stop (cubic)" },
    { value: "expo", label: "Expo", title: "Expo out: most of the way in the first frames, then a long soft stop" },
    { value: "spring", label: "Spring", title: "Overshoots by about 4 % and settles" },
  ];
  // element: the card in the section “Motion”, question: the item of
  // open_questions it serves. Numbers have min, max, step, start and unit.
  const MOTION_ELEMENTS = [
    { id: "page", label: "Page change", question: "Transitions", hint: "Turning to the next page of a row" },
    { id: "level", label: "Change of level", question: "Mental model of the navigation", hint: "Opening a row (Menu, Info, Test) and “Back”: vertical, so that it looks different from a turn" },
    { id: "focus", label: "Focus on a page", question: "Transitions", hint: "From the page to a button and from button to button. With the focus “Bright” there is nothing to glide" },
    { id: "bounce", label: "End stop", question: "Transitions", hint: "The page moves the way a turn would move it and comes back (E60)" },
    { id: "wake", label: "Display on and off", question: "Display on and off", hint: "Fading in on waking, fading out before dark (E64)" },
    { id: "pag", label: "Pagination", question: "Pagination", hint: "Starting values: at once, 1.5 s, fades out in 0.3 s" },
    { id: "breath", label: "Breathing", question: "Transitions", hint: "The status pixels in the traffic-light color (device_use)" },
  ];
  const MOTION = [
    { id: "motion_px", group: "motion", element: null, label: "Movement", question: "Transitions",
      hint: "Sub-pixel: between two positions an LED shares its light with the next one, softer but blurrier while moving",
      options: [
        { value: "whole", label: "Whole LEDs" },
        { value: "sub", label: "Sub-pixel" },
      ] },
    { id: "page_style", element: "page", label: "Style", start: "slide",
      options: [
        { value: "slide", label: "Slide", title: "Both pages move by the whole width" },
        { value: "axis", label: "Shared axis", title: "A short way of 10 LEDs, the old page fades out, the new one in" },
        { value: "fade", label: "Fade" },
        { value: "cut", label: "Cut", title: "Hard cut" },
      ] },
    { id: "page_ms", element: "page", kind: "number", label: "Duration", min: 40, max: 800, step: 10, start: 200, unit: "ms" },
    { id: "page_ease", element: "page", label: "Easing", start: "expo", options: EASE },
    { id: "level_style", element: "level", label: "Style", start: "axis",
      options: [
        { value: "axis", label: "Shared axis", title: "A short way of 6 LEDs up or down, with a fade" },
        { value: "slide", label: "Slide", title: "Both pages move by the whole height" },
        { value: "fade", label: "Fade" },
        { value: "cut", label: "Cut" },
      ] },
    { id: "level_ms", element: "level", kind: "number", label: "Duration", min: 40, max: 800, step: 10, start: 220, unit: "ms" },
    { id: "level_ease", element: "level", label: "Easing", start: "expo", options: EASE },
    { id: "focus_style", element: "focus", label: "Style", start: "glide",
      options: [
        { value: "glide", label: "Glide", title: "The frame or the line moves and changes its width" },
        { value: "cut", label: "Cut" },
      ] },
    { id: "focus_ms", element: "focus", kind: "number", label: "Duration", min: 20, max: 500, step: 10, start: 120, unit: "ms" },
    { id: "focus_ease", element: "focus", label: "Easing", start: "out", options: EASE },
    { id: "bounce_style", element: "bounce", label: "Style", start: "spring",
      options: [
        { value: "spring", label: "Spring", title: "Out, back with an overshoot, settles" },
        { value: "nudge", label: "Nudge", title: "Out and back once" },
        { value: "off", label: "Off", title: "Only the sound of the end stop" },
      ] },
    { id: "bounce_px", element: "bounce", kind: "number", label: "Way", min: 1, max: 6, step: 1, start: 2, unit: "px" },
    { id: "bounce_ms", element: "bounce", kind: "number", label: "Duration", min: 60, max: 600, step: 10, start: 240, unit: "ms" },
    { id: "wake_in_ms", element: "wake", kind: "number", label: "Fade in", min: 0, max: 800, step: 10, start: 120, unit: "ms" },
    { id: "wake_out_ms", element: "wake", kind: "number", label: "Fade out", min: 0, max: 2000, step: 50, start: 600, unit: "ms" },
    { id: "wake_ease", element: "wake", label: "Easing", start: "out", options: EASE },
    { id: "pag_in_ms", element: "pag", kind: "number", label: "Fade in", min: 0, max: 400, step: 10, start: 0, unit: "ms" },
    { id: "pag_hold_ms", element: "pag", kind: "number", label: "Stays", min: 300, max: 4000, step: 100, start: 1500, unit: "ms" },
    { id: "pag_out_ms", element: "pag", kind: "number", label: "Fade out", min: 0, max: 1500, step: 50, start: 300, unit: "ms" },
    { id: "breath_style", element: "breath", label: "Curve",
      options: [
        { value: "sine", label: "Sine", title: "In and out alike" },
        { value: "breath", label: "Breath", title: "In 40 %, out 45 %, a rest at the bottom" },
      ] },
    { id: "breath_ms", element: "breath", kind: "number", label: "Period", min: 1000, max: 10000, step: 250, start: 4000, unit: "ms" },
    { id: "breath_where", element: "breath", label: "Breathes",
      options: [
        { value: "idle", label: "Only in the dark", title: "On the pages the status pixels stay still" },
        { value: "every", label: "On every page too", title: "Only with the status pixels on every page" },
      ] },
  ];
  for (const m of MOTION) {
    m.group = "motion";
    const el = MOTION_ELEMENTS.find((e) => e.id === m.element);
    if (el) m.question = el.question;
  }
  SWITCHES.push(...MOTION);

  // Presets of the section “Motion”: they set the feel, not the design
  // options “Movement” and “Breathes”.
  const MOTION_PRESETS = [
    { value: "snappy", label: "Snappy", title: "Short and fast at the start: the starting values",
      set: { page_style: "slide", page_ms: 200, page_ease: "expo", level_style: "axis", level_ms: 220, level_ease: "expo",
        focus_style: "glide", focus_ms: 120, focus_ease: "out", bounce_style: "spring", bounce_px: 2, bounce_ms: 240,
        wake_in_ms: 120, wake_out_ms: 600, wake_ease: "out", pag_in_ms: 0, pag_hold_ms: 1500, pag_out_ms: 300,
        breath_style: "sine", breath_ms: 4000 } },
    { value: "calm", label: "Calm", title: "Slower and softer, for the bedroom at night",
      set: { page_style: "axis", page_ms: 320, page_ease: "inout", level_style: "fade", level_ms: 320, level_ease: "inout",
        focus_style: "glide", focus_ms: 200, focus_ease: "inout", bounce_style: "nudge", bounce_px: 1, bounce_ms: 220,
        wake_in_ms: 300, wake_out_ms: 1000, wake_ease: "inout", pag_in_ms: 120, pag_hold_ms: 2000, pag_out_ms: 500,
        breath_style: "breath", breath_ms: 6000 } },
    { value: "cut", label: "Cut", title: "What the prototype showed before step 5: hard cuts, the end stop moves 1 px",
      set: { page_style: "cut", level_style: "cut", focus_style: "cut", bounce_style: "nudge", bounce_px: 1, bounce_ms: 150,
        wake_in_ms: 0, wake_out_ms: 600, wake_ease: "linear", pag_in_ms: 0, pag_hold_ms: 1500, pag_out_ms: 300,
        breath_style: "sine", breath_ms: 4000 } },
  ];

  // Timeout of the display (E64, open_questions, “Display on and off”): a
  // number of seconds, not a switch, but a design value like the others.
  const TIMEOUT = { id: "timeout", label: "Timeout", question: "Display on and off", min: 3, max: 60, start: 15 };

  const byId = {};
  for (const s of SWITCHES) byId[s.id] = s;
  // A switch starts with its field “start”, a number always, a row of
  // options with its first option unless it names another one.
  const startOf = (s) => String(s.kind === "number" ? s.start : s.start !== undefined ? s.start : s.options[0].value);
  const values = {};
  for (const s of SWITCHES) values[s.id] = startOf(s);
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
    const s = byId[id];
    if (s && s.kind === "number") {
      const n = Number(v);
      return v !== "" && Number.isInteger(n) && n >= s.min && n <= s.max && (n - s.min) % s.step === 0;
    }
    return !!s && s.options.some((o) => o.value === v);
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
    return startOf(byId[id]);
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

  // The preset whose values are all set right now, or null.
  function motionPreset() {
    const p = MOTION_PRESETS.find((q) => Object.entries(q.set).every(([id, v]) => values[id] === String(v)));
    return p ? p.value : null;
  }
  function applyMotionPreset(name) {
    const p = MOTION_PRESETS.find((q) => q.value === name);
    if (p) for (const [id, v] of Object.entries(p.set)) set(id, v);
  }

  return {
    SWITCHES, ZONE_PRESETS, TIMEOUT, MOTION_ELEMENTS, MOTION_PRESETS, values, motionPreset, applyMotionPreset, parseZones, set, fromUrl, restore, reset, defaultOf,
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
