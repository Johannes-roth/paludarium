// Small building blocks of the tool's own interface (not of the matrix):
// segmented switches, on/off switches, sliders with their value, and sections
// that fold in and out and remember it. Plain DOM, no framework (E220).
//
// Every control hands the focus back to the page after a change, so that the
// arrow keys turn the encoder again (input.js). Only a slider keeps the arrow
// keys while it has the focus, as a slider should.
"use strict";

HMI.ui = (function () {
  const STORE = "hmi_prototype_sections";

  function el(tag, cls, text) {
    const e = document.createElement(tag);
    if (cls) e.className = cls;
    if (text !== undefined) e.textContent = text;
    return e;
  }

  // A labeled block: the label above, the control below.
  function field(label, control, hint) {
    const f = el("div", "field");
    if (label) { const l = el("div", "field-label"); l.appendChild(el("span", "field-name", label)); f.appendChild(l); }
    f.appendChild(control);
    if (control.desc) f.appendChild(control.desc);
    if (hint) f.appendChild(el("div", "field-hint", hint));
    return f;
  }

  // Segmented switch: a row of buttons, exactly one is pressed. For a choice
  // of two to four short options, where a select would hide the others.
  // options: [{ value, label, title }]
  // The title of the pressed option is written under the switch (wrap.desc,
  // placed by field), so that the difference between two options can be read
  // without hovering (user, 13.11.2026: “Shared axis” and “Slide”).
  function segmented(options, value, onChange) {
    const wrap = el("div", "seg");
    wrap.desc = el("div", "seg-desc");
    wrap.setAttribute("role", "radiogroup");
    const buttons = options.map((o) => {
      const b = el("button", "", o.label);
      b.type = "button";
      b.dataset.value = o.value;
      if (o.title) b.title = o.title;
      b.setAttribute("role", "radio");
      b.addEventListener("click", () => {
        b.blur();
        if (wrap.value === o.value) return;
        set(o.value);
        onChange(o.value);
      });
      wrap.appendChild(b);
      return b;
    });
    function set(v) {
      wrap.value = v;
      for (const b of buttons) b.setAttribute("aria-checked", String(b.dataset.value === String(v)));
      const o = options.find((x) => String(x.value) === String(v));
      wrap.desc.textContent = o && o.title ? o.title : "";
    }
    wrap.set = set;
    set(value);
    return wrap;
  }

  // On/off switch with its label on the right.
  function toggle(label, checked, onChange) {
    const lab = el("label", "toggle");
    const input = el("input");
    input.type = "checkbox";
    input.checked = checked;
    input.addEventListener("change", () => { input.blur(); onChange(input.checked); });
    lab.appendChild(input);
    lab.appendChild(el("span", "toggle-track"));
    lab.appendChild(el("span", "toggle-label", label));
    lab.set = (v) => { input.checked = v; };
    return lab;
  }

  // Slider with the label on the left and the formatted value on the right.
  function slider(label, { min, max, step = 1, value }, format, onInput) {
    const f = el("div", "field slider");
    const head = el("div", "field-label");
    const name = el("span", "field-name", label);
    const out = el("span", "field-value");
    head.appendChild(name); head.appendChild(out);
    const input = el("input");
    input.type = "range";
    Object.assign(input, { min, max, step, value });
    const show = () => { out.textContent = format(+input.value); };
    input.addEventListener("input", () => { show(); onInput(+input.value); });
    f.appendChild(head); f.appendChild(input);
    f.set = (v) => { input.value = v; show(); };
    f.input = input;
    show();
    return f;
  }

  function button(label, onClick, cls) {
    const b = el("button", "btn" + (cls ? " " + cls : ""), label);
    b.type = "button";
    b.addEventListener("click", () => { b.blur(); onClick(b); });
    return b;
  }

  function select(options, value, onChange) {
    const s = el("select");
    for (const o of options) {
      const opt = el("option", "", o.label);
      opt.value = o.value;
      s.appendChild(opt);
    }
    s.value = value;
    s.addEventListener("change", () => { s.blur(); onChange(s.value); });
    s.set = (v) => { s.value = v; };
    return s;
  }

  // A section that folds in and out: <details> with a summary. The summary
  // can show the current values on the right, so that a closed section still
  // says what is set. Open or closed is remembered per key.
  function section(key, title, open) {
    const d = el("details", "section");
    d.dataset.key = key;
    const s = el("summary");
    s.appendChild(el("span", "section-title", title));
    const sum = el("span", "section-sum");
    s.appendChild(sum);
    d.appendChild(s);
    const body = el("div", "section-body");
    d.appendChild(body);
    d.open = remembered(key, open);
    d.addEventListener("toggle", () => remember(key, d.open));
    s.addEventListener("click", () => setTimeout(() => s.blur(), 0));
    return { el: d, body, setSummary: (t) => { sum.textContent = t; } };
  }

  // Makes existing <details data-key> elements in the page remember their state.
  function persistSections(root) {
    for (const d of root.querySelectorAll("details[data-key]")) {
      d.open = remembered(d.dataset.key, d.open);
      d.addEventListener("toggle", () => remember(d.dataset.key, d.open));
      const s = d.querySelector("summary");
      if (s) s.addEventListener("click", () => setTimeout(() => s.blur(), 0));
    }
  }

  function load() { try { return JSON.parse(localStorage.getItem(STORE) || "{}"); } catch (e) { return {}; } }
  function remembered(key, fallback) { const s = load(); return key in s ? !!s[key] : fallback; }
  function remember(key, open) {
    try { const s = load(); s[key] = open; localStorage.setItem(STORE, JSON.stringify(s)); } catch (e) { /* ignore */ }
  }

  return { el, field, segmented, toggle, slider, button, select, section, persistSections };
})();
