// Ties everything together: the tabs, the frame loop at the chosen frame rate,
// the settings in the right column, the status line under the matrix, and the
// real size with calibration.
//
// Layout of the tool (README, “Layout of the tool”):
//   tabs      Click-through, Overview map, Test image. The tab is in the URL
//   left      what the device does by itself, from the scene of the tab
//   middle    the matrix with the status line, or the overview map
//   right     the design options: variants, zones, blocks, timeout, saved
//   Emulator  a panel under the button in the top bar: matrix, hardware
//             limits, input. How the browser shows the panel, not the design
//
// Every choice is remembered (store.js) and restored at the start.
"use strict";

(function () {
  const c = HMI.config;
  const u = HMI.ui;
  const $ = (id) => document.getElementById(id);

  const store = HMI.store;
  HMI.variants.restore(store.all()); // before the first frame: saved choices, a link wins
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
  HMI.variantPanel.mountSaved($("config-host"));

  // ---- tabs -------------------------------------------------------------------
  // Which scene a tab shows on the matrix. The map tab keeps the prototype
  // running, so that the keys still operate it and the map shows the focus.
  const TABS = { prototype: "prototype", map: "prototype", test: "test" };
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
    $("stage").hidden = name === "map";
    $("map-view").hidden = name !== "map";
    $("left").hidden = name === "map";
    for (const k of Object.keys(lefts)) lefts[k].hidden = k !== TABS[name] || name === "map";
    HMI.urlState.set("tab", name === "prototype" ? null : name);
    store.save({ tab: name });
    if (name === "map" && map) map.onShow();
  }
  // Kept for the overview map and the console: a scene key opens its tab.
  function showScene(key) { showTab(key === "test" ? "test" : "prototype"); }

  for (const b of document.querySelectorAll(".tabs [role=tab]")) {
    b.addEventListener("click", () => { b.blur(); showTab(b.dataset.tab); });
  }

  // ---- settings ---------------------------------------------------------------
  // Settings of the emulator, as they were left (store.js).
  const em = Object.assign({ look: matrix.look, zoom: 10, realSize: false, diff: 5, room: 10, fps: c.FPS, bits: 8, bright: 100, wheel: input.wheelMode },
    store.get("emulator") || {});
  const keepEm = (part) => store.save({ emulator: part });
  matrix.look = em.look;
  input.wheelMode = em.wheel;
  $("diff").value = em.diff; $("room").value = em.room; $("zoom").value = em.zoom;
  $("bits").value = em.bits; $("bright").value = em.bright;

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
    $("sum-limits").textContent = state.fps + " fps · " + matrix.grayBits + " bit · " + Math.round(matrix.brightness * 100) + " %";
    $("sum-input").textContent = "wheel: " + input.wheelMode;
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
    String(state.fps), (v) => { state.fps = +v; keepEm({ fps: state.fps }); summaries(); }));
  function applyBits() {
    matrix.grayBits = +$("bits").value;
    $("bits-out").textContent = matrix.grayBits + " bit = " + Math.pow(2, matrix.grayBits) + " levels";
  }
  function applyBright() {
    matrix.brightness = +$("bright").value / 100;
    $("bright-out").textContent = $("bright").value + " %";
  }
  $("bits").addEventListener("input", () => { applyBits(); keepEm({ bits: +$("bits").value }); summaries(); });
  $("bright").addEventListener("input", () => { applyBright(); keepEm({ bright: +$("bright").value }); summaries(); });
  applyBits(); applyBright();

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
    $("map-size").appendChild(u.field("Pictures", u.segmented([
      { value: "2", label: "2 px" }, { value: "3", label: "3 px" }, { value: "4", label: "4 px" },
    ], String(map.cell), (v) => map.setCell(+v))));
  }

  // A switched variant shows at once, on the matrix and on the map.
  HMI.variants.onChange(() => {
    store.saveDesign();
    summaries();
    if (map && tab === "map") map.draw(performance.now());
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
    const t = over.length ? "overflows: " + over.map((z) => names[z] + (frame.blocks && frame.blocks[z] ? " (" + frame.blocks[z] + ")" : "")).join(", ") : "";
    if ($("over").textContent !== t) $("over").textContent = t;
  }

  // ---- frame loop -------------------------------------------------------------
  // requestAnimationFrame runs at the rate of the screen, a new frame is drawn
  // only when 1/fps has passed, so a low frame rate looks as it would on the panel.
  let last = 0, frames = 0, fpsTime = 0, measured = 0;
  function loop(now) {
    requestAnimationFrame(loop);
    const interval = 1000 / state.fps;
    if (now - last < interval - 0.5) return;
    last = now;
    scene.draw(matrix, now);
    if (tab !== "map") matrix.render();
    overlay.update(tab === "prototype" ? scene.lastFrame : null);
    overflowNote(tab === "prototype" ? scene.lastFrame : null);
    if (map && tab === "map") map.tick(now);
    frames++;
    if (now - fpsTime >= 1000) { measured = frames; frames = 0; fpsTime = now; }
    statusLine(now);
    const extra = scene.status ? " · " + scene.status() : "";
    const w = input.lastWheel;
    const wheel = w.deltaY ? " · wheel " + (+w.deltaY.toFixed(1)) + (w.deltaMode ? " lines" : " px") : "";
    $("stats").textContent = "detents " + state.detents + " · presses " + state.presses + extra + wheel + " · " + measured + " fps";
  }

  load();
  applyCalibration();
  applySize();
  showTab(HMI.urlState.get("tab") || store.get("tab") || "prototype");
  applyRight();
  requestAnimationFrame(loop);

  // For tests in the browser console and in headless Chrome.
  HMI.app = { matrix, scenes, input, state, map, showTab, showEmulator, get tab() { return tab; }, get scene() { return scene; } };
})();
