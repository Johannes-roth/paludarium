---
type: topic
status: current
description: "How the user gives Claude tasks: one task per chat, a template with a condition for “done”, tasks from GitHub issues and the Project board, the line for a review in a fresh chat, model and effort, the project instructions on claude.ai and where Claude works."
decisions: [E126, E134, E159, E188, E189, E190]
---
# Working with Claude

This file is for the user: how to give Claude a task so that the result is right and does not have to be reworked. The rules that Claude itself follows are in brief in the [`CLAUDE.md`](../CLAUDE.md) under “Way of working”. Why these rules exist is in E126 in [decisions](decisions.md). New rules for the way of working get no E number: their reason is one sentence next to the rule, here or in [doc_rules](doc_rules.md) (E190).

## One task, one chat

- **A new chat for every task**, for example a step of the restructuring or a function of the firmware. A long chat drags old context along: it is read again with every answer, and after a pause written again at about double the price. A new chat pays only once for the start (cloning, `CLAUDE.md`, what the task needs, E189). In a long chat Claude also mixes up old and new states more easily.
- **Stay in the chat** for corrections to the same PR, e.g. “Arbeite die Funde ein”. What was read there is still useful.
- What has to be passed on between two chats belongs in the repo or in the issue of the task (a decision in [open_questions](open_questions.md)), not only in the chat. Claude writes down ideas and plans too, not only the decisions ([`CLAUDE.md`](../CLAUDE.md), “Way of working”): after the conversation that started the HMI work package only the decisions were in the repo, the rest had to be added later (PR #124).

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

Branch, PR and the handling of the token are in the [`CLAUDE.md`](../CLAUDE.md), “Way of working” (E188). Claude asks you only what you decide (E159): protective measures, deviations from the concept, limits, costs and basic decisions, collected as yes/no questions with a recommendation.

## Project board on GitHub

The issues are sorted on a board with the columns “Todo”, “In Progress” and “Done” (E134). Claude cannot set it up: GitHub Projects can only be changed via GraphQL, which can be blocked in Claude sessions. You set it up once, after that it runs by itself:

1. On GitHub, open your profile, tab **Projects**, **New project**, template **Board**, name “Paludarium”, **Create project**.
2. In the project, menu **⋯** at the top right, **Workflows**:
   - **Auto-add to project:** edit, repository `Johannes-roth/paludarium`, filter `is:issue`, save and switch it on. New issues then come onto the board by themselves.
   - **Item closed** and **Pull request merged:** check that both are on and set the status “Done” (they are on by default). Closed issues then move to “Done” by themselves.
3. Bring the issues that already exist onto the board once: in the empty row at the bottom of the column “Todo”, **+ Add item**, then type `#` and choose the repository (or **Add item from repository** in the menu of **+**). In the form that opens, tick all issues and click **Add selected items**. Auto-add only catches issues that are new or changed afterwards.
4. In the repository, tab **Projects**, **Link a project**, choose “Paludarium”. Then the board appears in the repository.
5. Optional: a second view (**+ New view**, **Table**) grouped by **Milestone** shows what is still open per priority and stage.

## Review in a fresh chat

Whoever wrote something themselves overlooks their own errors. That is why a review runs in a new chat without prior knowledge, once the PR is open. It is required for firmware that switches loads (E159), otherwise you start one when you want a second look:

```
Review PR #123. Arbeite nach project/review.md.
```

Claude changes nothing and reports the findings. If you agree, you write in the review chat: “Arbeite die Funde ein.” Claude works them into the same PR. Then merge.

## When Claude stops too early

If Claude ends with a summary although something is still open, a short reply that names the open items is enough: “Mach weiter mit Punkt 4 und 5.” Pushing more than two or three times is not worth it. If the task is still stuck after that, it is better to start again in a new chat with a more precise task.

## Model and effort

- **At the end of every PR Claude proposes the model and the effort for the next task** (E189). You set both when you start the new chat.
- **Claude Sonnet** only for tasks that are very unambiguous and need little context, e.g. fixing a link or a typo. **Otherwise Claude Opus.** Sonnet uses less, but misses connections more easily.
- **Writing “Denk gründlich nach” into the prompt does little.** How much Claude thinks is set with the effort level, in Claude Code via the model or effort menu.
- **Normally “medium” is enough**, the default for Claude Opus 5.5.
- **Higher (“high” or “xhigh”) for work where errors are expensive:** firmware that switches loads, safety checks, reviews of the failure analysis.

## Project instructions on claude.ai

The same on every account (E189). The rules themselves are only in the [`CLAUDE.md`](../CLAUDE.md), so they cannot differ:

```
Das Konzept liegt auf GitHub (Johannes-roth/paludarium). Änderungen nur über einen claude/-Branch und Pull Request. Alles, was Claude braucht, steht im Repo: zuerst klonen, die CLAUDE.md lesen und dort suchen, nicht in alten Chats.
```

If the token stands in the project instructions on an account (only in a project nobody else sees), the line “Token:” in the template is left out. For the code the token also needs the permissions “Workflows” (Claude changes files in `.github/workflows/`) and “Actions: Read” (Claude reads the result of the CI, [`src/CLAUDE.md`](../src/CLAUDE.md#done)). The current token has both and expires on 27.01.2027.

## Where Claude works

- **In the cloud** (claude.ai or Claude Code in the browser): for documentation, concept, backend, web app and everything that needs no hardware. The repo comes from GitHub, changes go back via PR.
- **Locally** (Claude Code in the desktop app or in VS Code): as soon as the board is connected over USB. Only there can Claude flash and read the output of the serial console. Before every flashing over USB, take the ATtiny out of its socket ([build note in group B](../hardware_design/connection_table.md#b--main-switch-and-watchdog), E114).
- **No other AI tool** such as Cursor (E126).
