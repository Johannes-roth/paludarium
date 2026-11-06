---
type: topic
status: current
description: "Procedure for Claude in every translation step of part C and in the review afterwards: rules, checks, content of the PR, condition for “done”."
decisions: [E125, E136, E137, E138]
---
# Translation steps in part C

This file is for Claude. The user starts a step of part C in the [project_plan](project_plan.md#part-c-translation-into-english-e125) with a line from [working_with_claude](working_with_claude.md#templates-for-part-c-translation), e.g. “Übersetzungsschritt C2b” or “Review C2b”. This file says what Claude then does (E137). In the following, “the step” is the step that the user names.

## For both

- Clone the repo in the sandbox, read `CLAUDE.md`, fetch `main`.
- Never write the token into files, commits or PR texts, and do not repeat it in the chat.
- Talk to GitHub via the REST API. GraphQL is blocked in the sessions, so `gh pr …` commands often do not work, `gh api repos/…` does.
- Read:
  - in [decisions](decisions.md) E125, E136, E137 and E138
  - the [glossary](glossary.md) completely
  - the step in the [project_plan](project_plan.md#part-c-translation-into-english-e125), with the list of its files and the notes on it
  - [`tools/README.md`](../tools/README.md)
  - `hardware_design/CLAUDE.md`, if the step has files there

## Translation step

### 1. Prepare

- **Precondition:** The steps before this one in the project_plan are merged, as are PRs with decisions that the step needs, and no PR for another step of part C is open. If not, ask first.
- Also read:
  - in [doc_rules](doc_rules.md) rule 2 and “Frontmatter”
  - in [open_questions](open_questions.md) under “Review” the findings for the step
- Branch `claude/<step>-<short-description>`, e.g. `claude/c2b-ux-industrial`, never directly on `main`.
- Open a draft PR early:
  - Title: `[Claude] Umbau <Schritt>: …`
  - Description: checklist of the work steps, at the top “Weiter mit Schritt N”
- Push every work step as its own commit right away and tick it off in the PR.

### 2. Scope

Only the files that the project_plan names for the step. In other files only:
- links and references to sections whose heading changes
- quotes from the translated files that now read in English there (in C2c “Boot-Schleifen erkennen” in the failure analysis)
- links to a file that the step renames (see below)
- what the project_plan explicitly names for the step

Do not:
- change anything in the content, shorten, add or improve
- translate other files or touch the archive
- change identifiers, net names or keys (C5)
- change file names. Exception: If a file name no longer fits the English term from the glossary (in C2b `refill_tanks.md` for “reservoir”), ask in the PR. If the user says yes: `git mv` as its own commit, update all links in the repo (in old entries of `log.md` only the link target), give `NEWPATH=OLDPATH` to `check_all.py`
- change more in decisions than references to changed section names
- change the check scripts to make a finding go away
- **open new findings in open_questions** (exception to rule 8 in [doc_rules](doc_rules.md)): What you notice while translating, fix in the step if it is small and fits the scope, otherwise only name it in the PR under “Funde”. Work off the existing findings for the step and delete them, the list does not get longer

If a file seems too difficult for the step (many safety statements, unclear passages), say so in the chat before you carry on.

### 3. Rules for the translation

- **Line by line:** Every German line becomes exactly one English line. Headings stay headings, tables keep the number of cells, lists stay lists, bold stays bold.
- **Only the terms from the glossary,** for a German term always the same English one. If a technical term is missing: add it to the glossary (own commit) and name it in the PR. This also applies to a word choice from “Nicht wörtlich übersetzt” that comes back in other files (in C2b “Taste” → “physical button”): It belongs in the glossary, not only in the PR. If a term in the glossary seems wrong or ambiguous: do not change it silently, ask in the PR.
- **“Leitung” has three translations** (glossary): A row of the connection table is *connection*, also in “Leitungen und Werte in der [Verbindungstabelle]”. A cable or wire is *wiring* or *wire*, e.g. “Leitungen für mindestens 7 A”. Compounds keep the usual English: *signal line*, *address line*, *positive line*. In C2e “Wiring in the connection table” was there twice at first.
- **Parts from a manufacturer** (e.g. the parts of the Terra 30): names as in the manufacturer's English manual, if there is one (decided like this by the user in C2b, e.g. “cascade spillway”, “flow rate controller”). The manual is not in the repo (E129), the link is under “Sources”. If it cannot be found, name the choice in the PR.
- **Spelling:** American English, decimal point. Dates in the text DD.MM.YYYY, `updated` and headings in `log.md` YYYY-MM-DD (E136). Currency sign before the number (€99, $25), the number stays.
- **Stay unchanged:**
  - numbers and units
  - designators (R12, GPIO15, X5)
  - E and V numbers
  - net names and everything in `backticks`, except the source tags at the end of a statement (`[Hersteller]`, `[gemessen]` etc.): They are translated, the words are in the [glossary](glossary.md#source-tags). `check_lines.py` reports them as finding “code”, that goes into the PR
  - link targets
  - part numbers from manufacturers, also with a comma (e.g. “MKDS 3/2-5,08”)
  - labels on the sockets (E80), they only change in C5
- **Interface texts** (buttons, menus, messages on the matrix and in the web app, names in Apple Home, mostly in quotation marks): translate them, the interface is English (E138). List each one in the PR under “Texte der Oberfläche”: German, English, number of characters. Then search for every label in the whole repo (except `archive/`), also without quotation marks (in C2c “Erledigt” was missing from a list “(Gesehen, Erledigt, …)”). Every label goes into the glossary (like “freigeben” → “Re-enable”). Name places in files that are still German only in the PR, no finding in open_questions: The step in which the file comes up finds the label in the glossary. Not meant are names of sections of other files (references).
- **Frontmatter:** The `description` is translated too, the values of `type` and `status` are English since C2a and stay as they are (E136).
- **Keep safety statements exactly as strong as in the original:** muss (must), nie (never), nur (only), sofort (immediately), höchstens (at most), mindestens (at least), erst wenn (only when). Do not change:
  - negations, conditions, sequences, limits
  - directions: weiter (further), zurück (back), über (above), unter (below), steigt (rises), fällt (falls) (in C2b “weiter” was missing once: “entfernt sich weiter” became “moves away”)
  - interruptions: aussetzen (to pause), Pause (pause), durchgehend (continuously) (in C2c “setzt nie aus” first became “never stops”, which allows short pauses, correct is “never pauses”)
  - High/Low, an/aus (on/off), offen/zu (open/closed)
  - safe states

  Weaken nothing, tighten nothing.
- **Ambiguous words** are translated by their meaning and named one by one in the PR. Example from C1: “gesperrt” meant “not enabled” there, not “locked out”.
- **Errors in the original** are translated literally, not corrected. Name them in the PR under “Funde”, not in open_questions.
- **If a heading changes:** update all links with this anchor in the whole repo, as well as references in words. Search for these also without quotation marks: every old section name in lines with a link to the file (in C2d “Siehe Pin-Bilanz in [overview]” and “im Strombedarf ([power_supply])” were missing at first). Also search for short, general names such as “Elektrik” or “Plan”, they are easily missed (in C2e “Elektrik” in the project_plan was missing at first). In files that are still German, the sentence stays German, only the section name becomes English. The same applies to quotes of the old wording (see 2. Scope).
- **References to sections of files that are still German:** The section name stays German and is in English quotation marks, e.g. “Alarmseite” (as in C2b and C2c). Name them in the PR under “Deutsch gelassen”.
- **Diagrams** (text in code blocks): After translating, check that brackets, arrows and labels are still under what they point to. `check_lines.py` only checks the number of lines.
- **If a script reads text from the file** (e.g. `build.py` the table “Hardware” in the project_plan): translate it so that the script still finds it.

### 4. Commits

- in English
- pure translation separate from everything else (glossary, links, findings, plan)
- enter every commit that only translates in `.git-blame-ignore-revs`

### 5. Check before you report “done”

```
python3 tools/check_all.py --base origin/main <all files of the step>
```

Every finding is fixed or explained in the PR with a reason. The summary of the script goes into the PR.

Does the PR show the same state as the branch? `gh api repos/Johannes-roth/paludarium/pulls/<N> --jq .head.sha` must be equal to `git rev-parse origin/<branch>`. In C2d the PR stayed on the second-to-last commit after server errors during pushing. If not equal: close the PR and open it again.

### 6. Wrap-up

- delete done findings in open_questions
- delete the step in the project_plan and enter it under “Done”, also in the row “Restructuring of the repo” of the table in “Path to the order”
- one English sentence in `log.md` (E136)
- PR description in German, with these sections:
  - “Gelöscht und wo der Inhalt steht” (rule 2 in doc_rules)
  - “Nicht wörtlich übersetzt”: place, original, translation, reason
  - “Deutsch gelassen”: references and labels on the sockets
  - “Texte der Oberfläche”
  - “Neue Begriffe im Glossar”
  - “Funde”
  - “Ergebnis der Prüfung”
  - “Nicht geprüft”
- The PR stays a draft. It is merged after the review.

### The step is done when

- every file that the project_plan names for the step is translated
- `tools/check_all.py` has run for these files and every finding is fixed or explained in the PR
- the PR description has all sections from 6.
- project_plan, open_questions, `log.md` and `.git-blame-ignore-revs` are updated, without new findings in open_questions
- the PR shows the same state as the branch

At the end in the chat: what the user should look at especially in the diff, with the passages in German and English.

## Review

Always in a fresh chat, without prior knowledge. You do not know the PR and do not have to like it: Look for errors. Change nothing, push nothing, merge nothing until the user asks for it.

### 1. Prepare

- Find the open PR whose title names the step (`gh api repos/Johannes-roth/paludarium/pulls`). If there is none or there are several: ask.
- Check out the branch of the PR. Does the PR show the same state as the branch (see 5. Check)? If not, that is a finding a).
- Also read:
  - the section “Translation step” above: Those were the rules for the PR
  - the PR description
- Read the step in the project_plan on `main`, not on the branch, because it is already deleted there.

### 2. Repeat the checks yourself, do not trust the results in the PR

- `python3 tools/check_all.py --base origin/main <files of the step>`
- Is every finding fixed or explained in the PR, and is the explanation right?
- **Scope:** `git diff --stat origin/main...HEAD`. Has something changed outside the step that the rules above do not allow?
- Does a commit from `.git-blame-ignore-revs` contain more than translation?

### 3. Read every changed line, German against English

```
python3 tools/side_by_side.py --base origin/main <files of the step> --context 1
```

Pay special attention to:
- **Safety statements:**
  - muss/nie/nur/sofort/erst wenn (must/never/only/immediately/only when)
  - negations, conditions, sequences, limits, directions
  - High/Low, an/aus (on/off), offen/zu (open/closed), safe states
- **Terms:** exactly the one from the glossary, the same everywhere, no false friends. For example, “eventuell” is not “eventually”, “Netzteil” is “power supply”, “Versorgung” is “supply”.
- sentences that sound good but say something different from the original
- **Omissions:** half-sentences, brackets, examples, restrictions
- German left over and interface texts
- **References** to sections of other files: Do name and anchor match?
- **Diagrams:** Are brackets, arrows and labels as in the original?

### 4. Check the lists in the PR

- **“Nicht wörtlich übersetzt”:** Is every deviation justified correctly?
- **“Texte der Oberfläche”:** Is a text missing? Does the finding name all places in files that are still German? Is every label short enough for the matrix (about 10–12 characters per line, [device_use](../ux_design/device_use.md))?
- **Findings:** Is every finding right? Has no new finding been added in open_questions?
- **Glossary:** Are new terms unambiguous, and do they not clash with existing ones? Is every word choice that comes back in the glossary?

### 5. Result in the chat, in German

- Verdict: merge yes or no
- a table: every condition from “The step is done when” and the result
- every finding with file, line, German, English, why it is wrong and a suggestion. Sorted by:
  - a) must be fixed before the merge
  - b) should be fixed
  - c) can stay (only name it, no finding in open_questions)
- what you could not check
- whether this file should say something more clearly, so that the error does not happen again in the next step

If the user then says “einarbeiten”, you work the findings into the PR:
- on the branch of the PR
- all findings a) to c), as far as they fit the scope. Enter nothing in open_questions
- run `tools/check_all.py` again
- extend the PR description with “Nach dem Review ergänzt”

Remind the user how to merge: “Create a merge commit”, not “Squash”, otherwise the hashes in `.git-blame-ignore-revs` do not match.
