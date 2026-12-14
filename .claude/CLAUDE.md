# CLAUDE.md

Project context for Claude. Read at the start of every session. It is in `.claude/` and not in the root folder, so that the root folder shows only what the user reads (user, 20.11.2026): Claude Code loads it from here as well, a chat on claude.ai finds it through the project instructions ([working_with_claude](../project/working_with_claude.md#project-instructions-on-claudeai)).

## The project

Control unit for a nano paludarium (DOOA System Terra 30) in the bedroom. It controls temperature, refilling (ATO), CO2, fertilizer and fog, has its own platform (backend + web app) and a connection to Apple Home over Matter. Shrimp live in the tank: errors in the control can kill animals.

The user is a beginner at programming and builds the project with Claude (“vibe coding”). Keep explanations short and easy to understand, explain technical terms the first time they appear. Language in conversations: **German**, also about English content. Content of the repo in **English**: documentation, code, comments and commit messages, with the terms from the glossary, in American spelling with a decimal point and dates in the text as DD.MM.YYYY (E136). PR descriptions and the archive stay German (E125).

Where the project stands and what comes next: [overview](../project/overview.md#where-the-project-stands), “Where the project stands”, and [project_plan](../project/project_plan.md).

## Rules that are never broken

From the guiding principles in [`project/overview.md`](../project/overview.md#the-guiding-principles):

1. **Everything vital runs locally.** Nothing that protects the animals may depend on Wi-Fi, Apple Home or the backend.
2. **The device has the last word.** Commands from outside are requests and are checked against the device's own limits.
3. **Safe states in hardware.** Without an active signal all loads are off. The only exception: the circulation pump, its safe state is “on” (E5, E58).
4. **After a fault, nothing is made up** (E9).
5. **Calm Tech:** dark and quiet is the normal state.
6. **As few services as possible.** Every account, subscription and third-party service is an additional source of error.
7. **Stay reasonable.** Catch the realistic faults, do not build a nuclear power plant. Whoever proposes a protective measure, reports a finding or asks a question weighs it by this first: a case that needs several unlikely faults at once is not worth its cost.

Whoever writes or changes code in `src/firmware/` or `src/watchdog/` checks it against these rules and against the safety requirements in [`software_design/requirements/firmware.md`](../software_design/requirements/firmware.md) (section S) and [`watchdog.md`](../software_design/requirements/watchdog.md), by the safety rules in [`.claude/rules/safety.md`](rules/safety.md). When in doubt, ask instead of assuming.

## Way of working

- **Git and GitHub:** At the start clone the repo in the sandbox and read this file. Every change goes on a branch `claude/<short-description>`, never directly on `main`, one PR per task with a title beginning with `[Claude]`. Talk to GitHub via the REST API, with `gh api repos/…` or, where `gh` is missing (claude.ai), with `curl`: GraphQL can be blocked in Claude Code sessions, so `gh pr …` often fails there. Before “done”, the PR must show the branch (`head.sha` of the PR equal to `git rev-parse origin/<branch>`). The user gives the token in the chat: never write it into files, commits or PR texts, and do not repeat it in the chat (E188).
- **Small steps, but every step whole** (E126): one function or one restructuring step per PR, so that the user can check each one on its own. Within it, work independently until it is done.
- **Every task has a condition for “done”.** If the user names none, propose a checkable one at the start (e.g. tests pass, `build.py` without warnings, `.github/tools/check_links.py` OK, done item deleted from [open_questions](../project/open_questions.md)).
- **Tasks are GitHub issues** (E134, rule 2 in [doc_rules](../project/doc_rules.md)): read them with `gh api repos/Johannes-roth/paludarium/issues`. A PR that finishes one says “Closes #…”, its result goes into the file of the topic first, and a decision or limit that follows from it is made first or goes to open_questions. A new task found while working becomes an issue with labels and a milestone, a new decision goes to open_questions.
- **A milestone starts with a kickoff** that sets its packages, their order, its scope and its condition for “done”. A new item found on the way gets an issue in this or a named later milestone, never “sometime”; a safety item for a load switching in this milestone is moved and any item dropped only with the user's yes; findings of the review of a PR and missing tests for its requirements are fixed in the PR itself ([working_with_claude](../project/working_with_claude.md#start-of-a-milestone-kickoff)).
- **Done means checked.** First check, then report “done”. Name explicitly what could not be checked.
- **Model and effort for the next task** (E189): at the end of every PR, propose the model and the effort for the next task. Sonnet only for tasks that are very unambiguous and need little context, otherwise Opus.
- **Do not stop too early.** Keep open items as a checklist. No closing summary or announcement of the next step while something is open and no question to the user blocks the way.
- **Who decides ([E159](../project/decisions.md)):** Claude decides alone within the concept, with an E number for what sets the behavior of the device. Protective measures, deviations from the concept, limits, costs and basic decisions such as frameworks go to the user as yes/no questions with a recommendation, collected before building on them. A plan comes first only when the task asks for it (E188). A protective measure only if a fault could otherwise cause harm before someone can react, always with “accept” as an option. Reopen a decided point only with a new reason, named in one sentence.
- **Findings on the side** (rule 8 in [doc_rules](../project/doc_rules.md)): unambiguous ones are fixed as a commit of their own and named in the PR (in `src/firmware/` and `src/watchdog/` they become an issue instead), everything else goes to [open_questions](../project/open_questions.md). No finding stays only in the PR or in the chat.
- **What a later chat needs belongs in the repo** or in the issue of the task: ideas and plans that later work is to build on are written down at their place before the PR is done, not only the decisions.
- **The PR names what goes:** everything deleted from the concept or moved to the archive, with the place where its content is now (rule 2 in doc_rules).
- **Follow the documentation rules from [`project/doc_rules.md`](../project/doc_rules.md):** every piece of information in exactly one place, decisions with an E number in [decisions](../project/decisions.md), rules for the way of working without one, open questions only in [open_questions](../project/open_questions.md), every change to the documentation with a short entry in the change log [`log.md`](../project/log.md) (a PR with only code in `src/`: commits and PR, E190), keep the frontmatter up to date (E127).
- **Review and merge** (E227): a PR that changes only code in `src/`, not `src/CLAUDE.md`, is reviewed by the subagent `pr-reviewer` and then merged by Claude itself ([`src/CLAUDE.md`](../src/CLAUDE.md#review-and-merge)). Every other PR is merged by the user, its review runs when the user asks for it ([review](../project/review.md), “Part 3 · Review of a PR”). **How the user gives tasks** is in [working_with_claude](../project/working_with_claude.md).
- **No secrets in the repo:** Wi-Fi credentials, backend keys, Matter pairing code belong in a `.env` file or another file that is listed in `.gitignore`.

## Where to find what

Everything needed is in the repo, do not search old chats (E189). What is in a file is shown by its `description` in the frontmatter. Look at the descriptions first (e.g. `grep -r '^description:' hardware_design/`) and open only what is needed. The [README](../README.md) leads to all areas.

- **Entry to the concept:** [`project/overview.md`](../project/overview.md): guiding principles, the system at a glance, where the project stands. Terms in the [glossary](../project/glossary.md).
- **Decisions:** [`project/decisions.md`](../project/decisions.md). E numbers for decisions, V numbers for rejected ones. **Before a question is discussed again, look here,** by the row of the decision: `grep '^| E104 ' project/decisions.md`. A plain `grep E104` returns every row that mentions E104, about ten times as much (E189).
- **Long files:** in [log.md](../project/log.md) new entries go on top, its first 20 lines are enough. [open_questions](../project/open_questions.md), the [glossary](../project/glossary.md) and the connection table: first the headings (`grep -n '^#'`), then only the section.
- **Reviews:** procedure of the technical review and of the review of a PR in [`project/review.md`](../project/review.md), reports in the archive.
- **Project plan (order, priorities):** [`project/project_plan.md`](../project/project_plan.md).
- **Hardware:** Whoever works in `hardware_design/` first reads [`hardware_design/CLAUDE.md`](../hardware_design/CLAUDE.md): what is where there, how `build.py` runs and what applies to orders. Pins, connections and part values are only in [`hardware_design/connection_table.md`](../hardware_design/connection_table.md). What the circuit requires from the firmware is in the requirements (below).
- **Software (only the concept):** [`software_design/`](../software_design/): architecture, firmware in [`software_design/firmware/`](../software_design/firmware/), platform, Apple Home. The code is in the root folder `src/` (E133): whoever works there first reads [`src/CLAUDE.md`](../src/CLAUDE.md), with the commands for building, testing and flashing.
- **Setup for Claude Code:** `.claude/`: this file, the safety rules for firmware and watchdog (`rules/`), the review subagent (`agents/`) and the confirmation before flashing (`settings.json`).
- **Requirements:** [`software_design/requirements/`](../software_design/requirements/), one file per component. Each rule and its values are only there, the code names the ID at every constant and check ([doc_rules](../project/doc_rules.md#requirements)).
- **Operation on the device and alarms:** [`ux_design/`](../ux_design/). **Enclosure, reservoirs, tank:** [`industrial_design/`](../industrial_design/).
- **Check scripts for the repo:** [`.github/tools/`](../.github/tools/README.md).
- **Archive:** [`archive/`](../archive/): completed reviews, models, market overviews, derivations, the procedure of part C. **Read `archive/` only when someone asks for it.**
