// How much light an LED of the panel gives for a value on the screen, the way
// the firmware and its library show it (issue #267, E228, led_matrix.md
// "Brightness and Calm Tech"). Plain arithmetic, no DOM, so that the tests
// run it in Node.
//
// The way of a value 0..1 in the frame buffer (matrix.js) to the screen:
// 1. As an 8 bit value 0..255, the format the firmware hands to the library.
// 2. The library's correction for the eye (CIE 1931) rounds it to a code of
//    `depth` bits whose steps are even in light, not in value: big jumps near
//    black, small ones at the top, the darkest values become 0 (black). The
//    same as lit_share() in src/firmware/components/logic/ (matrix_power.h).
// 3. The code lights by binary code modulation: bit plane p lights once or
//    2^(p - transition bit) times per row, each time for the OE window. The
//    global brightness is that window, 1 to 30 OE clocks, so it scales the
//    light after the rounding and costs no codes. At 6 and 8 bits the library
//    reaches its 200 Hz only with a transition bit above 0 and shortens the
//    window of the bit planes below it, rounded to whole clocks: at small
//    windows these planes light too long, too short or not at all.
// 4. The light share of the time, relative to full white at 4 bits and 30
//    clocks, is shown converted to sRGB, so that colors look as on the
//    screen before and only the steps and the dimming show. At the 8 bits of
//    the firmware (E235) full white lights 0.84 of that, on purpose: the
//    shortened bit planes cost that much light.
// Not simulated: the white balance (E228, it corrects the reddish white of
// this panel, a monitor is neutral).
"use strict";

window.HMI = window.HMI || {};

HMI.panelLight = (function () {
  // The timing of the firmware (matrix_power.h): 10 MHz, 32 clocks per row
  // and bit plane, 1/64 scan, at least 200 Hz, 1 clock of latch blanking (E232) at
  // each end of a row.
  const CLOCK_HZ = 10000000;
  const ROW_CLOCKS = 32;
  const ROWS = 64;
  const MIN_REFRESH_HZ = 200;
  const MAX_OE_CLOCKS = 30; // 32 clocks less the latch blanking at both ends (E232)
  const DEPTHS = [4, 6, 8]; // E235: 8 bits; 4 and 6 to compare

  // calculateRefreshRateAndTransitionBit() of the library, in integers.
  function refreshHz(depth, tb) {
    const nsPerLatch = Math.floor((ROW_CLOCKS * Math.floor(1e12 / CLOCK_HZ)) / 1000);
    let nsPerRow = depth * nsPerLatch;
    for (let i = tb + 1; i < depth; i++) nsPerRow += (depth - i) * Math.pow(2, i - tb - 1) * nsPerLatch;
    return Math.floor(1e9 / (nsPerRow * ROWS));
  }

  // The smallest transition bit that reaches 200 Hz, as the library picks it:
  // 0 at 4 bits, 2 at 6 bits, 4 at 8 bits (led_matrix.md).
  function transitionBit(depth) {
    let tb = 0;
    while (refreshHz(depth, tb) < MIN_REFRESH_HZ && tb < depth - 1) tb++;
    return tb;
  }

  // buildBrightnessLUT() of the library, with its float precision.
  function code(value8, depth) {
    const f = Math.fround;
    const max = (1 << depth) - 1;
    const l = f(f(f(value8) / f(255)) * f(100));
    let y;
    if (l <= 8) y = f(l / f(902.3));
    else { const t = f(f(l + f(16)) / f(116)); y = f(f(t * t) * t); }
    const c = Math.floor(f(f(y * f(max)) + f(0.5)));
    return Math.min(c, max);
  }

  // Clocks per row that OE lights bit plane p (setBrightnessOE() of the
  // library: planes below the transition bit get the window / 2^(tb - p),
  // rounded, all others the full window).
  function planeWindow(p, tb, oe) {
    if (p >= tb) return oe;
    const s = tb - p;
    return (oe + (1 << (s - 1))) >> s;
  }

  // How often bit plane p is sent per row: once up to the transition bit,
  // above it 2^(p - tb) times (buildDmaDescriptorLinks()).
  function planeCount(p, tb) { return p <= tb ? 1 : Math.pow(2, p - tb); }

  // Bit planes sent per row, each 32 clocks long.
  function sendsPerRow(depth, tb) {
    let n = depth;
    for (let i = tb + 1; i < depth; i++) n += (depth - i) * Math.pow(2, i - tb - 1);
    return n;
  }

  // The share of the time an LED with this 8 bit value lights, 0..1.
  function duty(value8, depth, oe) {
    const tb = transitionBit(depth);
    const c = code(value8, depth);
    let lit = 0;
    for (let p = 0; p < depth; p++) if (c & (1 << p)) lit += planeCount(p, tb) * planeWindow(p, tb, oe);
    return lit / (sendsPerRow(depth, tb) * ROW_CLOCKS);
  }

  // Linear light 0..1 to an sRGB value 0..1 for the screen.
  function toSrgb(y) {
    y = Math.max(0, Math.min(1, y));
    return y <= 0.0031308 ? 12.92 * y : 1.055 * Math.pow(y, 1 / 2.4) - 0.055;
  }

  const REF = duty(255, 4, MAX_OE_CLOCKS); // full white at 4 bits and 30 clocks = 1

  // The screen value 0..1 for each 8 bit value, for one setting.
  // adapted: the eye adapted to the brightness, full white at this setting
  // is shown as full white, so that the steps of a dim setting can be seen.
  function table(depth, oe, adapted) {
    const ref = adapted ? duty(255, depth, oe) || 1 : REF;
    const t = new Float32Array(256);
    for (let v = 0; v < 256; v++) t[v] = toSrgb(duty(v, depth, oe) / ref);
    return t;
  }

  return { DEPTHS, MAX_OE_CLOCKS, transitionBit, refreshHz, code, planeWindow, duty, toSrgb, table };
})();
