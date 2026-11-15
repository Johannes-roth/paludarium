---
type: review
status: current
description: Procedure of the technical review in four steps with the checklist by error classes, when steps are repeated, a reference to the documentation review, and who reviews a PR when, by the review subagent or in a fresh chat.
decisions: [E47, E107, E159, E188, E227]
---
# Review

*The checklists grow with it: Every time a new kind of error is noticed, it is added.*

Three kinds of review:

1. **Technical review:** Do the parts fit together? What happens if one of them fails?
2. **Documentation review:** Is the concept free of contradictions, current and understandable?
3. **Review of a PR:** Does a single PR do what its task asks, without errors?

When: The **big technical review** ran when all hardware components were settled, in all four steps, but with gaps. What it did not check or only roughly checked is a task each, caught up on before the respective step: Prio 5 and 6, only skimmed ([#229](https://github.com/Johannes-roth/paludarium/issues/229), [#233](https://github.com/Johannes-roth/paludarium/issues/233), [#234](https://github.com/Johannes-roth/paludarium/issues/234)), interference, moisture and heat, only checked qualitatively ([#230](https://github.com/Johannes-roth/paludarium/issues/230)), datasheets not read ([#231](https://github.com/Johannes-roth/paludarium/issues/231)), only estimated: the safe operating area of Q1 ([#193](https://github.com/Johannes-roth/paludarium/issues/193)) and the power supply in a short circuit ([#190](https://github.com/Johannes-roth/paludarium/issues/190)), and the fuse holder and X1 from the final check of the order list ([#139](https://github.com/Johannes-roth/paludarium/issues/139)). The **documentation review** comes at every milestone (e.g. hardware complete, before the breadboard, before the enclosure). Complete documentation reviews ran as B7 in the restructuring of the repo and after part C, before the first code (E107, E139, details in [log.md](../log.md)). Technical and documentation review are best done with a fresh eye, that is by someone without prior knowledge from the conversations: a separate Claude pass and, where possible, people with experience (e.g. the forum mikrocontroller.net).

---

## Part 1 · Technical review

### Why

Many errors arise at the **interfaces between parts**: Every part is correct on its own, only together they do not fit. When reading a parts list, they go unnoticed. Examples from the conversations of 22 and 23.10.2026:

- A main switch on the ground side would have sent currents through the signal lines into the ESP32 in an emergency ([watchdog_main_switch](../hardware_design/watchdog_main_switch.md)).
- The system diagram showed the fuse block **in front of** the main switch. Then a single switch would have had to switch several separately fused branches, which does not work ([power_supply](../hardware_design/power_supply.md), E48).
- The 10 A fuse in the Peltier branch probably does not blow in a short circuit, because the power supply switches itself off first. Only the datasheet of the power supply showed that ([power_supply](../hardware_design/power_supply.md), E48).
- According to the operating concept, maintenance mode was to stop “all pumps”, but according to the hardware the circulation pump was connected to the 5 V circuit without a switch. During a water change it would have run dry (E58). This was only noticed when the operating concept and the hardware were read side by side.

### Step 1 · Schematic instead of parts list

Every connection is drawn: from where, to where, which voltage, relative to which ground. First as a **connection table**, later as a schematic (KiCad, free). That is the step before the breadboard anyway. **Result:** [hardware_design/connection_table.md](../hardware_design/connection_table.md), with an additional column “Prio” (hardware priority from the [project_plan](project_plan.md)).

| From | To | Signal / current | Voltage | Relative to | Wiring | Remarks |
|---|---|---|---|---|---|---|
| *Example:* ESP32 GPIOx | BC547 no. 1, base (via 10 kΩ) | Enable main switch | 3.3 V | GND | Pin header | Pull-down at the base |
| *Example:* Main switch | F2 (10 A) | 12 V, up to 10 A | 12 V | GND | Screw terminal 5.08 mm | Wire 1.5 mm² |

The column **Wiring** sets for each connection how it is made on the EPLZON boards: pin header (signals, below approx. 3 A), screw terminal 5.08 mm (power paths) or soldered (E49, [enclosure](../industrial_design/enclosure.md)).

### Step 2 · Failure analysis per part (simplified FMEA)

The FMEA (*Failure Mode and Effects Analysis*) goes through, for every part, how it can fail and what happens then. Simplified here means: one row per part. If, for a dangerous consequence, the column “Who notices?” says **“nobody”**, a gap has been found.

**Not every gap needs a new measure.** Whether a measure comes in, which one, and when a residual risk is accepted instead is set by E159 in [decisions](decisions.md). This applies to all further steps of the review.

| Part | How can it fail? | What happens in the tank? | Who notices? | What protects? |
|---|---|---|---|---|
| *Example:* D4184 heater | Shorted (conducts permanently) | Heats without stopping | Firmware (temperature rises) | Main switch, fixed built-in heater thermostat (coarse, up to approx. 28.5 °C) |
| *Example:* Peltier branch | Short circuit | The whole device restarts, the power supply switches off briefly | Firmware (restart after enable, E48) | Main switch off at the restart, lockout after N attempts |

Failure modes to go through for every part: stays off · stays on · gives wrong values · hangs · loses its supply · cable disconnected or loose contact · short circuit.

**Result:** [hardware_design/failure_analysis.md](../hardware_design/failure_analysis.md), with a column “Rating” and a section “Common causes”. Decisions from it: E104, E105, V68, V69.

### Step 3 · Checklist by error classes

For every connection and every operating state. The basis is the [connection table](../hardware_design/connection_table.md), **first the connections and parts with Prio 1 and 2**, because they are ordered first (E107).

**Pass over the whole table, with gaps** (all priorities, user's wish): report in the archive under “[Funde aus Schritt 3](../archive/15_review_protokoll.md#funde-aus-schritt-3-28102026)” and “[Grenzen dieses Durchgangs](../archive/15_review_protokoll.md#grenzen-dieses-durchgangs-ehrliche-einordnung-28102026)”, decisions E108–E112 in [decisions](decisions.md). The boxes stay empty, the list applies to every further pass.

- [ ] **Ground and return currents:** Is a ground switched anywhere? Where does the current flow when a part is unpowered but still has signal lines?
- [ ] **State changes:** What happens at power-on, boot, crash, reset, power-off, firmware update? What do the pins do in each of these phases?
- [ ] **Safe state per load:** Is “off” really the safe state for every load? Life support (e.g. the circulation pump, E58) can be the exception.
- [ ] **Operating modes against hardware:** Can the hardware do everything a mode promises (e.g. “maintenance stops all pumps”)? Does every load that a mode is meant to switch have a switch?
- [ ] **Voltage levels:** 3.3 V against 5 V against 12 V. Does every input recognize the level reliably? Does every input tolerate the highest voltage that can be present?
- [ ] **Open inputs:** What happens if an input is left open (pin high-impedance, cable disconnected)? Is the state safe then?
- [ ] **Inrush currents and voltage dips:** motors, capacitors, Peltier. Can an inrush current reset the ESP32? Can the charging current of the capacitors behind a switch make the power supply switch off (soft start, E48)?
- [ ] **Current rating:** plugs, socket headers (mostly only 3 A), wiring, copper traces, fuse holders (some only 6.3 A). Everything **in front of** the branch fuses must withstand the maximum current of the power supply (20 A, E49).
- [ ] **Order of switches and fuses:** Does every fuse sit so that it really protects only its branch? Can a common switch behind it still switch separate branches at all?
- [ ] **Blowing of the fuses:** Does enough current flow in a short circuit for the fuse to blow before the power supply switches itself off (hiccup mode)? What happens to the rest of the device otherwise?
- [ ] **Restart loops:** Can a fault make the device restart again and again without anyone counting (watchdog, short circuit, crash when a load is switched on)?
- [ ] **Heat:** What gets warm? Is there air? Is a heat sink needed?
- [ ] **Humidity, fog, condensation:** Where can water go? Does condensation run away from the electronics?
- [ ] **Plugs that can be mixed up:** Can something be plugged in the wrong way round or into the wrong socket?
- [ ] **Interference:** motors, ultrasound, Wi-Fi, PWM next to sensitive sensor lines?
- [ ] **Independence of the safety layers:** Do two safety layers secretly depend on the same part (same supply, same bus, same firmware)?
- [ ] **Datasheet of the supply:** How does the power supply behave on overload and short circuit? Does that fit the fuses and the firmware?
- [ ] **Replaced parts:** If a part was replaced (in [decisions](decisions.md) “Replaced by”, “Changed by”), another part may have been chosen because of the old one (voltage, current, pins, space). Does it still fit the new one?
- [ ] **Availability:** Is a part being discontinued? Is there a replacement type? Avoid SMD parts (tiny parts that are soldered onto the surface of the board, hard to solder by hand). Is it easy to buy (E49)?

### Step 4 · Second look from outside

Someone who did not help write the concept checks the connection table and the failure analysis.

**Pass with gaps:** findings and limits in the archive in “[Schritt 4 · Zweiter Blick von außen (29.10.2026)](../archive/15_review_protokoll.md#schritt-4--zweiter-blick-von-außen-29102026)”, improvements in “[Review von PR #23](../archive/15_review_protokoll.md#review-von-pr-23-29102026)”. The failure analysis was checked by a second look of its own: “[Zweiter Blick auf die Ausfallanalyse (31.10.2026)](../archive/15_review_protokoll.md#zweiter-blick-auf-die-ausfallanalyse-31102026)” in the archive.

### When steps are repeated

Question from the user of 28.10.2026: What has to be done if a part is added or replaced later?

- **Equivalent replacement** (same task, different type): compare the datasheets (voltage, current, levels, pins, heat), go through the check item “Replaced parts”, adjust the connection table and run `build.py`.
- **New part or new function:** steps 1 to 3 for the affected area, that is connections in the connection table, rows in the failure analysis and the checklist. Step 4 only if the change comes after the second look and a function is added.
- In both cases, update the [order list](../hardware_design/procurement/order_list.md) afterwards.

---

## Part 2 · Documentation review

### Rules

The rules for the documentation are in [project/doc_rules.md](doc_rules.md). The review checks whether they are followed.

### Checklist

The checklist for the documentation review is in [project/doc_rules.md](doc_rules.md), right next to the rules it checks (E127).

---

## Part 3 · Review of a PR

Whoever wrote something overlooks their own errors. So a PR is reviewed without prior knowledge: by a Claude that has not seen the conversation that produced it.

- **Who and when:** before Claude merges a PR that changes only code in `src/`, the subagent `pr-reviewer` reviews it ([`src/CLAUDE.md`](../src/CLAUDE.md#review-and-merge), E227). A subagent is a second Claude that the first one starts for one task, with a fresh context of its own. For every other PR the user starts a review when a second look is wanted ([working_with_claude](working_with_claude.md#review-of-a-pr-and-who-merges)): in Claude Code with the subagent, on claude.ai in a fresh chat.
- **Procedure and report:** [`.claude/agents/pr-reviewer.md`](../.claude/agents/pr-reviewer.md), the one place for both. In Claude Code the file is the instruction of the subagent, in a fresh chat Claude reads it and follows it. The reviewer changes nothing, pushes nothing and merges nothing. Claude Code reads the file at the start of a session: a PR that changes it is reviewed in a new session, otherwise the old version reviews it.
- **The findings:** the author works a) and b) into the same PR as in rule 8 of [doc_rules](doc_rules.md), runs the checks again and extends the PR description with “Nach dem Review ergänzt”. After a review in a fresh chat this starts when the user says “Arbeite die Funde ein”, and the review chat does it. A finding that reopens a decided point goes through E159 (3). What is still open after the second round goes to the user (E159 (4)).
- **The procedure grows** like the checklists above: if an error gets past a review and shows up later, its kind is added to step 4 of the procedure.

---

## Reports and findings

The findings and reports of the reviews from 22.10. to 12.11.2026 are in the [archive](../archive/15_review_protokoll.md): technical review steps 1 to 4 with the limits of each pass, the reviews of PR #20 and #23, order and final check, the second look at the failure analysis (AA-01 to AA-18), restructuring part A, the README review, the hardware review before Prio 2 (11.11.2026) and the review of the requirements of D1b to D1d (12.11.2026). What is still open from them is in [open_questions](open_questions.md), “Review”, new findings that are not unambiguous go there too (rule 8 in [doc_rules](doc_rules.md)).
