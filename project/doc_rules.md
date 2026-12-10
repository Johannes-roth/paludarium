---
type: topic
status: current
description: Rules for the documentation with the three kinds of content, general rules, frontmatter, the overview without index.md, requirement files and where values live, change log, what applies to a pure code PR and the checklist for the documentation review.
decisions: [E47, E127, E128, E129, E132, E133, E134, E136, E188, E190, E227]
---
# Rules for the documentation

The concept grows organically over many conversations. So that it stays clear and nobody (not even Claude) has to read everything every time, these rules apply (E47, E127).

## Three kinds of content

| Kind | Where | What belongs there |
|---|---|---|
| **Current state** | Topic files in the areas (`project/`, `hardware_design/`, `software_design/`, `ux_design/`, `industrial_design/`, E128, E133), open questions in [open_questions](open_questions.md), tasks as GitHub issues (E134) | What is being built and how it works, as it applies today. No sentences like “before X, changed on …”: How it came about is in [decisions](decisions.md), in the [change log](log.md) and in the git history |
| **Decisions** | only [decisions](decisions.md) | E numbers for decisions, V numbers for rejected ones, each with a reason. A replaced or changed decision, also a V entry, stays and gets at the beginning in bold “Replaced by E….” or “Changed by E…:”, followed in a few words by what applies now. The newer one names the older one (“Changes E…” or “Changes V…”). If a V entry has a chosen alternative, it names it at the end with “Instead E…”. **decisions is not an archive:** The decisions are needed when coding |
| **Archive** | only [`archive/`](../archive/) | Completed material that is only useful as a derivation: completed reviews, models, market overviews, one-off calculations, outdated concepts |

**The following also applies to the archive:**
- **Only read it when someone explicitly asks for it.** The archive is not a source for the current state. If it contradicts a topic file or [decisions](decisions.md), those apply.
- Archived files are no longer maintained, only links are repaired. They stay German (E125), except the values of `type` and `status` in the frontmatter (E136).
- Where something in the current state moves to the archive, one sentence with a link to the archive stays there.
- Open questions from an archived file are already in [open_questions](open_questions.md) beforehand.
- Whoever archives, moves: The file keeps its name and gets `status: archive` (see “Frontmatter”). Every moved passage is named in the PR.

## General rules

