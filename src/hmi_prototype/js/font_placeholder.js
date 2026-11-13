// Placeholder font, 3 × 5 pixels, capitals only (small letters are drawn as
// capitals). 4 pixels per character: 16 characters per row of 64 pixels.
// It stands in until the type tester (step 7) chooses the real font. Like the
// real one it is stored as bitmap data (E220): one string per glyph, five rows
// of three pixels, "#" lit, "." dark, rows separated by "|".
"use strict";

HMI.fontPlaceholder = (function () {
  const src = {
    "A": ".#.|#.#|###|#.#|#.#", "B": "##.|#.#|##.|#.#|##.", "C": ".##|#..|#..|#..|.##",
    "D": "##.|#.#|#.#|#.#|##.", "E": "###|#..|##.|#..|###", "F": "###|#..|##.|#..|#..",
    "G": ".##|#..|#.#|#.#|.##", "H": "#.#|#.#|###|#.#|#.#", "I": "###|.#.|.#.|.#.|###",
    "J": "..#|..#|..#|#.#|.#.", "K": "#.#|#.#|##.|#.#|#.#", "L": "#..|#..|#..|#..|###",
    "M": "#.#|###|###|#.#|#.#", "N": "##.|#.#|#.#|#.#|#.#", "O": ".#.|#.#|#.#|#.#|.#.",
    "P": "##.|#.#|##.|#..|#..", "Q": ".#.|#.#|#.#|##.|.##", "R": "##.|#.#|##.|#.#|#.#",
    "S": ".##|#..|.#.|..#|##.", "T": "###|.#.|.#.|.#.|.#.", "U": "#.#|#.#|#.#|#.#|###",
    "V": "#.#|#.#|#.#|#.#|.#.", "W": "#.#|#.#|###|###|#.#", "X": "#.#|#.#|.#.|#.#|#.#",
    "Y": "#.#|#.#|.#.|.#.|.#.", "Z": "###|..#|.#.|#..|###",
    "0": "###|#.#|#.#|#.#|###", "1": ".#.|##.|.#.|.#.|###", "2": "##.|..#|.#.|#..|###",
    "3": "##.|..#|.#.|..#|##.", "4": "#.#|#.#|###|..#|..#", "5": "###|#..|##.|..#|##.",
    "6": ".##|#..|###|#.#|###", "7": "###|..#|.#.|.#.|.#.", "8": "###|#.#|###|#.#|###",
    "9": "###|#.#|###|..#|##.",
    " ": "...|...|...|...|...", ".": "...|...|...|...|.#.", ",": "...|...|...|.#.|#..",
    ":": "...|.#.|...|.#.|...", "-": "...|...|###|...|...", "+": "...|.#.|###|.#.|...",
    "/": "..#|..#|.#.|#..|#..", "°": ".#.|#.#|.#.|...|...", "?": "##.|..#|.#.|...|.#.",
    "!": ".#.|.#.|.#.|...|.#.", "'": ".#.|.#.|...|...|...", "(": "..#|.#.|.#.|.#.|..#",
    ")": "#..|.#.|.#.|.#.|#..", "%": "#.#|..#|.#.|#..|#.#", "<": "..#|.#.|#..|.#.|..#",
    ">": "#..|.#.|..#|.#.|#..", "‹": "...|..#|.#.|..#|...", "›": "...|#..|.#.|#..|...",
    "˄": "...|.#.|#.#|...|...", "˅": "...|#.#|.#.|...|...",
    "=": "...|###|...|###|...", "·": "...|...|.#.|...|...",
  };
  const unknown = "###|#.#|#.#|#.#|###";
  const glyphs = {};
  for (const ch of Object.keys(src)) glyphs[ch] = src[ch].split("|");
  return {
    width: 3, height: 5, advance: 4,
    glyph(ch) { return glyphs[ch] || glyphs[ch.toUpperCase()] || unknown.split("|"); },
    textWidth(text) { return text.length ? text.length * 4 - 1 : 0; },
    // Draws text with its top left corner at x, y in the color r, g, b.
    draw(m, text, x, y, r, g, b) {
      for (const ch of text) {
        const rows = this.glyph(ch);
        for (let dy = 0; dy < 5; dy++) for (let dx = 0; dx < 3; dx++) {
          if (rows[dy][dx] === "#") m.set(x + dx, y + dy, r, g, b);
        }
        x += 4;
      }
    },
    // Breaks text into lines of at most `max` characters at spaces.
    wrap(text, max) {
      const lines = [];
      let line = "";
      for (const word of text.split(" ")) {
        if (!line) line = word;
        else if ((line + " " + word).length <= max) line += " " + word;
        else { lines.push(line); line = word; }
      }
      if (line) lines.push(line);
      return lines;
    },
  };
})();
