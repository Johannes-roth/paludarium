// The connection to the piezo test on the breadboard (#457) over Web Serial:
// sends command lines to the sketch src/breadboard/piezo_test and passes its
// answers on. Web Serial is in Chrome and Edge, not in Safari or Firefox; the
// lines themselves come from sounds.js (serialLines), so that they can be
// tested without a browser.
"use strict";

HMI.deviceSerial = (function () {
  let port = null;
  let writer = null;
  let reader = null;
  const listeners = [];
  const say = (text) => { for (const f of listeners) f(text); };

  const supported = () => typeof navigator !== "undefined" && !!navigator.serial;

  // Asks the browser for the port (it shows its own list) and opens it.
  async function connect() {
    if (!supported()) throw new Error("this browser has no Web Serial: use Chrome, or “Copy as Serial line”");
    if (port) return;
    const p = await navigator.serial.requestPort();
    await p.open({ baudRate: 115200 });
    port = p;
    writer = port.writable.getWriter();
    readLoop();
    port.addEventListener("disconnect", () => { cleanup(); say("disconnected"); });
  }

  // The answers of the sketch, line by line.
  async function readLoop() {
    const dec = new TextDecoder();
    let buf = "";
    try {
      reader = port.readable.getReader();
      for (;;) {
        const { value, done } = await reader.read();
        if (done) break;
        buf += dec.decode(value, { stream: true });
        let k;
        while ((k = buf.indexOf("\n")) >= 0) {
          const line = buf.slice(0, k).trim();
          buf = buf.slice(k + 1);
          if (line) say(line);
        }
      }
    } catch (e) { /* closed */ }
    finally { try { reader && reader.releaseLock(); } catch (e) { /* ignore */ } reader = null; }
  }

  async function send(lines) {
    if (!writer) throw new Error("not connected");
    const enc = new TextEncoder();
    for (const l of lines) await writer.write(enc.encode(l + "\n"));
  }

  function cleanup() {
    try { writer && writer.releaseLock(); } catch (e) { /* ignore */ }
    writer = null;
    port = null;
  }

  async function disconnect() {
    if (!port) return;
    const p = port;
    try { if (reader) await reader.cancel(); } catch (e) { /* ignore */ }
    cleanup();
    try { await p.close(); } catch (e) { /* ignore */ }
  }

  return {
    supported, connect, disconnect, send,
    get connected() { return !!port; },
    onLine: (f) => listeners.push(f),
  };
})();
