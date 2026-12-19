// The tab “Sound” (step 7c): one sound per event of the piezo, in the sound
// sets A and B, drawn as tones over time and changed tone by tone, RTTTL in
// and out (README, “Sound”). The set being changed is the one of the switch
// “Sound set” on the right, which the click-through plays.
//
// Turning goes from event to event, a press plays the sound.
"use strict";

HMI.scenes = HMI.scenes || {};

HMI.scenes.sound = class {
  static label = "Sound";

  constructor() {
    this.st = Object.assign({ event: "detent", rtttl: "beep:d=16,o=6,b=180:c,e,g,8c7", target: "browser", stage: 5, factor: 100 }, (HMI.store && HMI.store.get("soundEditor")) || {});
    if (!HMI.sounds.EVENTS.some((e) => e.id === this.st.event)) this.st.event = "detent";
    // The piezo test on the breadboard (#457): where the play buttons play.
    // Not connected after a reload, so the browser plays until “Connect”.
    this.st.target = "browser";
    this.ui = {};
    this.cursor = null; // { start, ms } of the sound playing in the editor
    HMI.sounds.onChange(() => this.refresh());
    HMI.variants.onChange((id) => { if (id === "sound_set") this.refresh(); });
  }

  keep() { if (HMI.store) HMI.store.save({ soundEditor: Object.assign({}, this.st) }); }
  setId() { return HMI.variants.get("sound_set"); }
  set() { return HMI.sounds.getSet(this.setId()); }
  tones() { const s = this.set(); return s ? s.sounds[this.st.event] : []; }
  event() { return HMI.sounds.EVENTS.find((e) => e.id === this.st.event); }

  choose(id) { this.st.event = id; this.keep(); this.refresh(); }

  // ---- the encoder --------------------------------------------------------------
  turn(dir) {
    const ids = HMI.sounds.EVENTS.map((e) => e.id);
    const k = ids.indexOf(this.st.event);
    const n = Math.max(0, Math.min(ids.length - 1, k + dir)); // end stop (E60)
    if (n !== k) this.choose(ids[n]);
  }
  press() { this.play(); }
  status() {
    const t = this.tones();
    return this.event().label + " · set " + this.setId().toUpperCase() + " · " + t.length + " tones · " + HMI.sounds.duration(t) + " ms";
  }
  draw(m) { m.clear(); } // the matrix is not shown on this tab

  // The tones of the event in a set; an empty “Detent back” plays “Detent”.
  tonesOf(setId) {
    const s = HMI.sounds.getSet(setId || this.setId());
    const ev = this.st.event;
    let tones = s ? s.sounds[ev] : [];
    if (ev === "detent_back" && !tones.length && s) tones = s.sounds.detent;
    return tones;
  }

  // Plays the sound of the event; with setId another set, for A/B. On the
  // piezo of the breadboard when “Plays on” is “Piezo”.
  play(setId) {
    const tones = this.tonesOf(setId);
    if (this.st.target === "device") { this.playDevice(tones); return; }
    HMI.soundPlayer.unlock();
    const ms = HMI.soundPlayer.play(tones, 1);
    if (!ms && !HMI.soundPlayer.ready) this.say("The browser starts sound only after a key or a click on the page: once more.");
    this.cursor = ms ? { start: performance.now(), ms } : null;
    if (ms) this.animate();
  }

  // ---- the piezo test on the breadboard (#457) ---------------------------------------
  lines(tones) { return HMI.sounds.serialLines(tones, this.st.stage, this.st.factor); }

  async playDevice(tones) {
    if (!tones.length) { this.device("Empty: no sound."); return; }
    try {
      await HMI.deviceSerial.send(this.lines(tones));
    } catch (e) { this.device("Not played: " + e.message + ".", true); }
  }

  async connect() {
    try {
      if (HMI.deviceSerial.connected) {
        await HMI.deviceSerial.disconnect();
        this.st.target = "browser";
        this.device("Disconnected: the browser plays again.");
      } else {
        await HMI.deviceSerial.connect();
        this.st.target = "device";
        this.device("Connected: the play buttons play on the piezo.");
      }
    } catch (e) { this.device("Not connected: " + e.message + ".", true); }
    this.deviceRefresh();
  }

  copyLines() {
    let text;
    try { text = this.lines(this.tonesOf()).join("\n"); }
    catch (e) { this.device("Not copied: " + e.message + ".", true); return; }
    const done = (ok) => this.device(ok ? "Copied: paste the three lines into the Serial Monitor, one at a time." : "The browser did not copy: the lines are in the console (F12).");
    try { navigator.clipboard.writeText(text).then(() => done(true), () => { console.log(text); done(false); }); }
    catch (e) { console.log(text); done(false); }
  }

  device(text, bad) {
    if (!this.ui.devMsg) return;
    this.ui.devMsg.textContent = text;
    this.ui.devMsg.dataset.bad = bad ? "1" : "";
  }

  deviceRefresh() {
    if (!this.ui.devConnect) return;
    const on = HMI.deviceSerial.connected;
    if (!on) this.st.target = "browser";
    this.ui.devConnect.textContent = on ? "Disconnect" : "Connect …";
    this.ui.devTarget.set(this.st.target);
    this.ui.device.setSummary(on ? "connected · " + this.st.stage + " V · " + this.st.factor + " %" : "not connected");
  }

  say(text, bad) {
    if (!this.ui.msg) return;
    this.ui.msg.textContent = text;
    this.ui.msg.dataset.bad = bad ? "1" : "";
  }

  // ---- left column ----------------------------------------------------------------------
  mountLeft(col) {
    const u = HMI.ui;
    const set = u.section("sound_set", "Sound set", true);
    this.ui.set = set;
    this.ui.setSeg = u.segmented(HMI.variants.SWITCHES.find((s) => s.id === "sound_set").options, this.setId(), (v) => HMI.variants.set("sound_set", v));
    set.body.appendChild(u.field("Set", this.ui.setSeg));
    this.ui.setNote = u.el("p", "note");
    set.body.appendChild(this.ui.setNote);
    const file = u.el("input");
    file.type = "file";
    file.accept = ".js";
    file.hidden = true;
    file.addEventListener("change", () => {
      const chosen = file.files && file.files[0];
      file.value = "";
      file.blur();
      if (!chosen) return;
      const r = new FileReader();
      r.onload = () => {
        try { HMI.sounds.load(HMI.sounds.parseFile(r.result)); this.say("Loaded: " + HMI.sounds.all().length + " sets."); }
        catch (e) { this.say("Not loaded: " + e.message + ".", true); }
      };
      r.readAsText(chosen);
    });
    const row = u.el("div", "btn-row");
    row.appendChild(u.button("Save sounds as file", () => this.save()));
    row.appendChild(u.button("Load sounds file …", () => file.click()));
    set.body.appendChild(row);
    set.body.appendChild(file);
    this.ui.back = u.button("Back to the sets of the repo", () => HMI.sounds.backToRepo());
    set.body.appendChild(this.ui.back);
    set.body.appendChild(u.el("p", "note", "What you change is kept in this browser and played in the click-through. For the repo: “Save sounds as file” writes both sets as js/sounds/sets.js."));

    // The piezo test on the breadboard (#457, src/breadboard/piezo_test).
    const dev = u.section("sound_device", "Piezo on the breadboard", false);
    this.ui.device = dev;
    this.ui.devConnect = u.button("Connect …", () => this.connect());
    this.ui.devConnect.title = "Web Serial (Chrome): choose the port of the ESP32 with the sketch piezo_test";
    dev.body.appendChild(this.ui.devConnect);
    this.ui.devTarget = u.segmented([
      { value: "browser", label: "Browser", title: "The play buttons play in the browser" },
      { value: "device", label: "Piezo", title: "The play buttons play on the piezo of the breadboard" },
    ], this.st.target, (v) => {
      if (v === "device" && !HMI.deviceSerial.connected) { this.device("Connect first.", true); this.deviceRefresh(); return; }
      this.st.target = v;
      this.deviceRefresh();
    });
    dev.body.appendChild(u.field("Plays on", this.ui.devTarget));
    const stage = u.segmented([
      { value: 5, label: "5 V", title: "Q5 at 5 V, as built first (E85)" },
      { value: 12, label: "12 V", title: "The 12 V stage on (Q6, Q7)" },
    ], this.st.stage, (v) => { this.st.stage = +v; this.keep(); this.deviceRefresh(); });
    dev.body.appendChild(u.field("Stage", stage));
    dev.body.appendChild(u.slider("Volume factor", { min: 0, max: 100, step: 5, value: this.st.factor }, (v) => v + " %", (v) => { this.st.factor = v; this.keep(); this.deviceRefresh(); }));
    const devRow = u.el("div", "btn-row");
    devRow.appendChild(u.button("Copy as Serial line", () => this.copyLines()));
    dev.body.appendChild(devRow);
    this.ui.devMsg = u.el("p", "note font-msg");
    dev.body.appendChild(this.ui.devMsg);
    dev.body.appendChild(u.el("p", "note", "Volume 100 % is 50 % duty cycle on the piezo, the factor scales every tone (the alarm “quiet” is 35 %). Stage and factor go with every sound. Without Chrome: “Copy as Serial line” and paste the lines into the Serial Monitor. How to wire and what to listen for: src/breadboard/piezo_test/README.md."));
    HMI.deviceSerial.onLine((line) => {
      if (line === "disconnected") this.deviceRefresh();
      if (/^ERROR/.test(line)) this.device(line, true);
      else if (/^(play|done|sweep|stopped|5 V|12 V)/.test(line)) this.device(line);
    });
    this.deviceRefresh();

    const evs = u.section("sound_events", "Events", true);
    this.ui.events = evs;
    this.ui.list = u.el("div", "event-list");
    evs.body.appendChild(this.ui.list);

    const how = u.section("sound_about", "How to read it", false);
    how.body.innerHTML = `<ul class="plain">
      <li><b>Turn</b> goes from event to event, <b>press</b> plays its sound.</li>
      <li>The browser plays a <b>square wave</b>, like the signal of the piezo: roughly close, enough to compare. The real check is on the piezo (issue #211).</li>
      <li>The piezo sounds best between <b>2 and 5 kHz</b> (sound_design): that band is lit in the picture, a tone outside it is amber in the table.</li>
      <li><b>Volume</b> of the speakers and the sounds in the click-through: “Emulator” › “Sound” in the top bar.</li>
    </ul>`;

    col.appendChild(set.el);
    col.appendChild(dev.el);
    col.appendChild(evs.el);
    col.appendChild(how.el);
    this.refresh();
  }

  save() {
    const blob = new Blob([HMI.sounds.toFile()], { type: "text/javascript" });
    const a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = "sets.js";
    document.body.appendChild(a);
    a.click();
    setTimeout(() => { URL.revokeObjectURL(a.href); a.remove(); }, 1000);
  }

  // ---- the editor in the middle ------------------------------------------------------------
  mountMain(el) {
    const u = HMI.ui;
    this.main = el;
    const head = u.el("div", "sound-head");
    this.ui.title = u.el("h2", "sound-title");
    head.appendChild(this.ui.title);
    const play = u.el("div", "btn-row sound-play");
    play.appendChild(u.button("▶ Play", () => this.play()));
    this.ui.playA = u.button("▶ A", () => this.play("a"));
    this.ui.playB = u.button("▶ B", () => this.play("b"));
    this.ui.playA.title = "This event in set A";
    this.ui.playB.title = "This event in set B";
    play.appendChild(this.ui.playA);
    play.appendChild(this.ui.playB);
    play.appendChild(u.button("■ Stop", () => {
      HMI.soundPlayer.stop();
      if (HMI.deviceSerial.connected) HMI.deviceSerial.send(["s"]).catch(() => {});
      this.cursor = null;
      this.picture();
    }));
    head.appendChild(play);
    el.appendChild(head);
    this.ui.hint = u.el("p", "note");
    el.appendChild(this.ui.hint);

    this.ui.canvas = u.el("canvas", "sound-pic");
    el.appendChild(this.ui.canvas);

    this.ui.table = u.el("table", "tones");
    el.appendChild(this.ui.table);
    const add = u.el("div", "btn-row tone-add");
    add.appendChild(u.button("+ Tone", () => this.edit((t) => t.concat([[t.length && t[t.length - 1][0] ? t[t.length - 1][0] : 4000, 50, 60, 0]]))));
    add.appendChild(u.button("+ Pause", () => this.edit((t) => t.concat([[0, 50, 0, 0]]))));
    add.appendChild(u.button("Clear", () => this.edit(() => [])));
    el.appendChild(add);

    const rt = u.el("div", "rtttl");
    rt.appendChild(u.el("h3", "", "RTTTL"));
    rt.appendChild(u.el("p", "note", "The text format of old ring tones, e.g. beep:d=16,o=6,b=180:c,e,g,8c7. Import replaces the tones of this event. Export loses volume and gliding, RTTTL has neither."));
    const ta = u.el("textarea", "own-texts rtttl-text");
    ta.rows = 3;
    ta.spellcheck = false;
    ta.value = this.st.rtttl;
    ta.addEventListener("input", () => { this.st.rtttl = ta.value; this.keep(); });
    this.ui.rtttl = ta;
    rt.appendChild(ta);
    const file = u.el("input");
    file.type = "file";
    file.accept = ".rtttl,.rtx,.txt";
    file.hidden = true;
    file.addEventListener("change", () => {
      const chosen = file.files && file.files[0];
      file.value = "";
      file.blur();
      if (!chosen) return;
      const r = new FileReader();
      r.onload = () => { ta.value = String(r.result).trim().split(/\r?\n/)[0]; this.st.rtttl = ta.value; this.keep(); this.importRtttl(); };
      r.readAsText(chosen);
    });
    const b = u.el("div", "btn-row");
    b.appendChild(u.button("Import", () => this.importRtttl()));
    b.appendChild(u.button("Load file …", () => file.click()));
    b.appendChild(u.button("Export", () => {
      const info = {};
      ta.value = HMI.sounds.toRtttl(this.tones(), this.st.event, info);
      this.st.rtttl = ta.value;
      this.keep();
      const ch = info.changed;
      this.say("Exported: volume and gliding are not in RTTTL." + (ch.length ? " " + ch.length + " of " + this.tones().length + " durations rounded to what RTTTL can write, e.g. " + ch[0][0] + " ms → " + ch[0][1] + " ms." : ""));
    }));
    rt.appendChild(b);
    rt.appendChild(file);
    this.ui.msg = u.el("p", "note font-msg");
    rt.appendChild(this.ui.msg);
    el.appendChild(rt);
    this.refresh();
  }

  importRtttl() {
    try {
      const r = HMI.sounds.parseRtttl(this.ui.rtttl.value);
      this.edit(() => r.tones);
      this.say("Imported “" + r.name + "”: " + r.tones.length + " tones, " + HMI.sounds.duration(r.tones) + " ms.");
    } catch (e) { this.say("Not imported: " + e.message + ".", true); }
  }

  edit(fn) {
    HMI.sounds.setTones(this.setId(), this.st.event, fn(this.tones().map((t) => t.slice())));
  }

  refresh() {
    const u = HMI.ui;
    const s = this.set();
    if (this.ui.setSeg) {
      this.ui.setSeg.set(this.setId());
      this.ui.setNote.textContent = s ? s.note : "";
      this.ui.back.disabled = !HMI.sounds.edited;
      this.ui.set.setSummary(this.setId().toUpperCase() + (HMI.sounds.edited ? " · changed here" : " · as in the repo"));
      // The events, each with its duration and a play button.
      this.ui.list.innerHTML = "";
      for (const e of HMI.sounds.EVENTS) {
        const t = s ? s.sounds[e.id] : [];
        const row = u.el("div", "event-row");
        row.dataset.on = String(e.id === this.st.event);
        const name = u.button(e.label, () => this.choose(e.id), "event-name");
        row.appendChild(name);
        row.appendChild(u.el("span", "font-info", t.length ? HMI.sounds.duration(t) + " ms" : e.id === "detent_back" ? "as Detent" : "empty"));
        const p = u.button("▶", () => { this.choose(e.id); this.play(); }, "event-play");
        p.title = "Play";
        row.appendChild(p);
        this.ui.list.appendChild(row);
      }
      this.ui.events.setSummary(this.event().label);
    }
    if (!this.main) return;
    const ev = this.event();
    this.ui.title.textContent = ev.label;
    this.ui.hint.textContent = ev.hint;
    this.table();
    this.picture();
  }

  // One row per tone: pitch with its note, duration, volume, glide, order.
  table() {
    const u = HMI.ui;
    const T = this.ui.table;
    const tones = this.tones();
    T.innerHTML = "";
    const head = u.el("tr");
    for (const h of ["", "Pitch", "", "Duration", "Volume", "Glide", ""]) head.appendChild(u.el("th", "", h));
    T.appendChild(head);
    if (!tones.length) {
      const tr = u.el("tr");
      const td = u.el("td", "note", this.st.event === "detent_back" ? "Empty: a detent back plays “Detent”." : "Empty: no sound.");
      td.colSpan = 7;
      tr.appendChild(td);
      T.appendChild(tr);
      return;
    }
    const B = HMI.sounds.BEST;
    tones.forEach((t, i) => {
      const tr = u.el("tr");
      if (!t[0]) tr.className = "pause";
      tr.appendChild(u.el("td", "num", String(i + 1)));
      const num = (v, min, max, step, w, fn) => {
        const n = u.el("input", "tone-in");
        n.type = "number"; n.min = min; n.max = max; n.step = step; n.value = v;
        n.style.width = w + "px";
        n.addEventListener("change", () => { fn(+n.value); n.blur(); });
        return n;
      };
      const hz = u.el("td");
      const hzIn = num(t[0], 0, 20000, 10, 76, (v) => this.edit((a) => { a[i][0] = v; return a; }));
      hz.appendChild(hzIn);
      hz.appendChild(u.el("span", "unit", "Hz"));
      if (t[0] && (t[0] < B.min || t[0] > B.max)) hz.className = "warn-cell";
      hz.title = t[0] ? (t[0] < B.min || t[0] > B.max ? "Outside 2–5 kHz, where the piezo sounds best" : "") : "0 Hz: a pause";
      tr.appendChild(hz);
      tr.appendChild(u.el("td", "note-name", t[0] ? HMI.sounds.noteOf(t[0]) : "pause"));
      const ms = u.el("td");
      ms.appendChild(num(t[1], 1, 5000, 1, 64, (v) => this.edit((a) => { a[i][1] = v; return a; })));
      ms.appendChild(u.el("span", "unit", "ms"));
      tr.appendChild(ms);
      const vol = u.el("td");
      if (t[0]) {
        const r = u.el("input", "tone-vol");
        r.type = "range"; r.min = 0; r.max = 100; r.step = 5; r.value = t[2];
        r.addEventListener("change", () => this.edit((a) => { a[i][2] = +r.value; return a; }));
        vol.appendChild(r);
        vol.appendChild(u.el("span", "unit", t[2] + " %"));
      }
      tr.appendChild(vol);
      const gl = u.el("td");
      if (t[0] && tones[i + 1] && tones[i + 1][0]) {
        const c = u.el("input");
        c.type = "checkbox";
        c.checked = !!t[3];
        c.title = "The pitch slides to the next tone during this one";
        c.addEventListener("change", () => { c.blur(); this.edit((a) => { a[i][3] = c.checked ? 1 : 0; return a; }); });
        gl.appendChild(c);
      }
      tr.appendChild(gl);
      const ops = u.el("td", "tone-ops");
      const op = (label, title, fn, off) => { const b = u.button(label, () => this.edit(fn), "tone-op"); b.title = title; b.disabled = !!off; ops.appendChild(b); };
      op("↑", "One up", (a) => { [a[i - 1], a[i]] = [a[i], a[i - 1]]; return a; }, i === 0);
      op("↓", "One down", (a) => { [a[i + 1], a[i]] = [a[i], a[i + 1]]; return a; }, i === tones.length - 1);
      op("⧉", "Copy this tone below it", (a) => { a.splice(i + 1, 0, a[i].slice()); return a; });
      op("×", "Delete", (a) => { a.splice(i, 1); return a; });
      tr.appendChild(ops);
      T.appendChild(tr);
    });
  }

  // The tones over time: the pitch on a log scale from 500 Hz to 8 kHz,
  // every tone a bar as bright as its volume, gliding as a slope; the band of
  // 2–5 kHz lit, the cursor while it plays.
  picture() {
    const cv = this.ui.canvas;
    if (!cv) return;
    const tones = this.tones();
    const W = Math.max(400, Math.min(1100, (this.main.clientWidth || 800) - 4)), H = 160;
    if (cv.width !== W) { cv.width = W; cv.style.width = W + "px"; }
    cv.height = H;
    const ctx = cv.getContext("2d");
    ctx.fillStyle = "#0b0b0d";
    ctx.fillRect(0, 0, W, H);
    const lo = Math.log2(500), hi = Math.log2(8000);
    const y = (hz) => H - 14 - (Math.log2(Math.max(500, Math.min(8000, hz))) - lo) / (hi - lo) * (H - 24);
    const B = HMI.sounds.BEST;
    ctx.fillStyle = "#14202e";
    ctx.fillRect(0, y(B.max), W, y(B.min) - y(B.max));
    ctx.fillStyle = "#6f7f96";
    ctx.font = "10px ui-monospace, monospace";
    for (const hz of [1000, 2000, 3000, 4000, 5000, 8000]) {
      ctx.fillRect(0, Math.round(y(hz)), 4, 1);
      ctx.fillText(hz >= 1000 ? hz / 1000 + " kHz" : hz + " Hz", 6, y(hz) + 3);
    }
    const total = HMI.sounds.duration(tones);
    if (!total) return;
    const scale = (W - 60) / Math.max(total, 50);
    let x = 52;
    tones.forEach((t, i) => {
      const w = Math.max(1, t[1] * scale);
      if (t[0]) {
        const a = 0.25 + 0.75 * t[2] / 100;
        ctx.strokeStyle = "rgba(230,230,230," + a + ")";
        ctx.lineWidth = 3;
        ctx.beginPath();
        ctx.moveTo(x, y(t[0]));
        const next = tones[i + 1];
        ctx.lineTo(x + w, t[3] && next && next[0] ? y(next[0]) : y(t[0]));
        ctx.stroke();
      }
      x += w;
    });
    ctx.fillStyle = "#6f7f96";
    ctx.fillText(total + " ms", W - 52, H - 2);
    if (this.cursor) {
      const p = (performance.now() - this.cursor.start) / this.cursor.ms;
      if (p <= 1) {
        ctx.fillStyle = "#4da3ff";
        ctx.fillRect(52 + p * total * scale, 0, 1, H);
      }
    }
  }

  animate() {
    const step = () => {
      this.picture();
      if (this.cursor && performance.now() - this.cursor.start <= this.cursor.ms) requestAnimationFrame(step);
      else { this.cursor = null; this.picture(); }
    };
    requestAnimationFrame(step);
  }
};
