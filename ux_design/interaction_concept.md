---
type: topic
status: current
description: "Interaction concept with the encoder: control element, pages in the carousel, focus and press, preselection, alarms during operation, home, maintenance and component test, stopping an action and sounds."
decisions: [E56, E57, E59, E60, E61, E62, E63, E64, E65, E66, E175, E176, E177]
---
# Interaction concept (E59–E66)

The models were devices without mouse and touch: above all the **Nest thermostat** (rotatable ring, the whole device can be pressed, no physical button, always only one thing on the screen), also the iPod Classic, game consoles and the first BMW iDrive. The analysis of these models (Nest, iPod, Apple Watch, Surface Dial) is in the archive ([16](../archive/16_vorbilder_drehbedienung.md)), the suggestions derived from it as open questions in [open_questions](../project/open_questions.md). The encoder sits on the top of the enclosure (E67). The concept is revised on drafts and in a click prototype in the [HMI work package](../project/project_plan.md#hmi-work-package).

## Control element (E59)

**One rotary encoder with press function, no physical buttons, two gestures:**

| Gesture | Effect |
|---|---|
| Turn | Moves the focus one station on, one detent is one step. In the dark: only wakes |
| Short press | Triggers the button that currently has the focus. If no button has the focus, nothing happens |

- **No long press.** Back works via the entry “Back” at the left end stop or by walking away (E64). That way a press can already react when it is pushed down. The long press stays unassigned in reserve (V42).
- If the prototype shows that physical buttons are missing (V43), they would need a second MCP23017. On the first one no pin is free (E108).
- Chosen is an Elma E33 with IP68 (E68), ordered with 32 detents (E120, details in [encoder](../hardware_design/display_and_controls/encoder.md)). “Hard left” then needs a whole revolution, or the firmware converts it. The sound per detent (E66) plays 32 times per revolution.

## Pages: one thing per page (E60)

There is no dashboard and as far as possible no lists, but always **one thing per page**. The pages lie side by side in rows, at most two levels deep (the info lies one level deeper for now, open in [open_questions](../project/open_questions.md), “Mental model of the navigation”).

```
Level 0  Idle (dark, breathing pixels) · during maintenance: maintenance page

Level 1  Carousel
         |◀ [Alarm/Warning] [Lockout] [ATO error] [Maintenance] [Action running] · Temperature · Conductivity · … · Menu ▶|
            └─────────────────── appear only when needed ────────────────────┘                                     always at the far right

Level 2  Menu           |◀ Back · Fog · Refill · Fertilize · Start maintenance · Info ▶|
         Component test |◀ Back · Heater · Peltier · Fogger · ATO pump · Fertilizer · CO2 · Circulation pump · Leak sensor · Self-test ▶|   (via “Test” on the maintenance page)

Level 3  Info           |◀ Back · Connections · Firmware and uptime · Last restart ▶|
```

**End stop instead of a circle:** Every row has a beginning and an end. At the end it does not go on, a sound of its own and a short bounce of the page show the end stop. This way much works blind:
- **Hard left** always means in the carousel: the most important thing. In menu and component test: “Back”.
- **Hard right** always means in the carousel: menu, no matter how many special pages are there at the moment.

There is no status page “Humidity”, the device has no humidity sensor (user).

**Special pages** appear only when needed, always at the left and ordered by importance. They push the status pages along, the menu stays at the end stop.

**Pagination:** While turning, a row of dots appears (as on the iPhone) and fades out again after a second or two. Special pages carry their color in the dot (red for alarm, maintenance color for maintenance), the menu gets a shape of its own, e.g. a small dash. Details open ([open_questions](../project/open_questions.md)).

## Focus and press (E61)

Turning moves a **focus** through a chain in which pages and buttons are equal stations, like the tab order on the web:

```
… Temperature → Alarm “Temp. high” → [Seen] → [Option 2] → Maintenance → [+30 min] → [End] → [Test] → …
                └ you arrive on the page: text and buttons visible, none selected yet
```

The pagination counts only pages, the buttons are intermediate stations.

- **What a press does is always shown as text on the matrix.** No gesture has an invisible meaning, not even for the alarm.
- **No popups.** Buttons sit directly on the page. The safe option is “do nothing”: keep turning or walk away. That is why there is no need for buttons like “Keep running” or “Cancel” (V41).
- **Functions sit at their object**, not in the menu (V45):

| Page (appears only when needed) | Buttons |
|---|---|
| Alarm or warning | “Seen”, a second button only where the alarm catalog needs one, e.g. “Stop fogger” at the leak (E175) |
| Watchdog lockout, text “Watchdog does not enable” (E195) | “Re-enable” |
| ATO error (limit per refill operation, sensor 2 or implausible sensors, [FW-S46](../software_design/requirements/firmware.md#fw-s46)) | “Re-enable” |
| Maintenance active, with countdown | “+30 min”, “End”, “Test” |
| Action running, with remaining time | “Stop” |

The menu therefore never changes: Fog, Refill, Fertilize, Start maintenance, Info.

## Preselection only after your own input (E62)

**If a screen is the direct result of your input, its first real entry has the focus. Everything that appears by itself or that you are just walking up to comes without a selection.**

| Situation | Who triggered it? | Preselection |
|---|---|---|
| Waking up | You, but blind | No. The first input only wakes |
| Alarm appears, also in the middle of operating | The device | No |
| Maintenance is running out, advance warning (E56) | The device | No |
| Automatic fog session starts | The device | No |
| Menu, component test or info opened | You | Yes, the first real entry. “Back” is to its left, but never has the focus |

In the operating flow the attention is already there, then the preselection saves a step. Whoever is just walking up, possibly in panic or half asleep, should not trigger anything with one press that they have not read yet.

**The first input in the dark only wakes.** It does not turn pages and triggers nothing, you first see the most important page. A press exactly during the fade-out still counts as “awake”, otherwise the device seems to have swallowed it.

**Cost:** Acknowledging is not a single press but turn and press. Whether that works when half asleep is checked by the prototype ([open_questions](../project/open_questions.md#test-early-on-the-prototype)).

## Alarms during operation: never snatch away (E63)

If an alarm or the advance warning of maintenance appears while you are operating, **the display stays on the current page**:
- The sound shows that something is going on, the pagination shows red where.
- The way there is always the same: **hard left**. From the menu: “Back”, then hard left.

Whoever is not operating at the moment is not snatched away anyway: After the timeout the device is home, at the next wake-up the alarm page is the first thing there.

Why this works: **On the device seconds never count.** Everything that has to be fast, the device does itself (main switch, watchdog, run-time limits, built-in heater thermostat, E6, E7). Alarms to humans concern situations that develop over minutes or hours, and the reaction is mostly physical (pull the plug, wipe up water).

**Acknowledging:** On the alarm page there is a button “Seen” (working title, same word as in the web app). “End alarm” would be wrong because acknowledging does not end the problem (E16). **Acknowledging changes only the sound, never the information:** Sound and escalation stop, the page stays with the same text until the value is normal again. Only the button changes.

## Home and timeout (E64)

- After a few seconds without input the device returns **home**. That takes care of most ways back: wake it, look at it, walk away.
- **Home** is normally the dark idle state. **During maintenance it is the maintenance page** with the countdown, the display then does not go to the idle state.
- **The running maintenance is visible everywhere**, on every page and in the idle state. It suppresses the matching alarms (E124), whoever forgets it relies on a monitoring that is currently partly off. How it is displayed is open: frame, line or blinking dot ([open_questions](../project/open_questions.md)).
- Whoever leaves the maintenance page, e.g. to look at the temperature, **does not end the maintenance**.

## Maintenance and component test (E56, E65)

**Maintenance page:** Countdown and the buttons “+30 min”, “End” and “Test”.

**Advance warning before the end (E56):**
- **Shortly before the end** ([FW-O08](../software_design/requirements/firmware.md#fw-o08)) a soft sound comes, the maintenance page shows the countdown.
- **Nothing is preselected.** Whoever wants to keep working turns to “+30 min” and presses. To end you do not have to do anything, it happens after the advance warning anyway. “End” is for whoever is done and does not want to wait.
- Whoever is operating another page at the moment is not pulled over there (E63).
- **Without a reaction** the maintenance ends as planned, after that the push notification for the entries comes (E55).
- **Extending works any number of times**, each time with a new advance warning. The expiry time as protection against forgetting stays in place (E17).
- **The advance-warning tone always comes**, also with interaction sounds switched off and in quiet hours. It belongs to the deliberately started maintenance.
- Extending and ending also work in the web app (E50).

**Component test (E65, E176, E177):** “Test” on the maintenance page opens a row with **one page per part**. Each page shows the sensor on which you see the effect, and a button to switch on and off:

| Part | Value on the same page |
|---|---|
| Heater | Water temperature. The circulation pump runs along (E177) |
| Peltier (from stage 3) | Water temperature. The circulation pump runs along (E177) |
| ATO pump | Level sensor wet or dry |
| Fertilizer pump | No sensor. One press pumps exactly one daily dose, then it stops by itself (E177) |
| Fogger, CO2 valve, circulation pump | No suitable sensor, you look (fogger: E65) |
| Leak sensor | Wet or dry. Tested with a wet finger (E178) |
| Self-test | The full self-test of the main switch with reset via Q4 (E143) |

- **The protective cut-offs stay active** (E176), e.g. the heater only while the circulation pump runs, the ATO pump stops at sensor 2. If a cut-off keeps a part off, its page says why.
- **A leak and faults of the device** are also reported in the component test (E124).
- **Whoever leaves the page switches the part off.** This way at most the part on the visible page runs (plus the circulation pump at heater and Peltier), and nothing keeps running raw that you can no longer see.
- **As long as a part is on, the display does not go home** (E176). Otherwise the timeout would switch the heater off before the temperature moves.
- The component test ends at the latest with maintenance mode.
- Whether parts can be combined freely is open ([open_questions](../project/open_questions.md)).

## Stopping an action (E57)

- As long as an action is running, there is a page of its own in the carousel with icon, remaining time and the button “Stop”, e.g. fog cloud and “3:20”.
- Applies to manually triggered actions and to a **running automatic fog session**. This one session is dropped, the next one comes as usual. Typical case: You stand in front of the tank, take a photo, and the scheduled fog session starts.
- **Not** for heating, cooling, ATO and CO2. Whoever wants to intervene there uses maintenance mode.
- Aborted amounts are not made up (E9): An aborted fertilizer dose stays a half dose, an aborted refill is made up by the ATO at the next regular run.
- Stopping also works in the web app (E50).

## Sounds as a navigation aid (E66)

- One sound per detent when browsing.
- A different sound at the end stop, it replaces the end stop you can feel, which the encoder does not have.
- A click when a button is triggered.

They count as interaction sounds (see [sound_design](sound_design.md)). Elaboration in the sound design ([open_questions](../project/open_questions.md)).

## Open points

The open questions on the interaction concept are in [open_questions](../project/open_questions.md) under “Operation on the device”. They are decided in the [HMI work package](../project/project_plan.md#hmi-work-package).
