// Plays the tones of a sound in the browser (step 7c): a square wave, like
// the signal that drives the piezo, its loudness by the volume of each tone
// and gliding as a ramp of the pitch. That comes roughly close to the piezo,
// enough to compare variants; the real check stays on the piezo (#211).
//
// Chrome starts sound only after an input on the page: the first key or
// click wakes it (unlock). Until then nothing is played, nothing is queued.
"use strict";

HMI.soundPlayer = (function () {
  let ctx = null;
  let master = null;
  let volume = 0.3;   // of the speakers of the computer, under “Emulator” › “Sound”
  let playing = [];   // oscillators still running, for stop()

  function unlock() {
    try {
      if (!ctx) {
        const AC = window.AudioContext || window.webkitAudioContext;
        if (!AC) return;
        ctx = new AC();
        master = ctx.createGain();
        master.gain.value = volume;
        master.connect(ctx.destination);
      }
      if (ctx.state === "suspended") ctx.resume();
    } catch (e) { ctx = null; }
  }
  window.addEventListener("keydown", unlock, true);
  window.addEventListener("mousedown", unlock, true);

  function setVolume(v) {
    volume = v;
    if (master) master.gain.setTargetAtTime(v, ctx.currentTime, 0.01);
  }

  // Plays tones ([hz, ms, volume, glide]) at once; factor scales the volume
  // (the escalation “quiet”). Returns the duration in ms, 0 if no sound.
  // onEnd is called when it has finished.
  function play(tones, factor = 1, onEnd) {
    if (!ctx || ctx.state !== "running" || !tones || !tones.length) return 0;
    let t = ctx.currentTime + 0.01;
    const start = t;
    const osc = ctx.createOscillator();
    const amp = ctx.createGain();
    osc.type = "square";
    amp.gain.setValueAtTime(0, t);
    osc.connect(amp);
    amp.connect(master);
    // Square waves are loud: 0.25 at full volume keeps them below the clip.
    const level = (v) => 0.25 * factor * v / 100;
    tones.forEach((x, i) => {
      const [hz, ms, vol, glide] = x;
      const d = ms / 1000;
      if (hz > 0) {
        osc.frequency.setValueAtTime(hz, t);
        const next = tones[i + 1];
        if (glide && next && next[0] > 0) osc.frequency.linearRampToValueAtTime(next[0], t + d);
        amp.gain.setValueAtTime(level(vol), t);
      } else {
        amp.gain.setValueAtTime(0, t);
      }
      t += d;
    });
    amp.gain.setValueAtTime(0, t);
    osc.start(start);
    osc.stop(t + 0.02);
    const item = { osc, end: t };
    playing.push(item);
    osc.onended = () => {
      playing = playing.filter((p) => p !== item);
      if (onEnd) onEnd();
    };
    return Math.round((t - start) * 1000);
  }

  function stop() {
    for (const p of playing) { try { p.osc.stop(); } catch (e) { /* already stopped */ } }
    playing = [];
  }

  return {
    unlock, play, stop, setVolume,
    get ready() { return !!ctx && ctx.state === "running"; },
    get volume() { return volume; },
  };
})();
