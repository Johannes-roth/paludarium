---
type: topic
status: current
description: Check scripts for the translation steps of part C, what each one checks, how to run them and how to read the results.
decisions: [E125, E136, E137, E139]
---
# Check scripts

Scripts that check a translation step of part C (E125) before it is called done. They find what a reader easily misses: a lost number, a changed designator, a dead link, a term that does not match the [glossary](../project/glossary.md), German left over. **They do not check whether a sentence means the same as the original.** That is the job of the review. When to run which script in a translation step and its review is in [translation_steps](../project/translation_steps.md).

All scripts need only Python 3 and git. Run them from the root of the repository, on the branch of the translation, with `main` fetched (`git fetch origin main`).

## All checks at once

```
python3 tools/check_all.py --base origin/main FILE [FILE ...]
```

`FILE` are the translated files. If a file was renamed in the same step, write `NEWPATH=OLDPATH`. The script runs the checks below one after the other and ends with a summary. Copy the summary into the PR. It takes about half a minute, most of it for `build.py`.

## The checks

| Script | Checks | Typical finding |
|---|---|---|
| [`check_lines.py`](check_lines.py) | Line by line against the German original at `--base`: same number of lines, same kind of line (heading level, table cells, list indent), same numbers, dates, designators, `code`, link targets and number of `**` | `599: designators: missing ['GPA2'], new ['GPA3']` |
| [`check_glossary.py`](check_glossary.py) | If the German line has a glossary term, the English line must have its English term. `--forms` lists the short forms that also count ("LED matrix" → "matrix") | `605: “Hauptschalter” → expected “main switch”` |
| [`check_german.py`](check_german.py) | Umlauts and common German words outside `code`, links and quotes. German in quotes is listed as info | `612: …zuerst the servo to stop…` |
| [`check_links.py`](check_links.py) | Every relative link in all Markdown files outside `archive/` (`--archive` includes it), with anchors by GitHub's rules, and the `docs` paths in `layout.json` | `anchor missing: ../software_design/firmware/control.md#…` |
| [`check_netlist.py`](check_netlist.py) | `connections.json` field by field against `--base`: structure, values, numbers and designators in every text. Routes in the drawing may change | `.parts.X2.value: numbers …` |
| [`check_safety_words.py`](check_safety_words.py) | Line by line against the German original: the same number of must, never, only, immediately, at most, at least and negations. Steps without a review read every reported line (E139) | `75: only 2→4` (“erst” translated as “only”) |
| `build.py --check` (in `check_all.py`) | No warnings from the [assembly plan](../hardware_design/assembly_plan/README.md), generated files up to date | |

Shared code is in [`common.py`](common.py).

## For the review

```
python3 tools/side_by_side.py --base origin/main FILE [FILE ...] [--context 2]
```

[`side_by_side.py`](side_by_side.py) prints every changed line with the German original above it, so that a review can read the translation line by line. It checks nothing.

## Reading the results

- **Every finding is either fixed or explained in the PR.** Some findings are correct translations, e.g. a part number that keeps its comma (“MKDS 3/2-5,08”), or a German word with two meanings (“Leitung” is *connection* for a row of the connection table, but *line* in compounds such as “signal line”). Such a finding goes into the PR with the reason. Do not change the scripts to make a finding go away.
- **Info lines** (`(info)`) are not findings, but belong in the PR where the template asks for them: German kept in quotes, changed anchors, changed routes in the drawing.
- `check_glossary.py` gives hints, not proof. A missing hint does not prove the right term: it only means that one of the allowed words appears somewhere in the line.
- Exit code 0 means no findings, 1 findings, 2 wrong use (e.g. a file that does not exist at `--base`).

## Limits

- `check_lines.py` expects a translation line by line, as in part C. For other changes it reports every line that moved.
- `check_netlist.py` compares the keys as they are. Against a ref before C5b, whose keys in `connections.json` are still German, it reports every renamed key.
- `check_german.py` knows only a list of common words. A sentence without umlauts and without these words passes.
- [`project/glossary.md`](../project/glossary.md) is German on purpose and is skipped by `check_german.py`.
