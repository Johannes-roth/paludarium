---
type: topic
status: current
description: "How the user gives Claude tasks: one task per chat, a template with a condition for “done”, the two lines for translation step and review in part C, effort level and where Claude works."
decisions: [E126, E137]
---
# Working with Claude

This file is for the user: how to give Claude a task so that the result is right and does not have to be reworked. The rules that Claude itself follows are in brief in the [`CLAUDE.md`](../CLAUDE.md) under “Way of working”. Why these rules exist is in E126 in [decisions](decisions.md).

## One task, one chat

- **A new chat for every task**, for example a step of the restructuring or a function of the firmware. A long chat drags old context along, and Claude then mixes up old and new states more easily.
- **Reviews always in a fresh chat**, without prior knowledge. Whoever wrote something themselves overlooks their own errors (as with the “second look from outside” in [review](review.md)).
- What has to be passed on between two chats belongs in the repo (mostly in [open_questions](open_questions.md)), not only in the chat.

## Template for a task

Claude works best when the **whole task** comes at once, with a clear condition for when it is done. Then Claude plans the steps itself and works through them instead of asking after every step.

```
Ziel: [Was am Ende anders sein soll und warum.]

Lies zuerst: [Dateien und Abschnitte, z. B. „project_plan, Restructuring of the repo“, E-Nummern.]

Aufgabe:
1. [...]
2. [...]

Nicht tun: [Was ausdrücklich nicht dazugehört, z. B. „keine Dateinamen ändern“.]

Arbeitsweise: [z. B. „Erst einen kurzen Plan zeigen und auf Zustimmung warten.“
Branch claude/..., ein PR.]

Fertig ist die Aufgabe, wenn: [prüfbare Liste, z. B. PR offen, Tests grün,
build.py ohne Hinweise, alle Links funktionieren, erledigter Punkt aus open_questions gelöscht.]
```

**Good conditions for “done”** can be checked: “Tests laufen grün”, “`build.py` meldet keine Hinweise”, “jede Anforderung hat ein Prüfkriterium”. Bad are conditions such as “sieht gut aus” or “ist ordentlich”.

## Templates for part C (translation)

Two chats for every step of part C in the [project_plan](project_plan.md#part-c-translation-into-english-e125). You only replace `C2b` with the step. What Claude then does is in [translation_steps](translation_steps.md) (E137).

**1st chat, the step itself.** Model as given for the step in the project_plan, effort “high”:

```
Übersetzungsschritt C2b. Arbeite nach project/translation_steps.md.
```

**2nd chat, the review,** only once the PR from the 1st chat is open. Always a fresh chat, Opus, effort “high”:

```
Review C2b. Arbeite nach project/translation_steps.md.
```

If the review finds something, you write in the review chat: “Arbeite die Funde ein.” Then merge, with “Create a merge commit”.

## When Claude stops too early

If Claude ends with a summary although something is still open, a short reply that names the open items is enough: “Mach weiter mit Punkt 4 und 5.” Pushing more than two or three times is not worth it. If the task is still stuck after that, it is better to start again in a new chat with a more precise task.

## How thoroughly Claude thinks

- **Writing “Denk gründlich nach” into the prompt does little.** How much Claude thinks is set with the effort level, in Claude Code via the model or effort menu.
- **Normally “medium” is enough**, the default for Claude Opus 5.5.
- **Higher (“high” or “xhigh”) for work where errors are expensive:** firmware that switches loads, safety checks, reviews of the failure analysis.

## Where Claude works

- **In the cloud** (claude.ai or Claude Code in the browser): for documentation, concept, backend, web app and everything that needs no hardware. The repo comes from GitHub, changes go back via PR.
- **Locally** (Claude Code in the desktop app or in VS Code): as soon as the board is connected over USB. Only there can Claude flash and read the output of the serial console. Before every flashing over USB, take the ATtiny out of its socket so that it has no power (E114).
- **No other AI tool** such as Cursor (E126).
