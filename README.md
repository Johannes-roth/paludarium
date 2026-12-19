# Paludarium

A smart nano paludarium: a control unit around a DOOA System Terra 30 that controls temperature, refilling, CO2, fertilizer and fog on its own, with its own web app and a connection to Apple Home.

Where the project stands and what comes next: [`project/overview.md`](project/overview.md#where-the-project-stands), “Where the project stands”.

## Where things are

| Folder | Content |
|---|---|
| [`project/`](project/) | Project overview with the guiding principles, the system at a glance and where the project stands, glossary, decisions, open questions, project plan, review, rules for the documentation and working with Claude, and the [change log](project/log.md) (what changed when, newest on top). **Start here: [`project/overview.md`](project/overview.md)** |
| [`hardware_design/`](hardware_design/) | Parts, power supply, watchdog and main switch. [Connection table](hardware_design/connection_table.md) (pins, connections, part values) with the interactive [assembly plan](hardware_design/assembly_plan/README.md) generated from it, the [soldering plan](hardware_design/board_layout/README.md) per perfboard, [failure analysis](hardware_design/failure_analysis.md). Later the schematic. Procurement is in [`procurement/`](hardware_design/procurement/): [order list](hardware_design/procurement/order_list.md), the next [order for the connections of the boards](hardware_design/procurement/order_board_connections.md), the [order Prio 5 and 6](hardware_design/procurement/order_prio5_6.md), [price matrix](hardware_design/procurement/price_matrix.md) and Octopart exports |
| [`software_design/`](software_design/) | What the software should do, only the concept: architecture, firmware, platform, Apple Home, and the [requirements](software_design/requirements/) per component (ID, criterion, stage), which the code names by their ID |
| [`ux_design/`](ux_design/) | Operation on the device, interaction concept, sound design, alarms |
| [`industrial_design/`](industrial_design/) | Enclosure and cable routing, reservoirs, the tank |
| [`archive/`](archive/) | Completed reviews, models, market overviews, derivations. Read only when someone asks for it |

What is in a file is shown by the `description` at the top of the file (frontmatter, on GitHub a small table above the text). There is no `index.md` per folder ([doc_rules](project/doc_rules.md#overview-without-indexmd), E132).

The folders ending in `_design` describe the design: what is built and why. The code is in the root folder `src/` (E133), the rules for working there in [`src/CLAUDE.md`](src/CLAUDE.md). In it:

| Folder | Content |
|---|---|
| [`firmware/`](src/firmware/README.md) | Firmware for the ESP32-S3, a skeleton since D3b |
| `watchdog/` | Program for the ATtiny85 (external watchdog), a skeleton since D3b |
| `breadboard/` | Test sketches for the breadboard (Arduino), e.g. the [display test](src/breadboard/display_test/README.md) |
| [`backend/`](src/backend/README.md) | Backend of the platform, code from software Prio 3 |
| [`web/`](src/web/README.md) | Web app (PWA), code from software Prio 3 |
| [`shared/`](src/shared/README.md) | Interfaces between device, backend and web app (message formats, API), with the first code that sends a message |
| [`hmi_prototype/`](src/hmi_prototype/README.md) | Click prototype of the operation on the device in the browser (E220), exists since 12.11.2026 |

## Versions

- The tag **`stand-2026-10-26`** marks the concept as it came into the repo from the claude.ai project on 26.10.2026. Whoever wants to know what has changed since then, for example through the review, compares with this state.
- Bigger changes to the concept go through a branch of their own and a pull request, so that every cut is visible before the merge.

## For Claude

Project context and working rules for Claude Code are in [`CLAUDE.md`](.claude/CLAUDE.md), for work in `hardware_design/` also in [`hardware_design/CLAUDE.md`](hardware_design/CLAUDE.md), for the code in [`src/CLAUDE.md`](src/CLAUDE.md). The check scripts for the repo (links, E137, E188) are in [`.github/tools/`](.github/tools/README.md). The setup for Claude Code is in `.claude/`: the safety rules for firmware and watchdog ([`rules/safety.md`](.claude/rules/safety.md)), the review subagent ([`agents/pr-reviewer.md`](.claude/agents/pr-reviewer.md)) and the confirmation before flashing (`settings.json`).
