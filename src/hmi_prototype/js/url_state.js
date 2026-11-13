// What the tool shows is kept in the address after the “#”, e.g.
// index.html#tab=map. A link or a second window then opens exactly the same
// view. Only the parts that differ from the default are written.
"use strict";

HMI.urlState = {
  get(key) {
    return new URLSearchParams(location.hash.slice(1)).get(key);
  },

  // Sets one key, or removes it when the value is the default (null).
  set(key, value) {
    const p = new URLSearchParams(location.hash.slice(1));
    if (value === null || value === undefined || value === "") p.delete(key);
    else p.set(key, value);
    const hash = p.toString();
    // replaceState: switching does not fill the browser history.
    try { history.replaceState(null, "", "#" + hash); }
    catch (e) { location.hash = hash; } // some browsers refuse it for files opened by double-click
  },
};