1. **Every piece of information has exactly one place.** Other files link there instead of repeating it.
2. **Open questions are only in [open_questions](open_questions.md)**, topic files link there. open_questions keeps what ends with a decision (E or V number). **Tasks are [GitHub issues](https://github.com/Johannes-roth/paludarium/issues)** (E134): what ends with “done” (a test, a measurement, a check, code), with a label for the area, a label for the kind where one fits (`breadboard-test` for what the user does at the hardware, `safety` for code that switches loads) and the milestone of its priority or stage from the [project plan](project_plan.md), or the later milestone its [kickoff](working_with_claude.md#start-of-a-milestone-kickoff) moved it to. Milestones may run in parallel, technical dependencies go into the issue as “blocked by”. A new test at the hardware follows the issue template “Hardware test” (setup, expectation, decision after the result, the file of the topic), the tests moved in D3a keep their shorter form. How the firmware must behave is tested by the criteria of the requirements, not in an issue of its own. The user writes the result of a test or a checklist as a comment on the issue, because a comment is the simplest way, also on the phone. A checklist of a part (when unpacking, when opening, on the module) is one issue, the file of the part keeps the results and links the issue. Topic files and decisions that wait for a task link its issue. **The knowledge stays in the files:** the result of an issue goes into the file of the topic before the issue is closed. If the result calls for a decision or a limit, it is made before the issue is closed (a limit by the user, E159) or goes to open_questions as an item. A PR closes its issue with “Closes #…”. **Done items are deleted in open_questions immediately**, as soon as their content is in its place: in [decisions](decisions.md), in the topic file or in the [change log](log.md), also partial steps and findings of a step that is still running (E132). Whoever deletes names in the PR for each item where its content is.
3. **Decisions are in [decisions](decisions.md)** with an E number, rejections with a V number and a reason. Topic files describe the current state and name the numbers. **Rules for the way of working** (Git, documentation, chats, models, reviews) get no E number (E190): the rule is in one place, in a `CLAUDE.md`, here or in [working_with_claude](working_with_claude.md), and its reason is one sentence here or in working_with_claude, not in a `CLAUDE.md`, so that the file read in every session stays short. What sets the behavior of the device or who decides about it stays in decisions (E159). Older rules for the way of working keep their E rows.
4. **Outdated material is deleted, moved to the archive or clearly marked as “rejected”**, not left standing. What explains nothing any more is deleted (it stays in the git history). What is still useful as a derivation goes to the archive. The reason is in [decisions](decisions.md).
5. **If a topic file gets too long or a topic gets big**, it gets its own file in the matching area, with an English name without a number in snake_case (lowercase, words joined with an underscore, e.g. `order_list.md`, E128), and frontmatter with a `description` (see “Frontmatter”).
6. **Every change to the documentation and the hardware documents** gets an entry in the [change log](log.md), a change only to code in `src/` gets none (see “Change log”). Git shows when a file changed (`git log -1 -- <file>`). Only the [connection table](../hardware_design/connection_table.md) has a date in the frontmatter (`updated`), because `build.py` writes it into the assembly plan as the “as of” date (E132). Long status lines at the top of the files no longer exist.
7. **Technical terms** are explained briefly the first time they appear in a file. The [glossary](glossary.md) collects the most important terms for looking up (from part C on German–English, E125), but does not replace the explanation in the file.
8. **Findings** that violate these rules or are outdated, noticed while working: **unambiguous** ones (only one right solution, nobody has to decide, e.g. a dead link, a term that does not match the glossary, a value that contradicts the connection table) are fixed in the same PR, as a commit of their own, and named in the PR under “Funde”. The content of a decision in [decisions](decisions.md) is never changed on the side. **All others** go to [open_questions](open_questions.md), “Review”, under “Findings for the documentation review”, with the step that works them off or “at the next documentation review”. No finding stays only in the PR or in the chat, they are lost after the merge (E188). Reports of completed reviews are in the [archive](../archive/). **In the code:** in `src/firmware/` and `src/watchdog/` nothing is fixed on the side, a finding there becomes an issue, so that the review sees one function (E126, E227). A finding in the concept that is noticed in a [pure code PR](#pure-code-prs) goes into a PR of its own or to open_questions, so that the code PR stays one that Claude may merge.
9. **Material from outside** (manuals, datasheets, photos) is not in the repo. The file that uses it names it in the section “Sources” with a link and records the values we rely on (E129).

## Conventions

The conventions follow the model of the **Open Knowledge Format** (OKF, version 0.2, an open format from Google Cloud that stores knowledge as a folder of Markdown files that humans and AI read alike). Two ideas are adopted: frontmatter and `log.md`. OKF is not formally introduced (V79), the repo does without an `index.md` per folder (E132).

### Frontmatter

The **frontmatter** is a short block at the very top of the file, between two lines `---`, in **YAML** (a simple notation “key: value”). GitHub shows it as a small table above the text. With it Claude can find and classify files without reading them completely.

**Where:** in every Markdown file in the areas and in `archive/`. Excluded are the change log `project/log.md`, all `CLAUDE.md` and the README in the root folder. The files in `.claude/` have the frontmatter that Claude Code reads there instead (`paths` in a rule, `name`, `description`, `tools`, `model` and `effort` in a subagent).

| Field | Required | Allowed values | Meaning |
|---|---|---|---|
| `type` | yes | `overview`, `topic`, `decisions`, `open-questions`, `requirements`, `research`, `review` | Kind of file, see below |
| `status` | yes | `current`, `archive` | `archive` exactly when the file is in `archive/` |
| `description` | yes | one sentence | What is in the file, so that one can decide without opening it whether one needs it (see “Overview without `index.md`”). If the sentence contains a colon, it is in quotation marks |
| `updated` | only in the [connection table](../hardware_design/connection_table.md) | date as YYYY-MM-DD | Last change to the content of the table, `build.py` shows it as the “as of” date in the assembly plan. Pure link or typo corrections do not count. Other files have no `updated`, their date is shown by Git (E132) |
| `decisions` | no | list of E numbers, e.g. `[E43, E45]` | The E numbers that the file mainly describes or implements, at most about ten. Not every mention. In [decisions](decisions.md) the field is omitted |

The values of `type`:
- `overview`: introduction and overview, e.g. [overview](overview.md) and [glossary](glossary.md).
- `topic`: current state of a topic, e.g. [project_plan](project_plan.md), [working_with_claude](working_with_claude.md), this file, connection table, failure analysis, order list and the other topic files in the areas.
- `decisions`: only [decisions](decisions.md).
- `open-questions`: only [open_questions](open_questions.md).
- `requirements`: requirements for a component, in [`software_design/requirements/`](../software_design/requirements/) (see “Requirements” below).
- `research`: market overviews, models, derivations, mostly in the archive.
- `review`: procedure and reports of reviews, e.g. [review](review.md) (procedure) and its report in the archive.

The keys are English as in OKF. New fields or values only with an entry in [decisions](decisions.md). No `title` (it is in the heading, rule 1) and no `tags`.

Example of a topic file, `hardware_design/watchdog_main_switch.md` (the real values are in [watchdog_main_switch](../hardware_design/watchdog_main_switch.md)):

```yaml
---
type: topic
status: current
description: Safety cut-off with main switch (high side) and external watchdog (ATtiny85), who switches off when and what happens after a restart.
decisions: [E43, E45, E74, E75, E101, E111, E112]
---
# Watchdog and main switch
```

A second example is at the very top of this file.

### Overview without `index.md`

There is no `index.md` per folder (E132). What is in a file is shown by its `description` in the frontmatter. The [README](../README.md) is the map for humans: It names every area with one sentence and the entry files. Claude gets the overview of a folder with one command, e.g. `grep -r '^description:' hardware_design/`, and then opens only what is needed. Whoever creates, renames or moves an area adjusts the README in the same PR.

### Requirements

What the code must do is in **requirement files**, one per component, in [`software_design/requirements/`](../software_design/requirements/): `firmware.md`, `watchdog.md`, `backend.md`, `web_app.md` and `apple_home.md`, each with `type: requirements`. They mirror the folders in `src/` (E133). Every requirement is one row of a table:

| Column | Content |
|---|---|
| ID | Prefix of the file (`FW`, `WD`, `BE`, `WA`, `AH`), a letter for the section where the file has sections, and a number, e.g. `FW-S07`. An ID is never renumbered and never reused, also not after its requirement is deleted. The cell starts with an anchor (`<a id="fw-s07"></a>`), so that other files can link to the row |
| Requirement | One sentence with “must” and the values it needs |
| Decision | The E numbers it rests on. Where there is none, where it comes from: the row of the connection table, the measure or row of the failure analysis, or the topic file |
| Counts as met when … | A checkable criterion: a unit test on the computer, a check of the configuration, a test on the breadboard or at the tank |
| Stage | From when the code must meet it, after the [project_plan](project_plan.md): `SW 1`–`SW 5` for the software priorities, `HW 1`–`HW 6` for the hardware priorities (from the first code that drives these parts), `Stage 2`–`Stage 4` for the temperature stage plan |

**The requirement is the one place of its rule and its values** (limits, times, amounts, rule 1). The code names the ID at every constant and every check, e.g. `// FW-S07`, so that concept, code and test meet at one ID. Topic files explain how and why and link to the ID instead of repeating the rule or its values. A long procedure or table (e.g. the five steps of the self-test) stays in its topic file, and the requirement links to it. [decisions](decisions.md) keeps the values as they were decided, pins stay in the [connection table](../hardware_design/connection_table.md). Reason: a value written in the concept and once more as a constant in the code drifts apart unnoticed.

### Change log (`log.md`)

There is **one** `log.md` for the whole documentation and the hardware documents, in `project/`: [`log.md`](log.md). It replaces the long status lines. One per folder would be duplicated, because most changes touch several folders (V80). It is in `project/` and not in the root folder, so that the root folder shows only the areas, `src/`, the archive and the README (user, 20.11.2026).

**Split between log.md and Git** (E190):

| What the PR changes | Where its history is |
|---|---|
| Only documentation or hardware documents | an entry in `log.md` |
| Only code in `src/` | no entry: the commits and the PR description, `git log -- src/`. A decision within the concept is named in the PR description |
| Code and the concept (e.g. a value in a topic file, a new E number) | an entry in `log.md` for the change to the concept |

`src/` has no log of its own. For code Git is the usual log, and `log.md` would only repeat it.

Format of an entry:
- The date is the heading (`## YYYY-MM-DD`), newest on top, also within a day.
- One item per PR, changes without a PR get one item each.
- The item begins with a bold word: **New**, **Changed**, **Decided**, **Archived** or **Deleted**. For several kinds the most important one. Entries are English from restructuring C1 on, older ones stay German and begin with **Neu**, **Geändert**, **Entschieden**, **Archiviert** or **Gelöscht** (E136).
- Then in brackets the PR number, then **one sentence of at most about 40 words** on what changed, with the most important files as links (relative to the root folder) and the E and V numbers (E132, E190). Details are in the PR.
- Entries are not rewritten later, only PR numbers and links are added.

Pattern (placeholders in angle brackets):

```markdown
## <YYYY-MM-DD>

- **Decided** (PR #<number>): <what it is about> (E<number>) in [decisions](project/decisions.md), consequences in [power_supply](hardware_design/power_supply.md), open points in [open_questions](project/open_questions.md).
- **Changed** (PR #<number>): …
```

## Pure code PRs

A PR that changes only files in `src/`, but no `CLAUDE.md` there and not `src/firmware/sdkconfig.defaults`: `src/CLAUDE.md` holds the rules for the merge, and a safety requirement rests on the settings of the firmware (FW-S09). Claude merges it itself after the review (E227), so it must stay pure: as soon as it changes one of these files or a file outside `src/`, the user merges it. Of the rules above only these apply to it:

- **Requirement IDs** at every constant, every check and in the name of every test (“Requirements”).
- **The README of the folder** says how the code is laid out and what it does so far, with its frontmatter. Commands are only in [`src/CLAUDE.md`](../src/CLAUDE.md) (rule 1).
- **Findings** by rule 8, “In the code”.
- **The PR description,** in German, is the history together with the commits (E190): what changed and why, the decisions Claude made within the concept, what the review found and what was done about it, and what the user should see at the hardware or in the browser.

It gets no entry in `log.md` and names nothing that “goes”: Git shows deleted code. A decision that sets the behavior of the device still gets an E number (E159), and with it the PR is no longer pure.

## Checklist for the documentation review

The documentation review checks whether the rules above are followed. The checklist grows with it: If a new kind of error is noticed, it is added here.

- [ ] **Contradictions:** Do two files say something different on the same topic?
- [ ] **Outdated material:** Are there statements that have been overtaken by later decisions? (“still to be chosen” for parts that are chosen, purchase notes after the purchase, calculations with old assumptions, time references such as “after arrival”, “phase 1” or “after the move” once that point is reached)
- [ ] **Duplicates:** Is the same information in several places instead of linking? (e.g. the reason of a V entry once more in the topic file, the same measuring points in several files, the data of a device also in the file of the tank)
- [ ] **Open questions and tasks outside their place:** Every open question belongs in [open_questions](open_questions.md), every task in an issue (rule 2), other files link there.
- [ ] **Done items in open_questions:** Is anything done still there, e.g. ticked off, struck through, already bought or decided (rule 2)?
- [ ] **Decisions without an entry in [decisions](decisions.md):** Every decision has an E number, every rejection a V number, also rules in a `CLAUDE.md` or a topic file that set the behavior of the device or who decides (e.g. rules for orders). A rule for the way of working has its reason next to it in this file or in [working_with_claude](working_with_claude.md) instead (rule 3). Replaced decisions are marked as such, in both directions: “Changed by E…” or “Replaced by E…” at the older one, “Changes E…” at the newer one (form above under “Three kinds of content”).
- [ ] **Dead references:** Do all links and numbers (E, V, files) point to something that exists and fits?
- [ ] **References in words:** Is there the section or item that a reference names (e.g. the section “ATO” in [open_questions](open_questions.md) or “see above”), and does it say what the reference promises? A link script only checks targets and anchors.
- [ ] **After splitting, moving or deleting:** Do the heading and introduction still fit the file, and are references such as “in the rest of the document”, “above” or “below” still correct? Does every file explain its abbreviations itself? Is no heading left without content?
- [ ] **Date:** Is `updated` in the connection table current, and does no other file have an `updated`?
- [ ] **Statements about the repo:** Do sentences about folders, files, scripts and the way of working (what exists, what is generated from what, how done items are treated) agree with the repo and the rules, also in the `CLAUDE.md` files, in `.claude/` and in the templates in [working_with_claude](working_with_claude.md)?
- [ ] **Sources:** Does every file that relies on material from outside name it in the section “Sources” (rule 9), and are origin statements such as “photographed by the user” or “measured” correct?
- [ ] **File names:** Do the names follow rule 5 (English, snake_case, without a number), also for scripts and tables?
- [ ] **Comprehensibility:** Can someone new understand every file without knowing the conversations? Are technical terms explained the first time they appear?
- [ ] **History in the current state:** Do topic files still contain sentences like “before X, changed on …”? They belong in the change log or must go.
- [ ] **Frontmatter:** Does every file have the required fields with allowed values? Do `description` and `decisions` fit the content?
- [ ] **README:** Does the README lead to every area, and does its sentence for every area still fit the content? Is there no `index.md`?
- [ ] **Change log:** Does every change to the documentation and the hardware documents since restructuring B1 have an entry in [`log.md`](log.md), of at most about 40 words from E190 on? Pure code changes in `src/` have none.
- [ ] **Archive:** Does the current state only refer to the archive with one sentence and a link? Does no topic file rely on the archive as a source?
- [ ] **Requirements:** Does every row have an ID with an anchor, a sentence with “must”, a decision or source, a checkable criterion and a stage? Does no topic file repeat a rule or a value that is in a requirement, instead of linking to its ID (“Requirements” above)?
