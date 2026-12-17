# CLAUDE.md for `src/`

Project context for Claude in `src/`, the code. Claude Code loads this file when it works here, the [main CLAUDE.md](../.claude/CLAUDE.md) in `.claude/` still applies.

## Where to find what

- **What the code must do:** the requirements in [`software_design/requirements/`](../software_design/requirements/), one file per folder here (`firmware.md` for `firmware/`, `watchdog.md` for `watchdog/`). The code names the ID at every constant and check, every test names it in its name (`FW_L09_…`, `WD_10_…`, E225).
- **How and why:** the concept in [`software_design/`](../software_design/), pins only in the [connection table](../hardware_design/connection_table.md).
- **Folders:** `firmware/` (ESP32-S3, ESP-IDF v6.0.2, E221), `watchdog/` (ATtiny85, avr-gcc, E222), `breadboard/` (test sketches for the breadboard, Arduino, e.g. [`display_test/`](breadboard/display_test/README.md)). In both the logic is separate from the hardware and builds on the computer: `firmware/components/logic/` and `watchdog/logic/` use no register and no ESP-IDF header, `firmware/main/` and `watchdog/main.c` connect them to the hardware (E225). `backend/`, `web/` and `shared/` follow with software Prio 3.
- **Output on the serial console:** the fixed format is in the [firmware README](firmware/README.md#output-on-the-serial-console) (FW-L09).
- **Safety rules for `firmware/` and `watchdog/`:** [`.claude/rules/safety.md`](../.claude/rules/safety.md). Claude Code loads the file by itself when a file in these folders is opened. It loads on reading a file there, not on creating one, and without Claude Code (claude.ai) not at all: if it is not in the context, read it before the first change there.

## Commands

| What | Where | Command |
|---|---|---|
| Unit tests of the firmware logic | `src/firmware/test` | `cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure` |
| Pin headers of firmware and watchdog after a change to the connection table | root of the repo | `python3 src/firmware/tools/gen_pins.py` (after `hardware_design/assembly_plan/build.py`, commit both; `--check` only checks) |
| Build the firmware | `src/firmware` | `idf.py build` (after `. $IDF_PATH/export.sh`) |
| Flash the firmware and read the console | `src/firmware` | `idf.py -p <port> flash monitor` |
| Signing key for updates over Wi-Fi, once (E253) | anywhere, after the activation of ESP-IDF | `espsecure generate-signing-key --version 2 --scheme rsa3072 ~/paludarium-local/update_signing_key.pem`: outside the repo, keep a copy on a second medium ([firmware README](firmware/README.md#updates-over-wi-fi)) |
| Update over Wi-Fi (E253, FW-S23) | `src/firmware` | after `idf.py build` with the signing lines in `sdkconfig.local`: `curl --data-binary @build/paludarium.bin -H "X-Update-Key: <key>" http://<ip>/update` (`<ip>` from the line `wifi connected`). Sends a new firmware with the ATtiny in its socket: only the user or with the user present, like flashing ([firmware README](firmware/README.md#updates-over-wi-fi)) |
| Read the console without restarting the ESP32 | `src/firmware` | `idf.py -p <port> monitor --no-reset`: without `--no-reset` the monitor restarts the ESP32 when it connects. Use it as soon as the ATtiny sits in its socket, where every restart switches the loads off and can count toward the lockout (WD-05, WD-06). After a reset over RST and at power-on the line `boot start` is lost (on the breadboard every time), `boot repeat` follows approx. 4 s after the computer has connected again ([firmware README](firmware/README.md#output-on-the-serial-console), #236) |
| Build the watchdog | `src/watchdog` | `make` and `make size` |
| Unit tests of the watchdog logic and the check of its `pins.h` | `src/watchdog` | `make test` |
| Tests of the click prototype | `src/hmi_prototype` | `for f in tests/*_test.js; do node "$f" \|\| break; done` (Node.js, no installation) |
| Set the fuses of the watchdog, flash it | `src/watchdog` | `make fuses PORT=<port>` first on a new ATtiny, then `make flash PORT=<port>`: it flashes only if the fuses match (WD-09). Then unplug the Leonardo at once or take the ATtiny out: powered for more than approx. 2 min without heartbeats it locks itself (WD-02, WD-03, WD-06, WD-07), the pattern at PB0 (WD-08) or a new `make flash` (E244) clears it ([watchdog README](watchdog/README.md#flashing)) |

**avr-gcc and avrdude on the Mac** are not in the `PATH`: they come with the Arduino IDE, in `~/Library/Arduino15/packages/arduino/tools/avr-gcc/7.3.0-atmel3.6.1-arduino7/bin` and `~/Library/Arduino15/packages/arduino/tools/avrdude/8.0.0-arduino1/bin` (the version folders can change with an update of the IDE). Put both in front of the `PATH` before `make`, e.g. `export PATH=<both folders>:$PATH`.

**After a change to `sdkconfig.defaults`** delete `src/firmware/sdkconfig` before building: ESP-IDF generates it only when it is missing, an existing one keeps its old settings ([firmware README](firmware/README.md#layout)).

**Flashing** is done only by the user or with the user present: the ESP32 over USB only with the ATtiny out of its socket ([E114](../hardware_design/connection_table.md#b--main-switch-and-watchdog)), the ATtiny only in the Arduino as ISP, never in the circuit (WD-11). Before every flash command Claude asks in the chat whether the ATtiny is out, or sits in the Arduino. Claude Code also asks for a confirmation of every such command by itself, and of debugging over USB (`openocd`, `idf.py gdb`) and of burning eFuses and of every update over Wi-Fi (`curl … /update`) ([`.claude/settings.json`](../.claude/settings.json), `ask`).

## Done

A change in `src/` is done when the CI on its PR passes (workflow `CI`, check `ci`): it builds firmware and watchdog, runs their unit tests and runs the tests of the click prototype in `hmi_prototype/tests/`. Each part runs only when the PR changes it (or the workflow, for the prototype also `project/glossary.md`, for the firmware also `breadboard/` and `connections.json` of the assembly plan, for the watchdog also `connections.json`, `firmware/tools/gen_pins.py` and its requirements `watchdog.md`), on `main` everything runs. A PR that changes the connection table, the assembly plan or the soldering plan also runs `build.py --check` of both plans and checks that their generated files are current (#255, #452). Build warnings are errors. GitHub does not enforce this: the account has no branch protection for private repos, so the rule holds by itself: nothing goes to `main` directly, and no PR is merged before `ci` passes.

Claude reads the result itself before it reports “done”: `gh api "repos/Johannes-roth/paludarium/actions/runs?head_sha=<sha>"` shows the run of a commit, `…/actions/runs/<id>/jobs` its jobs and steps. The logs themselves are not reachable from claude.ai (the download leads to a host the sandbox does not allow): when a job fails there, repeat its commands from the table above in the sandbox.

## Review and merge

Who merges what is [E227](../project/decisions.md): a PR that changes only files in `src/` is merged by Claude itself, every other PR by the user. A PR that changes this file or `firmware/sdkconfig.defaults` belongs to the others: this file holds the rules for the merge, and FW-S09 rests on the settings of the firmware. Before Claude merges, in this order:

1. **`ci` passes** on the last commit (above).
2. **The reviewer has no open finding a) or b).** Start the subagent `pr-reviewer` ([`.claude/agents/pr-reviewer.md`](../.claude/agents/pr-reviewer.md)) with the PR number only, e.g. “Review PR #250.” Do not explain or defend the change: the reviewer must not know your reasoning. Fix every finding a) and b) in the same PR, wait for `ci` and start the reviewer a second time, fresh and again with the PR number only: it reads what the first round found in the PR description. If you think a finding is wrong, or one is still open after the second round, stop and put it to the user (E159 (4)). Without Claude Code (claude.ai) there is no subagent and Claude does not merge: the user starts the review in a fresh chat ([review](../project/review.md#part-3--review-of-a-pr)).
3. **The PR description says** what the review found and what was done about it (“Nach dem Review ergänzt”, findings c) included), which decisions Claude made within the concept (E190), and for `firmware/` and `watchdog/` which test proves which requirement and what the user should see on the breadboard.
4. **Merge with squash:** `gh api -X PUT repos/Johannes-roth/paludarium/pulls/<n>/merge -f merge_method=squash -f sha=<head.sha>`. With `sha` the merge fails if the branch changed after the review.

## When Claude stops and asks

Claude owns the code in `src/` (E227): it decides structure, names, tests and libraries without a safety role, and it restructures and cleans up, one step per PR (E126). It goes on without asking. A finished partial step, a long session or a question whose answer does not block the rest is no reason to stop. Claude stops and asks the user only before:

- **flashing, wiring** and every other step at the hardware (above),
- **a change to a requirement** of section S or of the watchdog, a protective measure, a limit that concerns the animals, a deviation from the concept, a library with a safety role (E159 (5)),
- **choosing a behavior the requirements leave open** in `firmware/` or `watchdog/` ([`.claude/rules/safety.md`](../.claude/rules/safety.md)),
- **costs:** an order, a paid service or plan.

A decision the code needs and that sets the behavior of the device gets an E number in [decisions](../project/decisions.md) (E159 (5)). The PR then changes the concept too, and the user merges it. What applies to a pure code PR from the documentation rules is in [doc_rules](../project/doc_rules.md#pure-code-prs).
