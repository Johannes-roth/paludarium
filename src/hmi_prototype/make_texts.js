// Writes js/interface_texts.js from the table “Interface texts” of the
// glossary, so that the type tester shows every interface text while the
// glossary stays the one place where they are (doc_rules). Run it after the
// table changed:
//   node src/hmi_prototype/make_texts.js
// tests/type_test.js fails while the file is not up to date.
"use strict";

const fs = require("fs");
const path = require("path");

const GLOSSARY = path.join(__dirname, "..", "..", "project", "glossary.md");
const OUT = path.join(__dirname, "js", "interface_texts.js");

// The rows of the table under “## Interface texts”: German, English, Where.
function texts(md) {
  const start = md.indexOf("\n## Interface texts");
  if (start < 0) throw new Error("glossary.md has no section “Interface texts”");
  const end = md.indexOf("\n## ", start + 5);
  const section = md.slice(start, end < 0 ? undefined : end);
  const out = [];
  for (const line of section.split("\n")) {
    if (!line.startsWith("| ") || line.startsWith("| German") || line.startsWith("|---")) continue;
    const cells = line.slice(2, -2).split(" | ");
    if (cells.length < 3) continue;
    const [, english, ...rest] = cells;
    // Links in “Where” become their text.
    const where = rest.join(" | ").replace(/\[([^\]]+)\]\([^)]*\)/g, "$1");
    out.push({
      text: english,
      where,
      rejected: /^Rejected\b/.test(where),
      foreign: /not a text of ours/.test(where),
    });
  }
  return out;
}

function file(list) {
  const lines = [
    "// The interface texts of project/glossary.md, “Interface texts”, for the type",
    "// tester. Written by make_texts.js: do not change it here, change the",
    "// glossary and run node src/hmi_prototype/make_texts.js.",
    "//   rejected  the glossary names it as rejected",
    "//   foreign   not a text of ours, e.g. Apple's own names",
    "\"use strict\";",
    "",
    "HMI.interfaceTexts = [",
  ];
  for (const t of list) lines.push("  " + JSON.stringify(t) + ",");
  lines.push("];", "");
  return lines.join("\n");
}

function build() { return file(texts(fs.readFileSync(GLOSSARY, "utf8"))); }

if (require.main === module) {
  fs.writeFileSync(OUT, build());
  console.log("wrote " + path.relative(process.cwd(), OUT));
}

module.exports = { build, texts, OUT };
