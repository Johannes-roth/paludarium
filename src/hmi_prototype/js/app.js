// Ties everything together: the frame loop at the chosen frame rate, the panel
// with the settings, and the real size with calibration.
"use strict";

(function () {
  const c = HMI.config;
  const $ = (id) => document.getElementById(id);

  const matrix = new HMI.Matrix($("matrix"));
  // Views: every scene in HMI.scenes appears in the panel. Each keeps its own state.
  const scenes = {};
  for (const key of Object.keys(HMI.scenes)) {
    scenes[key] = new HMI.scenes[key]();
    const opt = document.createElement("option");
    opt.value = key;
    opt.textContent = HMI.scenes[key].label;
    $("view").appendChild(opt);
  }
  // A scene may bring its own controls (method mountPanel), shown under “Situation”.
  let scene = null;
  function showScene(key) {
    scene = scenes[key];
    $("view").value = key;
    const panel = $("scene-panel");
    panel.innerHTML = "";
    $("scene-section").hidden = !scene.mountPanel;
    if (scene.mountPanel) scene.mountPanel(panel);
  }
  showScene(scenes.prototype ? "prototype" : "test");
  $("view").addEventListener("change", (e) => showScene(e.target.value));
  const input = new HMI.Input($("matrix"));

  const state = {
    fps: c.FPS,
    zoom: 10,           // CSS pixels per LED when not in real size
    realSize: false,
    pxPerMm: 96 / 25.4, // CSS pixels per millimeter, corrected by the calibration
    detents: 0,
    presses: 0,
  };

  // Settings survive a reload if the browser allows storage. Light convenience only.
  function load() {
    try {
      const s = JSON.parse(localStorage.getItem("hmi_prototype") || "{}");
      if (s.pxPerMm) state.pxPerMm = s.pxPerMm;
    } catch (e) { /* storage not available: defaults stay */ }
  }
  function save() {
    try { localStorage.setItem("hmi_prototype", JSON.stringify({ pxPerMm: state.pxPerMm })); } catch (e) { /* ignore */ }
  }

  function applySize() {
    const cell = state.realSize ? c.PITCH_MM * state.pxPerMm : state.zoom;
    matrix.setCellSize(cell);
    $("size-out").textContent = state.realSize
      ? "real size " + Math.round(c.WIDTH * c.PITCH_MM) + " × " + Math.round(c.HEIGHT * c.PITCH_MM) + " mm"
      : state.zoom + " px per LED";
    $("zoom").disabled = state.realSize;
  }

  // Calibration: a card of 85.6 mm (bank card, ISO/IEC 7810 ID-1) shown on screen.
  function applyCalibration() {
    $("card").style.width = (85.6 * state.pxPerMm) + "px";
    $("card").style.height = (53.98 * state.pxPerMm) + "px";
    $("calib").value = Math.round(state.pxPerMm * 100);
  }

  // Panel
  $("look").addEventListener("change", (e) => {
    matrix.look = e.target.value;
    $("diffusion").hidden = matrix.look !== "diffused";
  });
  function applyDiffusion() {
    matrix.diffusionMm = +$("diff").value / 10;
    matrix.roomLight = +$("room").value / 100;
    $("diff-out").textContent = matrix.diffusionMm.toFixed(1) + " mm";
    $("room-out").textContent = $("room").value + " %";
  }
  $("diff").addEventListener("input", applyDiffusion);
  $("room").addEventListener("input", applyDiffusion);
  applyDiffusion();
  $("wheel").addEventListener("change", (e) => { input.wheelMode = e.target.value; });

  // After every use of the panel the focus goes back to the page, so that the
  // arrow keys turn the encoder again instead of changing a select.
  document.querySelector(".panel").addEventListener("change", (e) => {
    if (e.target.blur) e.target.blur();
  });
  document.querySelector(".panel").addEventListener("click", (e) => {
    if (e.target.tagName === "BUTTON") e.target.blur();
  });
  $("zoom").addEventListener("input", (e) => { state.zoom = +e.target.value; applySize(); });
  $("real").addEventListener("change", (e) => { state.realSize = e.target.checked; applySize(); });
  $("fps").addEventListener("change", (e) => { state.fps = +e.target.value; });
  $("bits").addEventListener("input", (e) => {
    matrix.grayBits = +e.target.value;
    $("bits-out").textContent = e.target.value + " bit = " + Math.pow(2, +e.target.value) + " levels";
  });
  $("bright").addEventListener("input", (e) => {
    matrix.brightness = +e.target.value / 100;
    $("bright-out").textContent = e.target.value + " %";
  });
  $("calib-open").addEventListener("click", () => { $("calibration").hidden = !$("calibration").hidden; });
  $("calib").addEventListener("input", (e) => {
    state.pxPerMm = +e.target.value / 100;
    applyCalibration(); applySize(); save();
  });

  // Overview map of every structure file (step 3), below the prototype.
  const map = HMI.OverviewMap ? new HMI.OverviewMap($("map"), { matrix, scenes, showScene }) : null;

  input.onTurn = (dir) => { state.detents += dir; scene.turn(dir); };
  input.onPress = () => { state.presses++; scene.press(); };

  // Frame loop: requestAnimationFrame runs at the rate of the screen, a new frame
  // is drawn only when 1/fps has passed, so a low frame rate looks as it would on the panel.
  let last = 0, frames = 0, fpsTime = 0, measured = 0;
  function loop(now) {
    requestAnimationFrame(loop);
    const interval = 1000 / state.fps;
    if (now - last < interval - 0.5) return;
    last = now;
    scene.draw(matrix, now);
    matrix.render();
    if (map) map.tick(now);
    frames++;
    if (now - fpsTime >= 1000) { measured = frames; frames = 0; fpsTime = now; }
    const extra = scene.status ? " · " + scene.status() : "";
    const w = input.lastWheel;
    const wheel = w.deltaY ? " · last wheel event " + (+w.deltaY.toFixed(1)) + (w.deltaMode ? " lines" : " px") : "";
    $("stats").textContent = "detents " + state.detents + " · presses " + state.presses + extra + wheel + " · " + measured + " fps";
  }

  load();
  applyCalibration();
  applySize();
  requestAnimationFrame(loop);

  // For tests in the browser console and in headless Chrome.
  HMI.app = { matrix, scenes, input, state, map, get scene() { return scene; } };
})();
