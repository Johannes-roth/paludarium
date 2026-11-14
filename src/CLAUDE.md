# CLAUDE.md for `src/`

Project context for Claude in `src/`, the code. Claude Code loads this file when it works here, the [CLAUDE.md in the root folder](../CLAUDE.md) still applies.

## Where to find what

- **What the code must do:** the requirements in [`software_design/requirements/`](../software_design/requirements/), one file per folder here (`firmware.md` for `firmware/`, `watchdog.md` for `watchdog/`). The code names the ID at every constant and check, every test names it in its name (`FW_L09_…`, `WD_10_…`, E225).
- **How and why:** the concept in [`software_design/`](../software_design/), pins only in the [connection table](../hardware_design/connection_table.md).
- **Folders:** `firmware/` (ESP32-S3, ESP-IDF v6.0.2, E221), `watchdog/` (ATtiny85, avr-gcc, E222). In both the logic is separate from the hardware and builds on the computer: `firmware/components/logic/` and `watchdog/logic/` use no register and no ESP-IDF header, `firmware/main/` and `watchdog/main.c` connect them to the hardware (E225). `backend/`, `web/` and `shared/` follow with software Prio 3.
- **Output on the serial console:** the fixed format is in the [firmware README](firmware/README.md#output-on-the-serial-console) (FW-L09).

## Commands

| What | Where | Command |
|---|---|---|
| Unit tests of the firmware logic | `src/firmware/test` | `cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure` |
| Build the firmware | `src/firmware` | `idf.py build` (after `. $IDF_PATH/export.sh`) |
| Flash the firmware and read the console | `src/firmware` | `idf.py -p <port> flash monitor` |
| Build the watchdog | `src/watchdog` | `make` and `make size` |
| Unit tests of the watchdog logic | `src/watchdog` | `make test` |
| Set the fuses of the watchdog, flash it | `src/watchdog` | `make fuses PORT=<port>` first on a new ATtiny, then `make flash PORT=<port>`: it flashes only if the fuses match (WD-09) |

**After a change to `sdkconfig.defaults`** delete `src/firmware/sdkconfig` before building: ESP-IDF generates it only when it is missing, an existing one keeps its old settings ([firmware README](firmware/README.md#layout)).

**Flashing** is done only by the user or with the user present: the ESP32 over USB only with the ATtiny out of its socket ([E114](../hardware_design/connection_table.md#b--main-switch-and-watchdog)), the ATtiny only in the Arduino as ISP, never in the circuit (WD-11).

## Done

A change in `src/` is done when the CI on its PR passes (workflow `CI`, check `ci`): it builds firmware and watchdog and runs their unit tests. Build warnings are errors. GitHub does not enforce this: the account has no branch protection for private repos, so the rule holds by itself: nothing goes to `main` directly, and no PR is merged before `ci` passes.

Claude reads the result itself before it reports “done”: `gh api "repos/Johannes-roth/paludarium/actions/runs?head_sha=<sha>"` shows the run of a commit, `…/actions/runs/<id>/jobs` its jobs and steps. The logs themselves are not reachable from claude.ai (the download leads to a host the sandbox does not allow): when a job fails there, repeat its commands from the table above in the sandbox.
