// Tasks and paths in the left column of the tab “Click-through” (step 6b).
// The logic is in tasks.js, the hooks in prototype_scene.js; this file is
// only the panel:
//   Task      choose a task, “Start” sets up its situation and records what
//             you do, “Play path” lets the tool do it. A line under the
//             matrix shows the counts while it runs and the result at the
//             end, where the eyes are (README, “Layout of the tool”)
//   Paths     the shortest way of every task in every structure, as a table
//             of turns · presses. The fewest inputs of a row are green when
//             one structure needs fewer than the others, a
//             click plays the path on the matrix, the tooltip names each input
//   Protocol  every attempt of yours, newest first, kept in the browser and
//             in “Save as file” (store.js). “Copy as table” for a
//             spreadsheet or the chat
"use strict";

HMI.taskPanel = (function () {
  const u = HMI.ui;
  const T = HMI.tasks;
  let scene = null;
  const ui = {};
  let attempts = [];
  let logged = null;   // the recorder whose end is already in the protocol
  let liveKey = "";

  const structures = () => Object.keys(HMI.structures);
  const pathTotal = (k, id) => { const c = T.pathCounts(T.path(k, id)); return c ? c.total : null; };
  const plural = (n, one, many) => n + " " + (n === 1 ? one : many);

  function mistakesText(e) {
    const m = [];
    if (e.endStops) m.push(plural(e.endStops, "end stop", "end stops"));
    if (e.empty) m.push(plural(e.empty, "empty press", "empty presses"));
    if (e.other) m.push(plural(e.other, "other trigger", "other triggers"));
    return m.join(" · ");
  }

  // ---- building the panel ---------------------------------------------------
  function mount(col, sc) {
    scene = sc;
    attempts = (HMI.store && HMI.store.get("attempts")) || [];

    const sec = u.section("situation_tasks", "Task", true);
    ui.task = sec;
    ui.select = u.select(T.LIST.map((k) => ({ value: k.id, label: k.label })), T.LIST[0].id, () => showSituation());
    sec.body.appendChild(u.field(null, ui.select));
    ui.situation = u.el("p", "note task-situation");
    sec.body.appendChild(ui.situation);
    const row = u.el("div", "btn-row");
    ui.start = u.button("Start", () => {
      if (running(false)) scene.stopTask(); else scene.startTask(ui.select.value, false);
    });
    ui.start.title = "Sets up the situation of the task, then reach the goal with the keys. Turns, presses, seconds and mistakes are recorded";
    ui.play = u.button("Play path", () => {
      if (running(true)) scene.stopPlay(); else scene.startTask(ui.select.value, true);
    });
    ui.play.title = "The tool plays the shortest way in the structure shown";
    row.appendChild(ui.start);
    row.appendChild(ui.play);
    sec.body.appendChild(row);
    ui.live = document.getElementById("task-live");
    if (!ui.live) { ui.live = u.el("div", "task-live"); sec.body.appendChild(ui.live); }
    col.appendChild(sec.el);

    const paths = u.section("situation_paths", "Paths", false);
    ui.paths = paths;
    ui.table = u.el("table", "paths");
    paths.body.appendChild(ui.table);
    paths.body.appendChild(u.el("p", "note", "Shortest way to the goal in each structure, turns · presses, found by the tool. The first input in the dark only wakes (E62). Green: fewer inputs than the other structures. A click plays it on the matrix, the tooltip names every input."));
    col.appendChild(paths.el);
    buildPaths();

    const prot = u.section("situation_protocol", "Protocol", false);
    ui.protocol = prot;
    ui.list = u.el("div", "protocol");
    prot.body.appendChild(ui.list);
    const pr = u.el("div", "btn-row");
    ui.copy = u.button("Copy as table", () => copyTable());
    ui.copy.title = "Every attempt as tab-separated text, for a spreadsheet or the chat";
    pr.appendChild(ui.copy);
    pr.appendChild(u.button("Forget", () => { attempts = []; keep(); renderProtocol(); }));
    prot.body.appendChild(pr);
    ui.copyNote = u.el("p", "note");
    prot.body.appendChild(ui.copyNote);
    col.appendChild(prot.el);
    renderProtocol();
    showSituation();
  }

  function showSituation() {
    const k = T.byId[ui.select.value];
    ui.situation.textContent = k.situation;
  }

  // The fewest inputs, only when exactly one structure has them: a tie marks nothing.
  function bestOf(totals) {
    const v = totals.filter((x) => x !== null);
    const min = Math.min(...v);
    return v.filter((x) => x === min).length === 1 ? min : null;
  }

  // The path table: one row per task, one column per structure, a sum at the end.
  function buildPaths() {
    const t = ui.table;
    t.innerHTML = "";
    const keys = structures();
    const head = u.el("tr");
    head.appendChild(u.el("th", "", "turns · presses"));
    for (const k of keys) { const th = u.el("th", "", k.toUpperCase()); th.title = HMI.structures[k].label; head.appendChild(th); }
    t.appendChild(head);
    const sums = keys.map(() => ({ turns: 0, presses: 0, total: 0 }));
    for (const task of T.LIST) {
      const tr = u.el("tr");
      const name = u.el("td", "path-task", task.label);
      name.title = task.situation;
      tr.appendChild(name);
      const counts = keys.map((k) => T.pathCounts(T.path(k, task.id)));
      const best = bestOf(counts.map((c) => (c ? c.total : null)));
      keys.forEach((k, i) => {
        const c = counts[i];
        const td = u.el("td");
        if (!c) { td.textContent = "none"; td.title = "No way within 24 inputs"; tr.appendChild(td); return; }
        sums[i].turns += c.turns; sums[i].presses += c.presses; sums[i].total += c.total;
        const b = u.el("button", "path-cell" + (c.total === best ? " best" : ""), c.turns + " · " + c.presses);
        b.type = "button";
        b.title = k.toUpperCase() + ", " + c.total + " inputs: " + T.describe(HMI.structures[k], task, T.path(k, task.id)) + "\nClick: play it on the matrix";
        b.addEventListener("click", () => {
          b.blur();
          ui.select.set(task.id);
          showSituation();
          if (scene.variant !== k) scene.setVariant(k);
          scene.startTask(task.id, true);
        });
        td.appendChild(b);
        tr.appendChild(td);
      });
      t.appendChild(tr);
    }
    const foot = u.el("tr", "path-sum");
    foot.appendChild(u.el("td", "", "Sum"));
    const bestSum = bestOf(sums.map((s) => s.total));
    sums.forEach((s) => {
      const td = u.el("td", s.total === bestSum ? "best" : "", s.turns + " · " + s.presses);
      td.title = s.total + " inputs";
      foot.appendChild(td);
    });
    t.appendChild(foot);
    ui.paths.setSummary(keys.map((k, i) => k.toUpperCase() + " " + sums[i].total).join(" · ") + " inputs");
  }

  // ---- while a task runs ------------------------------------------------------
  function running(played) {
    const r = scene && scene.task;
    return !!r && r.state === "running" && !!r.played === played;
  }

  function sync(sc, now) {
    scene = sc;
    if (!ui.live) return;
    const r = sc.task;
    const self = running(false), play = running(true);
    setText(ui.start, self ? "Give up" : "Start");
    setText(ui.play, play ? "Stop" : "Play path");
    ui.start.disabled = play;
    ui.play.disabled = self;
    ui.select.disabled = self || play;

    if (r && r.state !== "running" && logged !== r) {
      logged = r;
      // Given up before the first input: not an attempt.
      if (!r.played && r.turns + r.presses > 0) add(r);
    }
    let text = "", state = "";
    if (r) {
      const label = r.task.label + " · " + r.structure.toUpperCase();
      const counts = T.countText(r.turns, r.presses);
      const m = mistakesText(r);
      const path = pathTotal(r.structure, r.task.id);
      if (r.state === "running" && r.played) {
        text = "Playing the path · " + label + "\n" + counts + (sc.play ? " · " + sc.play.i + " of " + sc.play.seq.length + " inputs" : "");
        state = "play";
      } else if (r.state === "running") {
        text = (r.firstAt === null ? "Your turn, waiting for the first input · " + r.readSeconds(now).toFixed(1) + " s" : "Running · " + counts + " · " + r.seconds(now).toFixed(1) + " s" + (m ? " · " + m : ""))
          + "\n" + label;
        state = "run";
      } else if (r.state === "done") {
        const over = r.turns + r.presses - path;
        text = (r.played ? "Path played ✓ " : "Done ✓ ") + counts + (r.played ? "" : " · " + r.seconds().toFixed(1) + " s")
          + (m ? " · " + m : "") + (r.played || path === null ? "" : " · " + (over > 0 ? "+" + over + " over the path" : "as the path")) + "\n" + label;
        state = "done";
      } else {
        text = (r.played ? "Path stopped" : "Given up") + " · " + counts + "\n" + label;
        state = "off";
      }
    }
    const key = state + text;
    if (key !== liveKey) { liveKey = key; ui.live.textContent = text; ui.live.dataset.state = state; }
    ui.task.setSummary(self ? "running" : play ? "playing" : r && r.state === "done" && !r.played ? "done ✓" : "");
  }

  function setText(el, t) { if (el.textContent !== t) el.textContent = t; }

  // ---- protocol -------------------------------------------------------------
  function changedVariants() {
    const V = HMI.variants;
    return Object.keys(V.values).filter((id) => V.values[id] !== V.defaultOf(id)).map((id) => id + "=" + V.values[id]).join("&");
  }

  function add(r) {
    const d = new Date();
    const pad = (n) => String(n).padStart(2, "0");
    const entry = r.entry({
      date: d.getFullYear() + "-" + pad(d.getMonth() + 1) + "-" + pad(d.getDate()) + " " + pad(d.getHours()) + ":" + pad(d.getMinutes()),
      path: pathTotal(r.structure, r.task.id),
      variants: changedVariants(),
    });
    attempts.unshift(entry);
    if (attempts.length > 200) attempts.pop();
    keep();
    renderProtocol();
  }

  function keep() { if (HMI.store) HMI.store.save({ attempts }); }

  function renderProtocol() {
    ui.list.innerHTML = "";
    if (!attempts.length) ui.list.appendChild(u.el("p", "note", "No attempt yet. Choose a task above and press “Start”."));
    for (const e of attempts) {
      const task = T.byId[e.task];
      const item = u.el("div", "attempt" + (e.state === "done" ? "" : " off"));
      item.appendChild(u.el("div", "attempt-head", e.structure.toUpperCase() + " · " + (task ? task.label : e.task)));
      const over = e.path === null || e.path === undefined ? null : e.turns + e.presses - e.path;
      const parts = [T.countText(e.turns, e.presses), e.seconds.toFixed(1) + " s"];
      const m = mistakesText(e);
      if (m) parts.push(m);
      if (e.state !== "done") parts.push("given up");
      else if (over !== null) parts.push(over > 0 ? "+" + over + " over the path" : "as the path");
      item.appendChild(u.el("div", "attempt-body", parts.join(" · ")));
      item.title = e.date + " · inputs " + (e.inputs || "–") + " · first input after " + e.read + " s" + (e.variants ? "\nvariants: " + e.variants : "");
      ui.list.appendChild(item);
    }
    const done = attempts.filter((e) => e.state === "done").length;
    ui.protocol.setSummary(attempts.length ? plural(attempts.length, "attempt", "attempts") + (done !== attempts.length ? ", " + done + " done" : "") : "");
  }

  const COLUMNS = ["date", "structure", "task", "state", "turns", "presses", "seconds", "read", "endStops", "empty", "other", "path", "inputs", "variants"];
  function table() {
    return [COLUMNS.join("\t")].concat(attempts.map((e) => COLUMNS.map((c) => (e[c] === null || e[c] === undefined ? "" : String(e[c]))).join("\t"))).join("\n");
  }

  function copyTable() {
    const text = table();
    const done = (ok) => { ui.copyNote.textContent = ok ? plural(attempts.length, "line", "lines") + " copied" : "Copying is not allowed here: the table is in the browser console"; };
    try {
      navigator.clipboard.writeText(text).then(() => done(true), () => { console.log(text); done(false); });
    } catch (e) { console.log(text); done(false); }
  }

  return { mount, sync, table, get attempts() { return attempts; } };
})();
