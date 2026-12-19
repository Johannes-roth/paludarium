// Sounds of the piezo (step 7c): the events that make a sound, the sound sets
// A and B, RTTTL in and out, and writing the sets as a sound file. No DOM, so
// that it can be tested without a browser (tests/sound_test.js). Playing is
// in sound_player.js, the editor in sound_scene.js.
//
// The piezo has no timbre: tones of any pitch, pauses, volume by the duty
// cycle and gliding (sound_design). So a sound is a list of tones, each
//   [hz, ms, volume, glide]
//   hz      pitch in Hz, 0 = a pause
//   ms      duration in milliseconds
//   volume  0 to 100 %, on the piezo the duty cycle
//   glide   1: the pitch slides to the next tone during this one
// Data the firmware can take over, like the fonts and icons (README, “Sound”).
//
// The sets of the repo are in js/sounds/sets.js. What is changed in the
// editor is kept in this browser and replaces them until “Back to the sets
// of the repo”; “Save sounds as file” writes a new js/sounds/sets.js.
"use strict";

HMI.sounds = (function () {
  const KEY = "hmi_prototype_sounds";

  // Every event that makes a sound, with the names the navigator and the
  // simulated device give it (navigator.js, device_sim.js: sound()).
  const EVENTS = [
    { id: "detent", label: "Detent", names: ["detent"], hint: "One detent when turning (E66). Forward, or both ways when “Detent back” is empty" },
    { id: "detent_back", label: "Detent back", names: [], hint: "A detent to the left, e.g. falling where the detent rises (open_questions, “Sound design”). Empty: the same as “Detent”" },
    { id: "end_stop", label: "End stop", names: ["end stop"], hint: "A turn at the end of a row: the sound replaces the stop the encoder lacks (E60, E66)" },
    { id: "click", label: "Click", names: ["click"], hint: "A press that triggers something (E66)" },
    { id: "confirm", label: "Confirmation", names: ["confirm"], hint: "After the click, when the device carried out the command, e.g. “Seen” or “Start”. Not after a refused one" },
    { id: "start", label: "Start sound", names: ["start"], hint: "The device starts, after power on. Only played here" },
    { id: "advance_warning", label: "Advance warning", names: ["advance warning"], hint: "2 min before the end of the maintenance, soft like an interaction sound (E56, FW-O08)" },
    { id: "warning", label: "Warning", names: ["warning, quiet"], hint: "The piezo stage of a warning, quietly and never louder (alarms, “Times per level”)" },
    { id: "alarm", label: "Alarm", names: ["alarm, quiet", "alarm, louder"], hint: "The piezo stage of an alarm, first quietly, then louder. Clearly different from every other sound (sound_design)" },
  ];
  // How loud “quiet” is against “louder” in the escalation.
  const QUIET = 0.35;
  // Where the piezo sounds best (sound_design): marked in the editor.
  const BEST = { min: 2000, max: 5000 };

  let sets = [];
  let repo = [];
  let edited = false;
  const listeners = [];
  const emit = () => { for (const f of listeners) f(); };

  const copy = (x) => JSON.parse(JSON.stringify(x));
  // A number, or the default for anything that is not one (e.g. text in a
  // loaded file), so that the player never gets NaN.
  const numOr = (v, d) => (typeof v === "number" || (typeof v === "string" && v.trim() !== "")) && Number.isFinite(+v) ? +v : d;
  const clean = (t) => [Math.max(0, Math.round(+t[0] || 0)), Math.max(1, Math.round(+t[1] || 1)), Math.max(0, Math.min(100, Math.round(numOr(t[2], 50)))), t[3] ? 1 : 0];

  // spec: { id, label, note, sounds: { event: [[hz, ms, volume, glide], …] } }
  function make(spec) {
    const sounds = {};
    for (const e of EVENTS) sounds[e.id] = ((spec.sounds || {})[e.id] || []).map(clean);
    return { id: spec.id, label: spec.label || spec.id, note: spec.note || "", sounds };
  }

  function addSet(spec) {
    const s = make(spec);
    repo = repo.filter((x) => x.id !== s.id).concat([copy(s)]);
    if (!edited) sets = sets.filter((x) => x.id !== s.id).concat([s]);
    return s;
  }

  const getSet = (id) => sets.find((s) => s.id === id) || sets[0] || null;

  // The tones a sound name of the navigator or the device plays in a set,
  // with the volume factor of the escalation. dir: the direction of a turn.
  function forName(setId, name, dir = 1) {
    const set = getSet(setId);
    if (!set) return null;
    const ev = EVENTS.find((e) => e.names.includes(name));
    if (!ev) return null;
    let tones = set.sounds[ev.id];
    if (ev.id === "detent" && dir < 0 && set.sounds.detent_back.length) tones = set.sounds.detent_back;
    return { event: ev.id, tones, volume: /quiet/.test(name) ? QUIET : 1 };
  }

  const duration = (tones) => tones.reduce((s, t) => s + t[1], 0);

  // ---- what a frame plays (app.js) ---------------------------------------------------
  // The sounds the navigator and the device queued, { sound, t, dir }. Each
  // entry is heard once (heard: a WeakSet). One older than FRESH ms on the clock
  // (clock.js) is not played, so that a jump in time plays no burst; and of
  // one event only the newest plays, so that a jump over two steps of the
  // escalation does not play the alarm twice at once. on: false on the other
  // tabs or with the sound off, the entries are still marked heard.
  const FRESH = 500;
  function due(setId, lists, heard, now, on = true) {
    const byEvent = new Map();
    for (const list of lists) {
      for (const s of list) {
        if (heard.has(s)) continue;
        heard.add(s);
        if (!on || now - s.t > FRESH) continue;
        const p = forName(setId, s.sound, s.dir);
        if (!p) continue;
        byEvent.delete(p.event);
        byEvent.set(p.event, p);
      }
    }
    return [...byEvent.values()];
  }

  // ---- editing (sound_scene.js) --------------------------------------------------
  function change(fn) {
    fn();
    edited = true;
    keep();
    emit();
  }
  function setTones(setId, event, tones) {
    change(() => { const s = getSet(setId); if (s) s.sounds[event] = tones.map(clean); });
  }

  function keep() {
    try { localStorage.setItem(KEY, JSON.stringify(sets)); } catch (e) { /* kept until reload */ }
  }
  function restore() {
    let saved = null;
    try { saved = JSON.parse(localStorage.getItem(KEY) || "null"); } catch (e) { saved = null; }
    if (!Array.isArray(saved) || !saved.length) return;
    try { sets = saved.map(make); edited = true; } catch (e) { /* broken: the repo sets stay */ }
    emit();
  }
  function backToRepo() {
    try { localStorage.removeItem(KEY); } catch (e) { /* ignore */ }
    sets = repo.map((s) => make(copy(s)));
    edited = false;
    emit();
  }

  // ---- notes and RTTTL ---------------------------------------------------------------
  // RTTTL (Ring Tone Text Transfer Language), the text format of old mobile
  // ring tones that many piezo libraries play:
  //   name:d=4,o=5,b=120:8c6,8e6,p,4g.6
  // d, o, b: the default duration (1 whole … 32), octave and beats per minute
  // (a beat is a quarter note); then the notes: duration, note (c … b, # for
  // sharp, p for a pause), a dot for one and a half, octave.
  const NOTES = ["c", "c#", "d", "d#", "e", "f", "f#", "g", "g#", "a", "a#", "b"];
  const hzOf = (note, octave) => 440 * Math.pow(2, (NOTES.indexOf(note) + 12 * (octave + 1) - 69) / 12);
  // The nearest note of a pitch, e.g. 4186 Hz → "c8", for the editor.
  function noteOf(hz) {
    if (!hz) return "";
    const n = Math.round(69 + 12 * Math.log2(hz / 440));
    return NOTES[((n % 12) + 12) % 12].toUpperCase() + (Math.floor(n / 12) - 1);
  }

  // Returns { name, tones } or throws an Error that says why not. Two notes
  // of the same pitch in a row would sound as one long tone on the piezo:
  // the first gives 10 % of its time to a pause.
  function parseRtttl(text, volume = 70) {
    const src = String(text).trim().replace(/\s+/g, "");
    const parts = src.split(":");
    if (parts.length !== 3) throw new Error("RTTTL has three parts separated by “:”, name:d=4,o=5,b=120:notes");
    const [name, head, body] = parts;
    const def = { d: 4, o: 6, b: 63 };
    for (const kv of head.split(",").filter(Boolean)) {
      const m = kv.match(/^([dob])=(\d+)$/i);
      if (!m) throw new Error("unknown setting “" + kv + "”, only d, o and b");
      def[m[1].toLowerCase()] = +m[2];
    }
    if (!def.b) throw new Error("b (beats per minute) is 0");
    const whole = 4 * 60000 / def.b;
    const tones = [];
    for (const raw of body.split(",").filter(Boolean)) {
      const m = raw.toLowerCase().match(/^(\d{1,2})?([a-gp])(#?)(\.?)(\d)?(\.?)$/);
      if (!m) throw new Error("“" + raw + "” is not a note");
      const dur = m[1] ? +m[1] : def.d;
      if (![1, 2, 4, 8, 16, 32].includes(dur)) throw new Error("“" + raw + "”: duration " + dur + ", only 1, 2, 4, 8, 16, 32");
      let ms = whole / dur;
      if (m[4] || m[6]) ms *= 1.5;
      const octave = m[5] ? +m[5] : def.o;
      if (m[2] !== "p" && NOTES.indexOf(m[2] + m[3]) < 0) throw new Error("“" + raw + "”: " + m[2] + "# is no note, RTTTL knows c# d# f# g# a#");
      const hz = m[2] === "p" ? 0 : hzOf(m[2] + m[3], octave);
      tones.push([Math.round(hz), Math.round(ms), hz ? volume : 0, 0]);
    }
    if (!tones.length) throw new Error("no notes");
    const out = [];
    tones.forEach((t, i) => {
      const next = tones[i + 1];
      if (t[0] && next && next[0] === t[0]) {
        const gap = Math.max(1, Math.round(t[1] / 10));
        out.push([t[0], t[1] - gap, t[2], 0], [0, gap, 0, 0]);
      } else out.push(t);
    });
    return { name: name || "rtttl", tones: out };
  }

  // Tones as RTTTL. Volume and gliding are lost, the format has neither. The
  // tempo is chosen so that the durations fit best; a pitch becomes the
  // nearest note of the octaves 4 to 7, which the format knows. info, if
  // given, gets the durations that changed: info.changed = [[from, to] ms].
  function toRtttl(tones, name = "sound", info = null) {
    if (info) info.changed = [];
    if (!tones.length) return name + ":d=4,o=6,b=120:p";
    const LEN = [];
    for (const d of [1, 2, 4, 8, 16, 32]) { LEN.push({ d, dot: false, k: 1 / d }); LEN.push({ d, dot: true, k: 1.5 / d }); }
    let best = null;
    for (let b = 25; b <= 900; b++) {
      const whole = 4 * 60000 / b;
      let err = 0;
      for (const t of tones) {
        let e = Infinity;
        for (const l of LEN) e = Math.min(e, Math.abs(whole * l.k - t[1]) / t[1]);
        err += e;
      }
      if (!best || err < best.err - 1e-9) best = { b, err };
    }
    const whole = 4 * 60000 / best.b;
    const notes = tones.map((t) => {
      let l = LEN[0], e = Infinity;
      for (const x of LEN) { const d = Math.abs(whole * x.k - t[1]); if (d < e) { e = d; l = x; } }
      const ms = Math.round(whole * l.k);
      if (info && ms !== t[1]) info.changed.push([t[1], ms]);
      let note = "p", oct = "";
      if (t[0]) {
        let n = Math.round(69 + 12 * Math.log2(t[0] / 440));
        n = Math.max(60, Math.min(107, n)); // c4 … b7
        note = NOTES[n % 12];
        oct = String(Math.floor(n / 12) - 1);
      }
      return l.d + note + (l.dot ? "." : "") + oct;
    });
    return name.replace(/[:,\s]+/g, "_").slice(0, 10) + ":d=4,o=6,b=" + best.b + ":" + notes.join(",");
  }

  // ---- the sets as a sound file -------------------------------------------------------
  function toFile() {
    const out = [
      "// The sound sets of the piezo (README, “Sound”), changed in the sound editor of",
      "// the HMI prototype. Format: js/sounds.js. One tone per line: pitch in Hz",
      "// (0 = pause), duration in ms, volume in %, 1 = glides to the next tone.",
      "\"use strict\";",
      "",
    ];
    for (const s of sets) {
      out.push("HMI.sounds.addSet({");
      out.push("  id: " + JSON.stringify(s.id) + ",");
      out.push("  label: " + JSON.stringify(s.label) + ",");
      if (s.note) out.push("  note: " + JSON.stringify(s.note) + ",");
      out.push("  sounds: {");
      for (const e of EVENTS) {
        const t = s.sounds[e.id];
        if (!t.length) { out.push("    " + e.id + ": [],"); continue; }
        out.push("    " + e.id + ": [");
        for (const x of t) out.push("      [" + x.join(", ") + "],");
        out.push("    ],");
      }
      out.push("  },", "});", "");
    }
    return out.join("\n");
  }

  // Reads a sound file back (“Load sounds file”). The file is not run.
  function parseFile(text) {
    const specs = [];
    const re = /HMI\.sounds\.addSet\((\{[\s\S]*?\n\})\);/g;
    let m;
    while ((m = re.exec(String(text)))) {
      const json = m[1]
        .replace(/^\s*\/\/.*$/gm, "")
        .replace(/^(\s*)([a-zA-Z_][a-zA-Z0-9_]*):/gm, "$1\"$2\":")
        .replace(/,(\s*[}\]])/g, "$1");
      try { specs.push(JSON.parse(json)); } catch (e) { throw new Error("the sound file could not be read: " + e.message); }
    }
    if (!specs.length) throw new Error("not a sound file of the tool (no HMI.sounds.addSet)");
    return specs;
  }
  function load(specs) { change(() => { sets = specs.map(make); }); }

  // ---- the piezo test on the breadboard ------------------------------------------------
  // The sketch src/breadboard/piezo_test reads one command per line over the
  // serial port (its README). MAX_SERIAL_TONES is MAX_TONES there.
  const MAX_SERIAL_TONES = 128;
  // The tones as one play command: "p hz ms volume glide hz ms …".
  function toSerial(tones) {
    if (tones.length > MAX_SERIAL_TONES) throw new Error(tones.length + " tones, the piezo test plays at most " + MAX_SERIAL_TONES);
    return "p " + tones.map((t) => clean(t).join(" ")).join(" ");
  }
  // The lines that play tones on the breadboard: the stage (5 or 12 V), the
  // volume factor in % (0–100) and the tones.
  function serialLines(tones, stage = 5, factor = 100) {
    const f = Math.max(0, Math.min(100, Math.round(numOr(factor, 100))));
    return [stage === 12 ? "12v" : "5v", "f " + f, toSerial(tones)];
  }

  return {
    EVENTS, QUIET, BEST, FRESH, addSet, forName, due, duration, setTones, restore, backToRepo,
    parseRtttl, toRtttl, noteOf, hzOf, toFile, parseFile, load,
    MAX_SERIAL_TONES, toSerial, serialLines,
    getSet, all: () => sets.slice(),
    get edited() { return edited; },
    onChange: (f) => listeners.push(f),
  };
})();
