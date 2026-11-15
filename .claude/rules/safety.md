---
paths:
  - "src/firmware/**"
  - "src/watchdog/**"
---
# Safety rules for firmware and watchdog

An error in this code can kill animals, and nobody reads it except Claude and the reviewer ([E227](../../project/decisions.md)). The rules that are never broken are in the [`CLAUDE.md`](../../CLAUDE.md) of the root folder. What they mean for the code is section S of the [firmware requirements](../../software_design/requirements/firmware.md#s--safety) and the whole of the [watchdog requirements](../../software_design/requirements/watchdog.md).

## Before writing

- **Read the rows, do not write from memory.** Read every requirement the change implements or touches in full, with the rows it links to, e.g. `grep -n 'FW-S16' software_design/requirements/firmware.md`. Each rule and its values are only there.
- **A gap is a question, not a choice.** If the rows leave open what the code must do (a value, an order, the reaction on an error path, two rows that contradict each other), stop and ask the user. Choosing a behavior yourself would be a decision about the device (E159).

## While writing

- **Every rule of section S and of the watchdog whose “Counts as met when …” names a unit test sits in the logic part and has that test there** (`components/logic/`, `watchdog/logic/`, E225). The hardware side only reads inputs, calls the logic and writes outputs. A row that names a check of the configuration or a test on the breadboard is proved the way the row says.
- **Write the test from the row, not from the code.** It covers every case that “Counts as met when …” names for a unit test, and the faults the row names (e.g. no valid time, a missing sensor, a restart in the middle). A test derived from the code repeats its errors.
- **Never make a check pass by weakening it.** No test deleted, disabled or loosened, no warning switched off, no change to `.github/workflows/` or `sdkconfig.defaults` to get `ci` to pass. If a test looks wrong, compare it with its row. If the row looks wrong, stop and ask.
- **A requirement row is not changed in a code PR.** If the code shows that a row is wrong or cannot be met, stop: the row changes first, in a PR of its own that the user merges.
- **One function per PR, nothing on the side** (E126). A finding in this code outside the task becomes an issue, it is not fixed in the same PR: the reviewer must see one function.

## Before the merge

Review and merge follow [`src/CLAUDE.md`](../../src/CLAUDE.md#review-and-merge). The PR says for every requirement the change touches which test proves it, and what the user should see on the breadboard.
