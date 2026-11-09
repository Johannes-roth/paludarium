# CLAUDE.md

Project context for Claude. Read at the start of every session.

## The project

Control unit for a nano paludarium (DOOA System Terra 30) in the bedroom. It controls temperature, refilling (ATO), CO2, fertilizer and fog, has its own platform (backend + web app) and a connection to Apple Home over Matter. Shrimp live in the tank: errors in the control can kill animals.

The user is a beginner at programming and builds the project with Claude (“vibe coding”). Keep explanations short and easy to understand, explain technical terms the first time they appear. Language in conversations: **German**, also about English content. Content of the repo in **English**: documentation, code, comments and commit messages, with the terms from the [glossary](project/glossary.md), in American spelling with a decimal point and dates in the text as DD.MM.YYYY (E136). PR descriptions and the archive stay German (E125).

Where the project stands and what comes next: [overview](project/overview.md#where-the-project-stands), “Where the project stands”, and [project_plan](project/project_plan.md).

## Rules that are never broken

From the guiding principles in [`project/overview.md`](project/overview.md#the-guiding-principles):

1. **Everything vital runs locally.** Nothing that protects the animals may depend on Wi-Fi, Apple Home or the backend.
2. **The device has the last word.** Commands from outside are requests and are checked against the device's own limits.
3. **Safe states in hardware.** Without an active signal all loads are off. The only exception: the circulation pump, its safe state is “on” (E5, E58).
4. **After a fault, nothing is made up** (E9).
5. **Calm Tech:** dark and quiet is the normal state.

Whoever writes or changes firmware that switches the loads checks it against these rules and against [`software_design/firmware/control.md`](software_design/firmware/control.md) (“Interlocks and safety rules”) and [`software_design/firmware/safety.md`](software_design/firmware/safety.md) (“Failure scenarios”). When in doubt, ask instead of assuming.

## Way of working

- **Before bigger changes, show a short plan** and wait for approval.
- **Small steps, but every step whole.** One function or one restructuring step per PR, so that the user can check each one on its own. Within a step, work independently until it is done, instead of asking after every part (E126).
- **Every task has a condition for “done”.** If the user names none, propose a checkable one at the start (e.g. tests pass, `build.py` without warnings, links work, done item deleted from [open_questions](project/open_questions.md)).
- **Done means checked.** First check, then report “done”. Name explicitly what could not be checked.
- **Do not stop too early.** Keep open items as a checklist. Do not end with a summary or an announcement of the next step as long as something is still open and no question to the user blocks the way.
- **How the user gives tasks** is in [`project/working_with_claude.md`](project/working_with_claude.md).
- **Changes to the concept through a branch of their own and a pull request**, so that cuts are visible in the diff. Delete nothing from the concept without naming it in the PR.
- **Follow the documentation rules from `project/doc_rules.md`:** every piece of information in exactly one place, decisions with an E number in [decisions](project/decisions.md), open questions only in [open_questions](project/open_questions.md), every change with an entry in the change log [`log.md`](log.md) instead of in status lines, keep the frontmatter up to date (E127).
- **Do not tidy up outdated content on the side.** Whatever outdated content or violation of the documentation rules you notice while working, note it in [open_questions](project/open_questions.md), “Review”, under “Findings for the documentation review” (rule 8 in [doc_rules](project/doc_rules.md)).
- **Bar for protective measures and who decides ([E159](project/decisions.md)):** A new part, firmware rule, check or alarm against a fault only if, without it, the fault can harm people, the home, the animals, the plants or the device before someone can react, then the simplest step that works, with “accept” always as an option. Functions that make the system cleverer go into backend and web app, the firmware stays simple, general mechanisms before special cases. Claude decides alone within the concept. The user decides protective measures and accepted risks, deviations from the concept, limits for the animals, costs and basic decisions such as frameworks and build tools (proposed with a recommendation, entered in [decisions](project/decisions.md), questions collected). Claude reopens a decided point only with a reason that was not on the table then, and names it.
- If code makes a decision that is missing from the concept: add it to the concept or enter it as an open question in [open_questions](project/open_questions.md).
- **No secrets in the repo:** Wi-Fi credentials, backend keys, Matter pairing code belong in a `.env` file or another file that is listed in `.gitignore`.

## Where to find what

What is in a file is shown by its `description` in the frontmatter. Look at the descriptions first (e.g. `grep -r '^description:' hardware_design/`) and open only what is needed. The [README](README.md) leads to all areas.

- **Entry to the concept:** [`project/overview.md`](project/overview.md): guiding principles, the system at a glance, where the project stands. Terms in the [glossary](project/glossary.md), documentation rules in [`project/doc_rules.md`](project/doc_rules.md).
- **Decisions:** [`project/decisions.md`](project/decisions.md). E numbers for decisions, V numbers for rejected ones. **Before a question is discussed again, look here.**
- **Open questions:** only in [`project/open_questions.md`](project/open_questions.md).
- **Review findings:** in [`project/open_questions.md`](project/open_questions.md), “Review”, under “Findings for the documentation review”. Procedure and checklist of the technical review: [`project/review.md`](project/review.md). Reports of completed reviews in the archive ([`archive/`](archive/), read only when someone asks for it).
- **Project plan (order, priorities):** [`project/project_plan.md`](project/project_plan.md).
- **Hardware:** Whoever works in `hardware_design/` first reads [`hardware_design/CLAUDE.md`](hardware_design/CLAUDE.md): what is where there, how `build.py` runs and what applies to orders. Pins, connections and part values are only in [`hardware_design/connection_table.md`](hardware_design/connection_table.md). Whoever writes firmware reads the section “Firmware implications” there. Procurement (order list, price matrix, Octopart) is in [`hardware_design/procurement/`](hardware_design/procurement/).
- **Software (only the concept):** [`software_design/`](software_design/): architecture, firmware in [`software_design/firmware/`](software_design/firmware/), platform, Apple Home. The code goes into the root folder `src/` (E133).
- **Operation on the device and alarms:** [`ux_design/`](ux_design/). **Enclosure, reservoirs, tank:** [`industrial_design/`](industrial_design/).
- **Translation steps of part C and their review:** procedure in [`project/translation_steps.md`](project/translation_steps.md), check scripts in [`tools/`](tools/README.md) (E137).
- **Change log:** [`log.md`](log.md), newest on top.
- **Archive:** [`archive/`](archive/): completed reviews, models, market overviews, derivations. **Read `archive/` only when someone asks for it.**
- **Sources:** as a link in the section “Sources” of the file that uses them. Datasheets and manuals are not in the repo (E129).
