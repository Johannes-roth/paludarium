// The last choices of the tool, kept so that it opens as it was left (user,
// 13.11.2026): the variants and the timeout, the marks “decided”, the open
// tab, the settings of the emulator and whether the overview map shows one
// structure or all (mapShow).
//
// Kept in the storage of the browser (localStorage), automatically after
// every change. Chrome keeps it for every file opened by double-click on
// this computer. As a file: “Save as file” downloads the same data as
// hmi_prototype_settings.json, “Load file” reads such a file back, e.g. on
// another computer or after the browser data was cleared.
//
// A link with variants in the address wins over what is saved (variants.js,
// restore), so that a link still shows exactly its view.
"use strict";

HMI.store = (function () {
  const KEY = "hmi_prototype_settings";
  const FILE = "hmi_prototype_settings.json";
  const VERSION = 1;
  let data = read();
  let timer = null;

  function read() {
    try {
      const d = JSON.parse(localStorage.getItem(KEY) || "{}");
      return d && typeof d === "object" ? d : {};
    } catch (e) { return {}; } // storage not available: nothing is remembered
  }

  function write() {
    try { localStorage.setItem(KEY, JSON.stringify(data)); } catch (e) { /* ignore */ }
  }

  // Merges one part ({ emulator: {...} } or { tab: "map" }) and writes it a
  // moment later, so that a dragged slider does not write on every step.
  function save(part) {
    for (const [k, v] of Object.entries(part)) {
      data[k] = v && typeof v === "object" && !Array.isArray(v) ? Object.assign({}, data[k] || {}, v) : v;
    }
    data.version = VERSION;
    data.saved = new Date().toISOString();
    clearTimeout(timer);
    timer = setTimeout(write, 200);
  }

  // Replaces the variants and the marks as a whole (they can also lose keys).
  function saveDesign() {
    data.variants = HMI.variants.snapshot();
    data.decided = HMI.variants.decidedSnapshot();
    save({});
  }

  function exportFile() {
    clearTimeout(timer);
    saveDesign();
    write();
    const blob = new Blob([JSON.stringify(data, null, 2) + "\n"], { type: "application/json" });
    const a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = FILE;
    document.body.appendChild(a);
    a.click();
    setTimeout(() => { URL.revokeObjectURL(a.href); a.remove(); }, 1000);
  }

  // Reads a file chosen by the user. The tool opens afresh with it: the
  // address is cleared, so that the file and not an old link counts.
  function importFile(file, onError) {
    const r = new FileReader();
    r.onload = () => {
      let d;
      try { d = JSON.parse(r.result); } catch (e) { onError("not a settings file (no JSON)"); return; }
      if (!d || typeof d !== "object" || !(d.variants || d.emulator || d.decided)) { onError("not a settings file of the HMI prototype"); return; }
      data = d;
      write();
      location.hash = "";
      location.reload();
    };
    r.onerror = () => onError("the file could not be read");
    r.readAsText(file);
  }

  // Forgets everything saved, the tool opens with the starting values.
  // “Forget”: everything the tool keeps in this browser under its prefix,
  // loaded fonts included. The calibration of the real size (key
  // “hmi_prototype”, without the prefix) stays with the screen.
  function clear() {
    clearTimeout(timer);
    data = {};
    try {
      const keys = [];
      for (let i = 0; i < localStorage.length; i++) keys.push(localStorage.key(i));
      for (const k of keys) if (k && (k === KEY || k.startsWith("hmi_prototype_"))) localStorage.removeItem(k);
    } catch (e) { /* ignore */ }
  }

  return {
    FILE,
    get: (k) => data[k],
    all: () => data,
    save, saveDesign, exportFile, importFile, clear,
  };
})();
