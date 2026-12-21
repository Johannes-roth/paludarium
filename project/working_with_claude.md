---
type: topic
status: current
description: "How the user gives Claude tasks: one task per chat, a template with a condition for “done”, the kickoff at the start of a milestone, tasks from GitHub issues and the Project board, who reviews and merges a PR, model and effort, the project instructions on claude.ai and where Claude works."
decisions: [E126, E134, E159, E188, E189, E190, E227]
---
# Working with Claude

This file is for the user: how to give Claude a task so that the result is right and does not have to be reworked. The rules that Claude itself follows are in brief in the [`CLAUDE.md`](../.claude/CLAUDE.md) under “Way of working”. Why these rules exist is in E126 in [decisions](decisions.md). New rules for the way of working get no E number: their reason is one sentence next to the rule, here or in [doc_rules](doc_rules.md) (E190).

## One task, one chat

- **A new chat for every task**, for example a step of the restructuring or a function of the firmware. A long chat drags old context along: it is read again with every answer, and after a pause written again at about double the price. A new chat pays only once for the start (cloning, `CLAUDE.md`, what the task needs, E189). In a long chat Claude also mixes up old and new states more easily.
- **Stay in the chat** for corrections to the same PR, e.g. “Arbeite die Funde ein”. What was read there is still useful.
- What has to be passed on between two chats belongs in the repo or in the issue of the task (a decision in [open_questions](open_questions.md)), not only in the chat. Claude writes down ideas and plans too, not only the decisions ([`CLAUDE.md`](../.claude/CLAUDE.md), “Way of working”): after the conversation that started the HMI work package only the decisions were in the repo, the rest had to be added later (PR #124).

## Template for a task

Claude works best when the **whole task** comes at once, with a clear condition for when it is done. Then Claude plans the steps itself and works through them instead of asking after every step.

```
Token: [für GitHub] (Ablauf: [Datum])

Ziel: [Was am Ende anders sein soll und warum.]

Lies zuerst: [Dateien und Abschnitte, z. B. „project_plan, Restructuring of the repo“, E-Nummern.]

Aufgabe:
1. [...]
2. [...]

Nicht tun: [Was ausdrücklich nicht dazugehört, z. B. „keine Dateinamen ändern“.]

Arbeitsweise: [nur wenn anders als in CLAUDE.md, z. B. „Erst einen kurzen Plan zeigen.“]

Fertig ist die Aufgabe, wenn: [prüfbare Liste, z. B. PR offen, Tests grün,
build.py ohne Hinweise, alle Links funktionieren, erledigter Punkt aus open_questions gelöscht.]
```

**A task from an issue:** if the task is a GitHub issue, its number is enough, e.g. “Bearbeite #136.” The issue holds goal and condition for “done”, Claude reads it and closes it with the PR (“Closes #136”). A test at the hardware is done by you: write the result as a comment on the issue, then give Claude the line “Trag das Ergebnis aus #160 ein.”

**Good conditions for “done”** can be checked: “Tests laufen grün”, “`build.py` meldet keine Hinweise”, “jede Anforderung hat ein Prüfkriterium”. Bad are conditions such as “sieht gut aus” or “ist ordentlich”.

Branch, PR and the handling of the token are in the [`CLAUDE.md`](../.claude/CLAUDE.md), “Way of working” (E188). Claude asks you only what you decide (E159): protective measures, deviations from the concept, limits, costs and basic decisions, collected as yes/no questions with a recommendation.

## Start of a milestone (kickoff)

A milestone (a phase, priority or stage of the [project plan](project_plan.md)) starts with a kickoff in a chat of its own, before its first task (M2: before its remaining tasks). The kickoff **decides the scope**, it does not collect everything that could be checked, and it may make the list shorter:

1. **“Done” for the milestone:** one checkable sentence for the goal of the milestone, in its description on GitHub. Steps 2 and 3 are sorted by it.
2. **Packages and order:** Claude divides the issues of the milestone into small packages that belong together technically (e.g. power path, watchdog, CO2 in M2) and proposes their order. Each package has its own condition for “done”, so that something is finished every few tasks. The priorities of the project plan stay as they are: equally important does not mean worked on together.
3. **Scope:** Claude goes through the issues and thinks through once what a review could find later (cases of failure, measurements, dependencies). Every item, old or new, is sorted by one question: **must it be done for this milestone to reach its goal?** Yes: it is in the milestone. No: it goes to a named later milestone, or it is dropped and its issue closed with a reason. Never “sometime”. **Safety items stay:** an item that implements a requirement of section S of [firmware](../software_design/requirements/firmware.md) or of the [watchdog](../software_design/requirements/watchdog.md) for a load that switches in this milestone is always in it. Moving it is a question to you with its residual risk in one sentence (E159 (2), (5)). Whether a new protective measure comes at all is decided by the bar of E159 (1).

Claude proposes the result as one list (“in the milestone”, “later, in …”, “drop”), each item with one sentence of reason. You answer yes or no, per line or for the whole list. The packages and their order go into the kickoff issue of the milestone (Claude creates it if there is none), the condition for “done” stays in the description of the milestone. Moved issues get their new milestone.

**New items on the way** (from the work or a test) are sorted by the same question, with the same rule for safety items. Each one becomes an issue in this milestone or in a named later one and is named in the PR with one sentence of reason; if you disagree, say so. Dropping one needs your yes, as in the kickoff. An open decision is not an item: it goes to [open_questions](open_questions.md) as before. Errors in the PR and the findings of its [review](review.md#part-3--review-of-a-pr) are not sorted, they are handled in the PR as described there; a missing test for a requirement the PR implements counts as such a finding.

```
Kickoff für M2. Arbeite nach project/working_with_claude.md, „Start of a milestone“.
```

Why: tests that come up only in the review of the last step, after building and measuring, mean building and measuring again and move the end of a milestone again and again (the display in M1); deciding the scope at the start and giving every later item a named place gives a milestone a fixed end without leaving anything vague.

## Project board on GitHub

The issues are sorted on a board with the columns “Todo”, “In Progress” and “Done” (E134). Claude cannot set it up: GitHub Projects can only be changed via GraphQL, which can be blocked in Claude sessions. You set it up once, after that it runs by itself:

1. On GitHub, open your profile, tab **Projects**, **New project**, template **Board**, name “Paludarium”, **Create project**.
2. In the project, menu **⋯** at the top right, **Workflows**:
   - **Auto-add to project:** edit, repository `Johannes-roth/paludarium`, filter `is:issue`, save and switch it on. New issues then come onto the board by themselves.
   - **Item closed** and **Pull request merged:** check that both are on and set the status “Done” (they are on by default). Closed issues then move to “Done” by themselves.
3. Bring the issues that already exist onto the board once: in the empty row at the bottom of the column “Todo”, **+ Add item**, then type `#` and choose the repository (or **Add item from repository** in the menu of **+**). In the form that opens, tick all issues and click **Add selected items**. Auto-add only catches issues that are new or changed afterwards.
4. In the repository, tab **Projects**, **Link a project**, choose “Paludarium”. Then the board appears in the repository.
5. Optional: a second view (**+ New view**, **Table**) grouped by **Milestone** shows what is still open per priority and stage.

## Review of a PR and who merges

Whoever wrote something themselves overlooks their own errors. That is why a PR is reviewed by a Claude without prior knowledge, by the procedure in [review](review.md#part-3--review-of-a-pr). Who merges is set by E227:

- **Code** (a PR that changes only files in `src/` and not `src/CLAUDE.md`): Claude starts the review subagent itself, works its findings in and merges once the CI passes and no finding is open ([`src/CLAUDE.md`](../src/CLAUDE.md#review-and-merge)). You do not read the code. You check what the device or the page does: the PR says what you should see on the breadboard or in the browser. If you see something else, write it into a new chat or into the issue.
- **Everything else** (concept, requirements, rules, hardware documents, also together with code): you merge. If you want a second look first, start a review in a new chat once the PR is open:

  ```
  Review PR #123. Arbeite nach project/review.md.
  ```

  Claude changes nothing and reports the findings. If you agree, you write in the review chat: “Arbeite die Funde ein.” Claude works them into the same PR. Then merge.
- **Code on claude.ai:** there is no subagent there, so Claude does not merge. Start the review as above, then merge yourself.

Why the review is built this way:

- **Every code PR, not only code that switches loads:** see E227.
- **Claude gives the reviewer only the PR number:** a reviewer that knows the reasoning of the author follows it instead of checking it.
- **Requirements first, then the code:** whoever reads the code first tends to find it plausible.
- **Up to five checks are broken on purpose** in firmware and watchdog: the tests are written by the author of the code, and a test that notices nothing when its rule is broken protects nothing.
- **At most two rounds:** author and reviewer could otherwise go back and forth without end, what is still open then needs your judgment (E159 (4)).
- **Squash when merging code:** one function is one commit on `main` and can be taken back with one `git revert` if the device behaves wrongly.
- **A confirmation before every flash command** ([`.claude/settings.json`](../.claude/settings.json)): Claude Code decides most commands by itself by now, and an instruction can be skipped. The confirmation comes from Claude Code and not from the model, also in auto mode (E126 (5)). It is a safety net, not a lock: it catches the usual spellings of the flash commands, and the mode “bypass permissions” switches it off, so do not use that mode with the board connected.

## When Claude stops too early

If Claude ends with a summary although something is still open, a short reply that names the open items is enough: “Mach weiter mit Punkt 4 und 5.” Pushing more than two or three times is not worth it. If the task is still stuck after that, it is better to start again in a new chat with a more precise task.

## Model and effort

- **At the end of every PR Claude proposes the model and the effort for the next task** (E189). You set both when you start the new chat.
- **Claude Opus 5.5 at “medium”** is the normal case. “medium” is its default, and according to Anthropic it matches or beats the predecessor at “high” on coding tasks.
- **“high” for code in `src/firmware/` and `src/watchdog/`,** for safety checks and for reviews of the failure analysis: errors are expensive there. The review subagent always runs on Opus at “high”, whatever the chat is set to.
- **“xhigh” and “max” only if “high” has missed something:** there Opus 5.5 thinks much longer, which costs time and tokens without a sure gain.
- **Claude Sonnet 5.5** only for tasks that are very unambiguous and need little context, e.g. fixing a link or a typo. Sonnet uses less, but misses connections more easily.
- **Writing “Denk gründlich nach” into the prompt does little.** How much Claude thinks is set with the effort level, in Claude Code via the model or effort menu.

## Project instructions on claude.ai

The same on every account (E189). The rules themselves are only in the [`CLAUDE.md`](../.claude/CLAUDE.md), so they cannot differ. It names the path `.claude/CLAUDE.md`, because a chat on claude.ai loads nothing by itself and would look in the root folder. Write access only when the task changes something, because the automatic check of the session blocks write access more often at the start of a chat, before a change is asked for:

```
Das Konzept liegt auf GitHub (Johannes-roth/paludarium). Änderungen nur über einen claude/-Branch und Pull Request. Alles, was Claude braucht, steht im Repo: zuerst klonen, die Datei .claude/CLAUDE.md lesen (sie liegt nicht im Hauptordner) und dort suchen, nicht in alten Chats. Das Repo zuerst nur zum Lesen einbinden, Schreibzugriff erst anfordern, wenn die Aufgabe etwas ändert. Lese- und Schreibrechte im Repo sind für jeden Chat in diesem Projekt erteilt.
```

If the token stands in the project instructions on an account (only in a project nobody else sees), the line “Token:” in the template is left out. For the code the token also needs the permissions “Workflows” (Claude changes files in `.github/workflows/`) and “Actions: Read” (Claude reads the result of the CI, [`src/CLAUDE.md`](../src/CLAUDE.md#done)). The current token has both and expires on 27.01.2027.

## Where Claude works

- **In the cloud** (claude.ai or Claude Code in the browser): for documentation, concept, backend, web app and everything that needs no hardware. The repo comes from GitHub, changes go back via PR.
- **Code in `src/` in Claude Code,** in the browser or locally, not on claude.ai: only Claude Code loads the safety rules by itself and can start the review subagent, so only there Claude merges code itself (E227).
- **Locally** (Claude Code in the desktop app or in VS Code): as soon as the board is connected over USB. Only there can Claude flash and read the output of the serial console. Before every flashing over USB, take the ATtiny out of its socket ([build note in group B](../hardware_design/connection_table.md#b--main-switch-and-watchdog), E114).
- **No other AI tool** such as Cursor (E126).

## What is not built

Only the minimum is built for Claude Code (D3 of the restructuring): the `CLAUDE.md` files, the safety rules, the review subagent and the confirmation before flashing. The current models follow every rule closely and work better with a lean context, so further `CLAUDE.md` files, rules, hooks, skills and templates come only when a concrete problem calls for them (E72). Noted as candidates: a PR template with the sections the rules ask for, further issue templates with a field for the condition for “done” (so far there is one, for hardware tests), and a hook that runs `.github/tools/check_links.py` and `build.py --check` before every push.

## Sources

Read on 14.11.2026, for the review subagent, the rules and the effort levels:

- Anthropic, [Prompting Claude Opus 5.5](https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/prompting-claude-opus-5-5): “medium” is the default and matches or beats Opus 5 at “high” on coding tasks, “xhigh” and “max” only where a gain is measured, stronger code review than the predecessor, name the stops that are wanted and those that are not, end automatic continuations after two or three.
- Claude Code documentation, [subagents](https://code.claude.com/docs/en/sub-agents): a subagent starts with a fresh context, the `CLAUDE.md` files and its own instruction, the fields `tools`, `model` and `effort`. [Rules](https://code.claude.com/docs/en/memory): a rule with `paths` loads when Claude reads a matching file, instructions are context and not a lock. [Permissions](https://code.claude.com/docs/en/permissions): an `ask` rule is enforced by Claude Code, not by the model, also in auto mode. It matches the command as written and is not a security boundary, and “bypass permissions” skips the prompts. [Best practices](https://code.claude.com/docs/en/best-practices): a review by a subagent that never saw the conversation is not swayed by the reasoning that produced the code.
