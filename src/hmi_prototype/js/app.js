// Ties everything together: the tabs, the frame loop at the chosen frame rate,
// the settings in the right column, the status line under the matrix, and the
// real size with calibration.
//
// Layout of the tool (README, “Layout of the tool”):
//   tabs      Click-through, Overview map, Type & icons, Sound, Test image. The tab
//             is in the URL
//   left      what the device does by itself, from the scene of the tab
//   middle    the matrix with the status line, or the overview map
//   right     the design options: variants, zones, blocks, timeout, saved
//   Emulator  a panel under the button in the top bar: matrix, hardware
//             limits, input. How the browser shows the panel, not the design
//   playback  under the matrix: slow motion, pause and single frames, to
//             judge a transition frame by frame (clock.js)
//
// Every choice is remembered (store.js) and restored at the start.
"use strict";

(function () {
  const c = HMI.config;
  const u = HMI.ui;
  const $ = (id) => document.getElementById(id);

  const store = HMI.store;
  HMI.variants.restore(store.all()); // before the first frame: saved choices, a link wins
  HMI.fontLoader.restore(); // the fonts loaded in the type tester, before the scenes
  HMI.icons.restore();      // the icons drawn in this browser, else the set of the repo
  HMI.sounds.restore();     // the sounds changed in this browser, else the sets of the repo
  const matrix = new HMI.Matrix($("matrix"));
  const input = new HMI.Input($("matrix"));

  // ---- scenes: each keeps its own state and its own left column ------------
  const scenes = {};
  const lefts = {};
  for (const key of Object.keys(HMI.scenes)) {
    scenes[key] = new HMI.scenes[key]();
    const col = u.el("div", "left-scene");
    col.hidden = true;
    if (scenes[key].mountLeft) scenes[key].mountLeft(col);
    $("left").appendChild(col);
    lefts[key] = col;
  }
  // The sheet of the type tester under the matrix.
  if (scenes.type && scenes.type.mountMain) scenes.type.mountMain($("type-view"));
  // The sound editor in place of the matrix.
  if (scenes.sound && scenes.sound.mountMain) scenes.sound.mountMain($("sound-view"));

  // Section “Variants” in the right column: the structure, link and reset,
  // then the zones and the building blocks (step 4).
  const variants = u.section("variants", "Variants", true);
  $("right").insertBefore(variants.el, $("right").firstChild);
  if (scenes.prototype && scenes.prototype.mountVariants) scenes.prototype.mountVariants(variants.body);
  HMI.variantPanel.linkTools(variants.body);
  const blocksHost = $("variants-host");

  // Zone grid over the matrix, switched in the section “Zones”.
  const overlay = new HMI.ZoneOverlay($("bezel"), $("matrix"));
  overlay.visible = HMI.urlState.get("grid") === "1";
  HMI.variantPanel.mount(blocksHost, {
    overlayOn: overlay.visible,
    onOverlay: (on) => { overlay.visible = on; HMI.urlState.set("grid", on ? "1" : null); },
  });
  HMI.variantPanel.mountTiming($("timing-host"));
  HMI.variantPanel.mountMotion($("motion-host"));
  HMI.variantPanel.mountSaved($("config-host"));

  // ---- tabs -------------------------------------------------------------------
  // Which scene a tab shows on the matrix. The map tab keeps the prototype
  // running, so that the keys still operate it and the map shows the focus.
  const TABS = { prototype: "prototype", map: "prototype", type: "type", sound: "sound", test: "test" };
  let tab = null;
  let scene = null;

  function showTab(name) {
    if (!TABS[name]) name = "prototype";
    tab = name;
    scene = scenes[TABS[name]];
    for (const b of document.querySelectorAll(".tabs [role=tab]")) {
      b.setAttribute("aria-selected", String(b.dataset.tab === name));
    }
    $("workspace").dataset.tab = name;
    $("stage").hidden = name === "map" || name === "sound";
    $("map-view").hidden = name !== "map";
    $("type-view").hidden = name !== "type";
    $("sound-view").hidden = name !== "sound";
    if (name === "sound") scenes.sound.refresh();
    $("left").hidden = name === "map";
    for (const k of Object.keys(lefts)) lefts[k].hidden = k !== TABS[name] || name === "map";
    HMI.urlState.set("tab", name === "prototype" ? null : name);
    store.save({ tab: name });
    fitRight(); // the tabs differ in what stands next to the design options
    if (name === "map" && map) map.onShow();
  }
  // Kept for the overview map and the console: a scene key opens its tab.
  function showScene(key) { showTab(key === "test" || key === "type" || key === "sound" ? key : "prototype"); }

  for (const b of document.querySelectorAll(".tabs [role=tab]")) {
    b.addEventListener("click", () => { b.blur(); showTab(b.dataset.tab); });
  }

  // ---- settings ---------------------------------------------------------------
  // Settings of the emulator, as they were left (store.js).
  const em = Object.assign({ look: matrix.look, zoom: 10, realSize: false, diff: 5, room: 10, fps: c.FPS, depth: c.COLOR_DEPTH_BITS, oe: c.OE_CLOCKS, adapted: false, wheel: input.wheelMode, sound: true, vol: 30 },
    store.get("emulator") || {});
  const keepEm = (part) => store.save({ emulator: part });
  matrix.look = em.look;
  input.wheelMode = em.wheel;
  $("diff").value = em.diff; $("room").value = em.room; $("zoom").value = em.zoom;
  // The keys "bits" and "bright" of earlier versions (1-8 bits, brightness in
  // percent) are no longer read: they described another model of the panel.
  if (!HMI.panelLight.DEPTHS.includes(+em.depth)) em.depth = c.COLOR_DEPTH_BITS;
  em.oe = Math.max(1, Math.min(HMI.panelLight.MAX_OE_CLOCKS, Math.round(+em.oe) || c.OE_CLOCKS));
  $("oe").value = em.oe;

  const state = {
    fps: +em.fps,
    zoom: +em.zoom,     // CSS pixels per LED when not in real size
    realSize: !!em.realSize,
    pxPerMm: 96 / 25.4, // CSS pixels per millimeter, corrected by the calibration
    detents: 0,
    presses: 0,
  };

  // The calibration survives a reload if the browser allows storage.
  function load() {
    try {
      const s = JSON.parse(localStorage.getItem("hmi_prototype") || "{}");
      if (s.pxPerMm) state.pxPerMm = s.pxPerMm;
    } catch (e) { /* storage not available: defaults stay */ }
  }
  function save() {
    try { localStorage.setItem("hmi_prototype", JSON.stringify({ pxPerMm: state.pxPerMm })); } catch (e) { /* ignore */ }
  }

  function summaries() {
    const look = { led: "LED", flat: "flat", diffused: "diffused" }[matrix.look];
    $("sum-matrix").textContent = look + " · " + (state.realSize ? "real size" : state.zoom + " px");
    $("sum-limits").textContent = state.fps + " fps · " + matrix.depthBits + " bit · " + matrix.oeClocks + " OE" + (matrix.adapted ? " · adapted" : "");
    $("sum-input").textContent = "wheel: " + input.wheelMode;
    $("sum-sound").textContent = em.sound ? Math.round(HMI.soundPlayer.volume * 100) + " %" : "off";
    $("sum-emulator").textContent = look + " · " + (state.realSize ? "real size" : state.zoom + " px");
    const V = HMI.variants;
    if (scenes.prototype && scenes.prototype.variantSummary) variants.setSummary(scenes.prototype.variantSummary() + " · " + V.decidedCount() + " of " + V.total() + " ✓");
  }

  function applySize() {
    const cell = state.realSize ? c.PITCH_MM * state.pxPerMm : state.zoom;
    matrix.setCellSize(cell);
    $("size-out").textContent = state.realSize
      ? "real " + Math.round(c.WIDTH * c.PITCH_MM) + " × " + Math.round(c.HEIGHT * c.PITCH_MM) + " mm"
      : state.zoom + " px per LED";
    $("zoom").disabled = state.realSize;
    summaries();
  }

  // Calibration: a card of 85.6 mm (bank card, ISO/IEC 7810 ID-1) shown on screen.
  function applyCalibration() {
    $("card").style.width = (85.6 * state.pxPerMm) + "px";
    $("card").style.height = (53.98 * state.pxPerMm) + "px";
    $("calib").value = Math.round(state.pxPerMm * 100);
  }

  $("look").appendChild(u.segmented([
    { value: "led", label: "LED", title: "Round dots with gaps, an LED that is off stays a dark dot" },
    { value: "flat", label: "Flat", title: "Squares, for drawing" },
    { value: "diffused", label: "Diffused", title: "Behind a translucent white plastic" },
  ], matrix.look, (v) => {
    matrix.look = v;
    $("diffusion").hidden = v !== "diffused";
    keepEm({ look: v });
    summaries();
  }));
  $("diffusion").hidden = matrix.look !== "diffused";
  function applyDiffusion() {
    matrix.diffusionMm = +$("diff").value / 10;
    matrix.roomLight = +$("room").value / 100;
    $("diff-out").textContent = matrix.diffusionMm.toFixed(1) + " mm";
    $("room-out").textContent = $("room").value + " %";
  }
  $("diff").addEventListener("input", () => { applyDiffusion(); keepEm({ diff: +$("diff").value }); });
  $("room").addEventListener("input", () => { applyDiffusion(); keepEm({ room: +$("room").value }); });
  applyDiffusion();

  $("real-host").appendChild(u.toggle("Real size (80 × 40 mm)", state.realSize, (v) => { state.realSize = v; keepEm({ realSize: v }); applySize(); }));
  $("zoom").addEventListener("input", (e) => { state.zoom = +e.target.value; keepEm({ zoom: state.zoom }); applySize(); });
  $("calib").addEventListener("input", (e) => {
    state.pxPerMm = +e.target.value / 100;
    applyCalibration(); applySize(); save();
  });

  $("fps").appendChild(u.segmented([60, 30, 24, 15, 10].map((f) => ({ value: String(f), label: String(f) })),
    String(state.fps), (v) => { state.fps = +v; HMI.clock.setFps(state.fps); keepEm({ fps: state.fps }); summaries(); }));
  HMI.clock.setFps(state.fps);
  // Color depth and brightness as in the firmware (issue #267, panel_light.js).
  matrix.depthBits = +em.depth;
  matrix.adapted = !!em.adapted;
  const depthSwitch = u.segmented(HMI.panelLight.DEPTHS.map((d) => ({
    value: String(d), label: d + " bit",
    title: (1 << d) + " values per color" + (d === c.COLOR_DEPTH_BITS ? ", as in the firmware (E235)" : ", to compare") + (HMI.panelLight.transitionBit(d) > 0 ? ": the library shortens the lowest bit planes (transition bit " + HMI.panelLight.transitionBit(d) + ")" : ""),
  })), String(matrix.depthBits), (v) => { matrix.depthBits = +v; keepEm({ depth: +v }); summaries(); });
  $("depth").appendChild(depthSwitch);
  $("depth").appendChild(depthSwitch.desc);
  const presets = u.segmented([
    { value: "1", label: "Night", title: "1 OE clock, the lowest brightness (good in the dark bedroom)" },
    { value: "30", label: "Day", title: "30 OE clocks, the highest at 1 clock of latch blanking (E232)" },
  ], String(em.oe), (v) => { $("oe").value = v; applyOe(); });
  $("oe-preset").appendChild(presets);
  $("oe-preset").appendChild(presets.desc);
  function applyOe() {
    matrix.oeClocks = +$("oe").value;
    $("oe-out").textContent = matrix.oeClocks + " of " + HMI.panelLight.MAX_OE_CLOCKS + " OE clocks";
    presets.set(String(matrix.oeClocks));
    keepEm({ oe: matrix.oeClocks });
    summaries();
  }
  $("oe").addEventListener("input", applyOe);
  matrix.oeClocks = +$("oe").value;
  $("oe-out").textContent = matrix.oeClocks + " of " + HMI.panelLight.MAX_OE_CLOCKS + " OE clocks";
  $("adapted-host").appendChild(u.toggle("Eye adapted to the brightness", matrix.adapted, (v) => { matrix.adapted = v; keepEm({ adapted: v }); summaries(); }));

  // Sound (step 7c): the sounds of the click-through on or off, and the
  // volume of the speakers. Not a design option: like the look of the panel.
  $("sound-on").appendChild(u.toggle("Sounds in the click-through", !!em.sound, (v) => { em.sound = v; keepEm({ sound: v }); summaries(); }));
  function applyVol() {
    HMI.soundPlayer.setVolume(+$("vol").value / 100);
    $("vol-out").textContent = $("vol").value + " %";
  }
  $("vol").value = em.vol;
  $("vol").addEventListener("input", () => { applyVol(); keepEm({ vol: +$("vol").value }); summaries(); });
  applyVol();

  $("wheel").appendChild(u.segmented([
    { value: "mouse", label: "Mouse" },
    { value: "trackpad", label: "Trackpad" },
  ], input.wheelMode, (v) => { input.wheelMode = v; keepEm({ wheel: v }); summaries(); }));

  // The panel “Emulator” under its button in the top bar. It closes with
  // Escape, the button, or a click outside. The arrow keys keep turning the
  // encoder while it is open.
  const pop = $("emulator"), popBtn = $("toggle-emulator");
  function showEmulator(open) {
    pop.hidden = !open;
    popBtn.setAttribute("aria-expanded", String(open));
  }
  popBtn.addEventListener("click", (e) => { e.currentTarget.blur(); showEmulator(pop.hidden); });
  document.addEventListener("mousedown", (e) => {
    if (!pop.hidden && !pop.contains(e.target) && !popBtn.contains(e.target)) showEmulator(false);
  });
  window.addEventListener("keydown", (e) => { if (e.key === "Escape" && !pop.hidden) showEmulator(false); });

  // The settings column can be hidden, e.g. for a wide overview map.
  let showRight = true;
  try { showRight = localStorage.getItem("hmi_prototype_right") !== "0"; } catch (e) { /* default */ }
  function applyRight() {
    $("workspace").classList.toggle("no-right", !showRight);
    $("toggle-right").setAttribute("aria-pressed", String(showRight));
    if (map && tab === "map") requestAnimationFrame(() => map.drawArrows());
  }
  $("toggle-right").addEventListener("click", (e) => {
    e.currentTarget.blur();
    showRight = !showRight;
    try { localStorage.setItem("hmi_prototype_right", showRight ? "1" : "0"); } catch (err) { /* ignore */ }
    applyRight();
  });

  // Sections in the page remember whether they are open.
  u.persistSections(document);
  // A slider gives the focus back when the mouse lets go, so that the arrow
  // keys turn the encoder again. While it is dragged it keeps them.
  document.addEventListener("change", (e) => {
    if (e.target.type === "range" && e.target.blur) e.target.blur();
  });

  // ---- overview map (step 3), a tab of its own --------------------------------
  const map = HMI.OverviewMap ? new HMI.OverviewMap($("map"), { matrix, scenes, showScene, showTab }) : null;
  if (map) {
    // Which structure the map shows: the one of the prototype (a click here
    // switches the prototype too), or all of them side by side.
    const keys = Object.keys(HMI.structures);
    const mapSel = u.segmented(
      keys.map((k) => ({ value: k, label: k.toUpperCase(), title: HMI.structures[k].label + " · also switches the prototype, which ends a running task" }))
        .concat([{ value: "all", label: "All", title: "Every structure side by side, the view scrolls sideways" }]),
      store.get("mapShow") === "all" ? "all" : map.current(),
      (v) => {
        store.save({ mapShow: v === "all" ? "all" : "one" });
        if (v !== "all" && scenes.prototype.variant !== v) scenes.prototype.setVariant(v);
        map.setShow(v === "all" ? "all" : "one");
      });
    map.onFollow = (k) => mapSel.set(k);
    if (store.get("mapShow") === "all") map.setShow("all");
    if (keys.length > 1) { $("map-structure").appendChild(u.field("Structure", mapSel)); }
    $("map-size").appendChild(u.field("Pictures", u.segmented([
      { value: "2", label: "2 px" }, { value: "3", label: "3 px" }, { value: "4", label: "4 px" },
    ], String(map.cell), (v) => map.setCell(+v))));
  }

  // The design options are as wide as one drags them at their left edge.
  // wanted is the width dragged and remembered, shown what the window allows:
  // the middle keeps MIDDLE px, room for the matrix at 10 px per LED with its
  // frame, next to the left column where the tab has one. A window made
  // smaller and larger again gives the wanted width back.
  const RIGHT = { min: 290, max: 760, start: 360, MIDDLE: 700, LEFT: 270 };
  let rightWanted = RIGHT.start, rightShown = RIGHT.start;
  // The page without a classic scrollbar: the handle is measured the same way.
  const pageW = () => document.documentElement.clientWidth;
  function fitRight() {
    const left = tab === "map" ? 0 : RIGHT.LEFT;
    const most = Math.max(RIGHT.min, Math.min(RIGHT.max, pageW() - left - RIGHT.MIDDLE));
    rightShown = Math.round(Math.max(RIGHT.min, Math.min(most, rightWanted)));
    document.documentElement.style.setProperty("--right-w", rightShown + "px");
    if (map && tab === "map") requestAnimationFrame(() => map.drawArrows());
  }
  function keepRight() {
    try { localStorage.setItem("hmi_prototype_right_w", String(rightWanted)); } catch (err) { /* ignore */ }
  }
  {
    try { rightWanted = +localStorage.getItem("hmi_prototype_right_w") || RIGHT.start; } catch (e) { /* default */ }
    fitRight();
    window.addEventListener("resize", fitRight);
    const h = $("right-resizer");
    h.addEventListener("pointerdown", (e) => {
      e.preventDefault();
      h.setPointerCapture(e.pointerId);
      h.classList.add("drag"); document.body.classList.add("resizing");
      let moved = false;
      const move = (ev) => { moved = true; rightWanted = pageW() - ev.clientX; fitRight(); };
      // The end keeps the width shown last: a canceled drag has no position,
      // and a click without a move changes nothing.
      const up = () => {
        if (moved) { rightWanted = rightShown; keepRight(); }
        h.classList.remove("drag"); document.body.classList.remove("resizing");
        h.removeEventListener("pointermove", move); h.removeEventListener("pointerup", up); h.removeEventListener("pointercancel", up);
      };
      h.addEventListener("pointermove", move); h.addEventListener("pointerup", up); h.addEventListener("pointercancel", up);
    });
    h.addEventListener("dblclick", () => { rightWanted = RIGHT.start; keepRight(); fitRight(); });
  }

  // A switched variant shows at once, on the matrix and on the map.
  HMI.variants.onChange(() => {
    store.saveDesign();
    summaries();
    if (map && tab === "map") map.draw(HMI.clock.now());
  });

  // ---- playback under the matrix: slow motion, pause, single frames ------------
  // Not saved: the tool always opens at normal speed.
  const clock = HMI.clock;
  const speedLabel = (s) => (s === 1 ? "1×" : s === 0.5 ? "½×" : s === 0.25 ? "¼×" : "⅒×");
  const speedSeg = u.segmented(clock.SPEEDS.map((s) => ({ value: String(s), label: speedLabel(s), title: s === 1 ? "Normal speed" : "Slow motion: every frame of the panel is held " + Math.round(1 / s) + " times as long" })),
    String(clock.speed), (v) => clock.setSpeed(+v));
  $("speed").appendChild(speedSeg);
  $("pause").addEventListener("click", (e) => { e.currentTarget.blur(); clock.setPaused(!clock.paused); });
  $("step").addEventListener("click", (e) => { e.currentTarget.blur(); clock.step(); });
  function syncPlayback() {
    speedSeg.set(String(clock.speed));
    $("pause").textContent = clock.paused ? "▶ Play" : "❚❚ Pause";
    $("pause").setAttribute("aria-pressed", String(clock.paused));
    $("step").disabled = !clock.paused;
    $("playback").dataset.slow = String(clock.paused || clock.speed !== 1);
  }
  clock.onChange(syncPlayback);
  syncPlayback();
  // P pauses, the period key moves on by one frame, S slows down step by step.
  window.addEventListener("keydown", (e) => {
    const t = e.target;
    if (e.ctrlKey || e.metaKey || e.altKey || (t && (t.tagName === "INPUT" || t.tagName === "SELECT" || t.tagName === "TEXTAREA"))) return;
    if (e.key === "p" || e.key === "P") { e.preventDefault(); clock.setPaused(!clock.paused); }
    else if (e.key === ".") { e.preventDefault(); if (!clock.paused) clock.setPaused(true); else clock.step(); }
    else if (e.key === "s" || e.key === "S") {
      e.preventDefault();
      const i = clock.SPEEDS.indexOf(clock.speed);
      clock.setSpeed(clock.SPEEDS[(i + 1) % clock.SPEEDS.length]);
    }
  });

  input.onTurn = (dir) => { state.detents += dir; scene.turn(dir); };
  input.onPress = () => { state.presses++; scene.press(); };

  // ---- status line ------------------------------------------------------------
  // The focus chain of the current row, the focused station marked, and what
  // the timeout does next (README, “Layout of the tool”).
  let chainKey = "";
  function statusLine(now) {
    const sv = scene.statusView ? scene.statusView(now) : null;
    const chainEl = $("chain");
    if (!sv) {
      if (chainKey !== "-") { chainEl.textContent = ""; chainKey = "-"; }
      $("timer").textContent = "";
      return;
    }
    const key = sv.row + "|" + sv.chain.map((s) => s.id + (s.focus ? "*" : "") + s.label).join("|");
    if (key !== chainKey) {
      chainKey = key;
      chainEl.innerHTML = "";
      chainEl.appendChild(u.el("span", "chain-row", sv.row + " · level " + sv.level));
      sv.chain.forEach((s, i) => {
        if (i > 0) chainEl.appendChild(u.el("span", "chain-sep", "→"));
        chainEl.appendChild(u.el("span", "chain-st" + (s.button ? " button" : "") + (s.focus ? " focus" : ""), s.label));
      });
    }
    const t = sv.timeout;
    const sec = (ms) => Math.ceil(ms / 1000) + " s";
    $("timer").textContent = {
      dark: "dark · the next input only wakes",
      fading: "fading out",
      held: "stays on: " + t.why,
      home: "home in " + sec(t.ms || 0),
      on: "dark in " + sec(t.ms || 0),
    }[t.state];
    $("timer").dataset.state = t.state;
  }

  // What does not fit is named under the matrix even without the zone grid,
  // so that a clipped block is never taken for the design.
  function overflowNote(frame) {
    const names = { bar: "status bar", top: "top", middle: "middle", bottom: "bottom", pag: "pagination" };
    const over = frame ? Object.keys(frame.overflow) : [];
    const why = (z) => (typeof frame.overflow[z] === "string" ? ", " + frame.overflow[z] : "");
    const t = over.length ? "overflows: " + over.map((z) => names[z] + (frame.blocks && frame.blocks[z] ? " (" + frame.blocks[z] + why(z) + ")" : "")).join(", ") : "";
    if ($("over").textContent !== t) $("over").textContent = t;
  }

  // What moves right now, under the matrix: e.g. “page change · frame 4 of 12”.
  const EL_NAMES = {};
  for (const e of HMI.variants.MOTION_ELEMENTS) EL_NAMES[e.id] = e.label.toLowerCase();
  function motionLine(list) {
    const parts = list.map((a) => a.out ? "fade out " + Math.round(a.p * 100) + " %"
      : EL_NAMES[a.el] + " · frame " + Math.min(a.frame, a.frames) + " of " + a.frames);
    if (clock.paused) parts.unshift("paused");
    else if (clock.speed !== 1) parts.unshift(speedLabel(clock.speed));
    const t = parts.join(" · ");
    if ($("motion-now").textContent !== t) $("motion-now").textContent = t;
  }

  // ---- sounds of the click-through (step 7c) -----------------------------------
  // The navigator and the simulated device note every sound they make (E66,
  // escalation, advance warning). New ones are played in the chosen set,
  // those older than half a second not (a jump in time, a reload), and of
  // one event only the newest (HMI.sounds.due).
  const heard = new WeakSet();
  function playSounds() {
    const sc = scenes.prototype;
    if (!sc || !sc.nav) return;
    const on = !!em.sound && TABS[tab] === "prototype";
    for (const p of HMI.sounds.due(HMI.variants.get("sound_set"), [sc.nav.sounds, sc.sim.sounds], heard, HMI.clock.now(), on)) {
      HMI.soundPlayer.play(p.tones, p.volume);
    }
  }

  // ---- frame loop -------------------------------------------------------------
  // requestAnimationFrame runs at the rate of the screen. A new frame is drawn
  // only when the clock (clock.js) has moved on by 1/fps, so a low frame rate
  // looks as it would on the panel, and in slow motion every frame of the
  // panel is held longer instead of new frames being made up in between.
  // While paused the same moment is drawn again now and then, so that a
  // switched variant still shows.
  let lastV = -Infinity, lastReal = 0, frames = 0, fpsTime = 0, measured = 0;
  function loop(real) {
    requestAnimationFrame(loop);
    const interval = 1000 / state.fps;
    const now = clock.now();
    const due = now - lastV >= interval - 0.5;
    if (!due && !(clock.paused && real - lastReal >= 100)) return;
    if (due) { lastV = now; frames++; }
    lastReal = real;
    scene.draw(matrix, now);
    playSounds();
    if (tab !== "map") matrix.render();
    overlay.update(tab === "prototype" ? scene.lastFrame : null);
    overflowNote(tab === "prototype" ? scene.lastFrame : null);
    if (map && tab === "map") map.tick(now);
    const moving = scene.motionView ? scene.motionView(now) : [];
    motionLine(moving);
    HMI.variantPanel.motionTick(moving);
    if (real - fpsTime >= 1000) { measured = frames; frames = 0; fpsTime = real; }
    statusLine(now);
    const extra = scene.status ? " · " + scene.status() : "";
    const w = input.lastWheel;
    const wheel = w.deltaY ? " · wheel " + (+w.deltaY.toFixed(1)) + (w.deltaMode ? " lines" : " px") : "";
    $("stats").textContent = "detents " + state.detents + " · presses " + state.presses + extra + wheel + " · " + measured + " frames/s";
  }

  load();
  applyCalibration();
  applySize();
  showTab(HMI.urlState.get("tab") || store.get("tab") || "prototype");
  applyRight();
  requestAnimationFrame(loop);

  // For tests in the browser console and in headless Chrome.
  HMI.app = { matrix, scenes, input, state, map, clock, showTab, showEmulator, get tab() { return tab; }, get scene() { return scene; } };
})();
