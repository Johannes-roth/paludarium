// The zone grid over the matrix (step 4): a dashed line between the zones and,
// right of the matrix, the name of each zone with the block the template of
// the current page puts there. A zone the page does not fit into is red.
// Drawn in the page over the canvas, not into the LEDs, so the matrix stays
// what the panel would show.
"use strict";

HMI.ZoneOverlay = class {
  constructor(bezel, canvas) {
    this.bezel = bezel;
    this.canvas = canvas;
    this.visible = false;
    this.key = "";
    this.svg = document.createElementNS("http://www.w3.org/2000/svg", "svg");
    this.svg.classList.add("zone-svg");
    this.labels = document.createElement("div");
    this.labels.className = "zone-labels";
    bezel.appendChild(this.svg);
    bezel.appendChild(this.labels);
  }

  // frame: { zones, template, blocks, overflow } from drawView, null hides it
  update(frame) {
    if (!frame) {
      if (this.key !== "none") { this.svg.style.display = this.labels.style.display = "none"; this.bezel.parentNode.classList.remove("with-zones"); this.key = "none"; }
      return;
    }
    const cell = parseFloat(this.canvas.style.width) / HMI.config.WIDTH;
    const key = [this.visible, cell, frame.template, JSON.stringify(frame.zones), JSON.stringify(frame.overflow)].join("|");
    if (key === this.key) return;
    this.key = key;
    this.svg.style.display = this.labels.style.display = this.visible ? "" : "none";
    this.bezel.parentNode.classList.toggle("with-zones", this.visible); // room for the labels
    if (!this.visible) return;

    const W = HMI.config.WIDTH * cell, H = HMI.config.HEIGHT * cell;
    const off = this.canvas.offsetTop; // the padding of the bezel
    this.svg.setAttribute("width", W);
    this.svg.setAttribute("height", H);
    this.svg.style.left = this.canvas.offsetLeft + "px";
    this.svg.style.top = off + "px";
    this.labels.style.top = off + "px";
    this.labels.style.height = H + "px";

    const NAMES = { bar: "status bar", top: "top", middle: "middle", bottom: "bottom", pag: "pagination" };
    let svg = "", html = "";
    for (const name of ["bar", "top", "middle", "bottom", "pag"]) {
      const z = frame.zones[name];
      if (!z.h) continue;
      const over = !!frame.overflow[name];
      const y = z.y * cell, h = z.h * cell;
      svg += '<rect x="1" y="' + (y + 1) + '" width="' + (W - 2) + '" height="' + Math.max(0, h - 2) + '" class="' + (over ? "over" : "") + (z.overlay ? " overlay" : "") + '"/>';
      let block = name === "bar" ? "status bar" : name === "pag" ? "dots" : frame.blocks ? frame.blocks[name] : "";
      if (!frame.blocks && name !== "bar" && name !== "pag") block = "dark";
      html += '<div class="zone-label' + (over ? " over" : "") + '" style="top:' + y + "px;height:" + h + 'px">'
        + "<div><b>" + NAMES[name] + "</b> " + z.h + (z.overlay ? " (on bottom)" : "") + " · " + block
        + (over ? '<div class="zone-why">overflows' + (typeof frame.overflow[name] === "string" ? ": " + frame.overflow[name] : "") + "</div>" : "") + "</div></div>";
    }
    this.svg.innerHTML = svg;
    this.labels.innerHTML = (frame.template ? '<div class="zone-tpl">template “' + frame.template + "”</div>" : "") + html;
  }
};
