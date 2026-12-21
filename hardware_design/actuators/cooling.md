---
type: topic
status: current
description: Cooling and Peltier heating with the converted DYT AQ-75C, with the device, cooling capacity, plan, electrics, the review of its connections (#234), heating by reversing the polarity, mechanics and installation location.
decisions: [E40, E97, E98, E106, E162, E273, E279, E280, E281, E282]
---
# Cooling and Peltier heating: DYT AQ-75C (converted)

*Ordered as the Zensui KAKErU at Amazon.co.jp (user, 20.12.2026), delivery announced for 31.12.2026 ([order Prio 5 and 6](../procurement/order_prio5_6.md)). It is converted and tested in the workshop along with the other parts (E282, stage 3 in the [project_plan](../../project/project_plan.md)), at the tank it is needed before summer. The power supply, fuse, wiring and enclosure are designed for it from the start, though.*

## The device

| Property | Value |
|---|---|
| Manufacturer | Dun Yu Technology Co., Ltd. (**DYT**), Taiwan, dunyutech.com |
| Model | **AQ-75C** “Snap on! Aquarium Chiller” `[nameplate]` |
| Japanese name | **KAKErU (カケル)**, sold by Zensui (ゼンスイ株式会社), Japan. Apparently the same device under a different brand: also 75 W, Peltier, hang-on unit for small tanks, similar dimensions (22 × 10 × 22.5 cm, 1.3 kg) `[Zensui]`. Japanese product page under [Sources](#sources). **Nameplate of the KAKErU** (screenshot checked by the user, 20.12.2026): rated voltage AC 100 V, 50/60 Hz, rated power 75 W, made in China, maker named is Zensui, not DYT; “12VDC” is molded into the housing above it. The AC 100 V belong to the supplied adapter (in Japan the set is labeled), the device itself runs on 12 V DC `[KAKErU nameplate]` |
| Supply | **12 V DC, 75 W** `[nameplate]`, so approx. 6.3 A. The 75 W of the KAKErU nameplate probably apply at the outlet, adapter included, so at 12 V it likely draws a bit less `[estimate]`. The planning keeps 6.3 A |
| Original power supply | KSPOWER KS150DU-1201000, 12 V / 10 A, DC barrel connector center plus `[nameplate]`. The adapter of the KAKErU takes **AC 100 V only** (output 12 V / 10 A, [listing at wowma.jp](https://wowma.jp/item/676697320)) and cannot be used in Germany. Not used anyway |
| Principle | Hangs over the tank rim. The cold side of the Peltier element cools **4 stainless steel pipes that dip directly into the tank water**. No hose to the outside, no extra pump, the water stays in the tank |
| Warm side | Finned heat sink with a fan (approx. 120 mm, behind a grille with a dust filter), ventilation slits on the sides |
| Original controls | 7-segment display, 3 physical buttons (target temperature), socket for a temperature probe in the tank |
| Connections | 12 V DC barrel connector, above it a smaller round socket for the probe |
| Application range | According to the manufacturer for tanks under 30 L, fresh and salt water |
| Running time | Design rule: the cooler should switch off **within 2 hours**, ideally within 1 hour in summer. No protective cut-off `[Zensui, email]`. Details under Cooling capacity |
| Heating function | **None.** Cooling only, a heating version is not planned `[DYT, email]` `[Zensui, email]`. Details under “Heating by reversing the polarity” |
| Contact | DYT: Michael Wang, michael_wang@dunyutech.com, replies in English. Zensui: contact form at zensui.co.jp, category “その他”, replies in Japanese. Both replied on 26.10.2026, DYT a second time on 28.10.2026 |
| Source | Singapore approx. €156, Taiwan approx. €130 (as of 08/2026, plus shipping, customs, import VAT). The Taiwan version ships with a 110 V power supply. **That does not matter to us**, since we do not use it anyway. There is no distribution in the EU: DYT has distribution partners in several countries, but no contracts yet with EU countries, and is working on it `[DYT, email 28.10.2026]` |

## Cooling capacity

*Two manufacturer figures for the same device, no own measurements. The drop is always to be understood relative to room temperature: the device does not cool to a fixed temperature, but by a difference that depends on the amount of water and the room temperature `[DYT shop notes]`.*

**Figure from DYT (datasheet, AQ-75C)**

| Water amount | Drop |
|---|---|
| 10 L | 8 °C |
| 20 L | 6 °C |
| 30 L | 4 °C |

Reference conditions (room temperature, cover, circulation) are not stated in the datasheet. The datasheet names 30 L as the upper limit for the 75 W model.

**Figure from Zensui (KAKErU)**: highest reachable water temperature, each with a cover. In parentheses the drop calculated from it.

| Room temperature | Tank (W × D × H) | With submersible pump or internal filter | With external filter (1 L content) |
|---|---|---|---|
| 30 °C | 30 × 18 × 24 cm | 22 °C (−8 °C) | 24 °C (−6 °C) |
| 30 °C | 30 × 30 × 30 cm | 23 °C (−7 °C) | 25 °C (−5 °C) |
| 30 °C | 45 × 30 × 30 cm | 24 °C (−6 °C) | 26 °C (−4 °C) |
| 35 °C | 30 × 18 × 24 cm | 27 °C (−8 °C) | 29 °C (−6 °C) |
| 35 °C | 30 × 30 × 30 cm | 28 °C (−7 °C) | 30 °C (−5 °C) |
| 35 °C | 45 × 30 × 30 cm | 29 °C (−6 °C) | 31 °C (−4 °C) |

- Zensui calls the values **guidelines, not a guarantee.** The installation situation and other devices running at the same time can change the performance. From 45 cm tank width, Zensui recommends stronger coolers (ZC, ZR, ZTK series).
- **The two sources do not quite match.** A tank of 45 × 30 × 30 cm nominally holds approx. 40 L. Zensui states a 6 °C drop for that, DYT names only 4 °C at 30 L. The more cautious DYT values apply for the planning.
- **Our own tank** has approx. 12 L of real water volume ([paludarium](../../industrial_design/paludarium.md)) and so lies between the rows 10 L (8 °C) and 20 L (6 °C), i.e. approx. 7–8 °C by DYT `[estimate]`. Hence the reference measurement before the conversion (see Plan, step 1).
- According to DYT, the performance drops if something blocks the air behind the fan or the pipes dip in less deep. Both need to be kept in mind for our own enclosure.

**Continuous running time** `[Zensui, email 26.10.2026]`

- The product page requires choosing the target temperature so that the cooler does not run longer than 2 hours without a pause. According to the email, that applies **to all Zensui coolers**, not just the KAKErU, so also to compressor units.
- **Reason:** from 2 hours of running time, the strain on the device becomes high.
- **It is a design rule, not a cut-off.** There is no protective device, the unit keeps running. What is meant: choose the cooler so that it brings the water to the target temperature within at most 2 hours.
- **Ideally:** in summer it cools down within 1 hour and switches off.
- This rule is not in the DYT material or in the shop notes.
- **For our own tank** (approx. 12 L, near the smallest table row) the rule is probably easy to meet. During the reference measurement (Plan, step 1), note down the running time per cooling cycle on a warm day.
- Our own firmware logs the running time and neither warns nor pauses (E162).

## Plan

1. **Before disassembling it, run it once in original condition:** let it run at the test tank in the workshop (approx. 12 L, E282) and record as a reference how far below room temperature it cools, how loud it is and how much current it draws. **Power supply for it:** the KAKErU adapter takes AC 100 V only. Use a 12 V supply with at least 7 A, barrel plug center plus, bought once the socket of the device is measured (5.5 × 2.1 or 5.5 × 2.5 mm, [order Prio 5 and 6](../procurement/order_prio5_6.md), “Later”), or the GST220A12 on hand with an adapter cable from its 4-pin DIN plug.
2. **Remove the original controller** (board with display, physical buttons and probe input). The display and the probe are dropped, the matrix and the DS18B20 take over.
3. **Peltier element on a D4184 and a polarity relay** (E273): the D4184 switches it on and off, the relay swaps its poles for heating. According to the stage plan, heating comes only in stage 4. In stage 3 the converted device at first runs only as a cooler, the relay stays unpowered ([project_plan](../../project/project_plan.md)).
4. **Replace the fan with a Noctua** (at 120 mm: NF-A12x25 PWM), controlled via PWM from the ESP32, speed (tach) monitored.
5. **Install the cold block with pipes, Peltier element and heat sink in our own enclosure,** together with the rest of the electronics.

Reverse engineering is not needed in the strict sense: the original controller is replaced, not rebuilt. We only need to find out what is connected to the Peltier element, the fan and any protective components.

## To find out when opening

Results from opening the device. The open points, together with the reference measurement of step 1 of the plan, are in issue [#141](https://github.com/Johannes-roth/paludarium/issues/141), their results come here.

- [x] **Does the original controller limit the running time?** No. According to Zensui there is no protective device, the unit keeps running (email 26.10.2026).

## Electrics

- **A D4184 (M5)** on the 12 V rail behind the main switch switches the Peltier element on and off, in both directions (E97, E273). Its own fuse (value under “Fusing” in [power_supply](../power_supply.md)), wiring for at least 7 A continuous. 75 W per the nameplate matches the 6.5 A for the Peltier element and the fan in the section “Current demand” ([power_supply](../power_supply.md)).
- **Polarity relay K1** between M5 and the Peltier element (E273): an Omron G2RL-2 with two changeover contacts (8 A each), soldered on a small screwed breakout board with screw terminals, like a module. **Unpowered it cools,** energized the poles are swapped and it heats. Its coil is switched by a BC547 (Q14) on the same breakout, driven from GPA4. Heating needs both K1 energized and M5 on. The relay switches only while M5 is off (pause below), so its contacts never break current and hardly wear. Pins and wiring in the [connection table](../connection_table.md) (G38, G39, G43, G45, G46).
- **Fan:** 12 V from the same branch, ground permanently to GND, never to the Peltier switch. PWM via a transistor, because the fan internally pulls its PWM input up to as much as 5 V (E98).
- **Peltier element only on/off with hysteresis, not dimmed via PWM** (V20). Fast thermal cycles wear out the element.
- **A pause before every direction change,** of a few minutes: M5 off, then K1 switches, after the pause M5 on again. Abrupt reversal suddenly flips the temperature gradient and stresses the solder joints in the element.
- **Continuous running time:** the original controller does not limit it, the 2 hours are a design rule (see Cooling capacity). Our own firmware only logs the running time per cooling cycle, without a warning or a pause of its own. If the water gets too warm, the temperature warning informs (E162, V89).
- **The fan runs as long as the Peltier element is on,** in both directions, and runs on briefly after that. The controlled variable is the heat-sink temperature ([FW-C05](../../software_design/requirements/firmware.md#fw-c05)). **After the run-on it stays off,** even if the heat sink is warm: only this way does a hot heat sink reveal a Peltier element that is running unintentionally (E106).
- **Heat-sink sensor:** a DS18B20 at the heat sink. Supplies the controlled variable for the fan and cuts off on overtemperature (e.g. fan failed). If the Peltier element should be off and the heat sink gets hot anyway, its switch is stuck: then the firmware switches off the main switch (E106). In heating mode it also detects a heat sink that is too cold (condensation, see below).
- **Diagnosis:** Peltier element on, tach reports standstill → off ([FW-S38](../../software_design/requirements/firmware.md#fw-s38)). In heating mode a water temperature that hardly rises gives the warning “Heating has no effect” ([FW-D02](../../software_design/requirements/firmware.md#fw-d02), pattern E10). Cooling has no time window of its own, the temperature warning informs (E162, E168).

## Review of the connections (#234)

Steps 3 and 4 of the technical review ([review](../../project/review.md), “When steps are repeated”) for Peltier, fan, heat-sink sensor and polarity relay (F09, G37–G47, G51, X23, X34, X35, X37), caught up on 19.12.2026 (issue [#234](https://github.com/Johannes-roth/paludarium/issues/234)). The failures are FG20–FG23, FG43–FG49, FF04 and FF21–FF23 in the [failure analysis](../failure_analysis.md). **No part is missing from the order** except thermal paste and a clamp for the sensor ([order Prio 5 and 6](../procurement/order_prio5_6.md), “Later”).

| No. | Finding | Rating |
|---|---|---|
| R6-01 | **Swapped Peltier leads heat the water, already in stage 3** (second look). The firmware “cools”, the water gets warmer, so the Peltier never switches off. Above 27 °C the main switch stays on, because cooling is running (FW-S33), only the alarm is left (FG47) | accepted in stage 3 with the function test at the first run and after every work on the leads (G45, E280, issue [#472](https://github.com/Johannes-roth/paludarium/issues/472)). The plausibility check in the firmware comes in stage 4 (issue [#454](https://github.com/Johannes-roth/paludarium/issues/454)) |
| R6-02 | **12 V on GPIO39.** The fan and the tach share one ground core. If it comes loose while the 12 V of the fan stays, the current finds its way through the tach output into the ESP32. A solder bridge between X23 pins 2 and 3 does the same. The line has no series resistor (second look, FG48) | fixed (E279): R76 (1 kΩ) in series at X23 pin 3, R62 10 kΩ instead of 4.7 kΩ, calculation below. In addition measure X23 before switching on |
| R6-03 | **Heat-sink sensor and probe no. 2 on one bus:** nothing said how the firmware tells them apart (FF22). A short in the cable of one takes out the other too (FF21), in the safe direction | fixed (E281): by the stored serial number of the heat-sink sensor ([FW-S61](../../software_design/requirements/firmware.md#fw-s61)) |
| R6-04 | **Wire colors of the heat-sink sensor.** There are two variants of the DFR0198: yellow is data on the wiki page of DFRobot (red VCC, black GND), in the other one GND (only from a search result) | fixed: check before connecting (F09) |
| R6-05 | **A stopped fan can end in the alarm “stuck Peltier”** with the main switch locked, because the heat sink cools down slowly without the run-on (second look, FG49) | accepted, safe direction. Measured along with the limit of FW-S37 (issue [#218](https://github.com/Johannes-roth/paludarium/issues/218)) |
| R6-06 | **Fit of the parts.** The Molex fan header can have a plastic peg on its underside, the thickness of the pins of the Molex terminals is not checked | fixed: cut off the peg or drill a hole for it, try one pin of each terminal in a hole of the perfboard before soldering (parts X23, X34, X35 and the relay breakout in the connection table) |
| R6-07 | **“The thermal switch of the original” as protection** when X35 is pulled: whether there is one shows only after opening (issue [#141](https://github.com/Johannes-roth/paludarium/issues/141)) | fixed in the connection table: what protects is FW-S38, the missing tach switches the Peltier off |

**Step 4** (second look from outside, a Claude without prior knowledge, 19.12.2026): R6-01 to R6-03, R6-05 and R6-07 come from it or were completed from it. Accepted from it: the ground of the relay coil (G46, 0.5 mm²) and the thin cable of the fan sit behind F2 (10 A), which does not protect them at a partial short circuit. Both carry below 0.2 A and stay inside the enclosure.

**Checked without a finding:** K1 against the datasheet of Omron ([Sources](#sources)): contacts 8 A at 30 V DC up to 70 °C against 6.5 A, coil 33 mA, it operates from 8.4 V, pin positions as in the connection table. Q14 gets approx. 2.6 mA at the base for 33–45 mA, Q13 approx. 0.26 mA for at most 5 mA, both enough. Contacts of K1 correct in both positions, D5 the right way round. With a plug pulled or at a restart the pull-downs hold M5 and K1 off (R56, R58), R61 lets the fan run at full speed. The pull-up on U16 (4.7 kΩ) is enough for two sensors. F2 at 65 %, X34 and X35 15 A per pole. **Still open in their own issues:** M5 at 3.3 V on the gate ([#206](https://github.com/Johannes-roth/paludarium/issues/206)), warmth at the holder of F2 ([#202](https://github.com/Johannes-roth/paludarium/issues/202)). **Not checked against a datasheet:** Molex terminals and Littelfuse fuse, the sites refused the access, values from search results.

**Calculation of the tach line** (E279, R76 1 kΩ, R62 10 kΩ, C15 100 nF):

- **Low level at GPIO39:** with 0.4 V at the output of the fan `[assumption]` and the pull-up inside the ESP32 (approx. 45 kΩ, parallel to R62: 8.2 kΩ) approx. 0.32 mA flow, so 0.4 V + 0.32 V = **0.72 V**. The limit is 0.25 × 3.3 V = 0.83 V, so the margin is only approx. 0.1 V: measured at the first run (issue [#472](https://github.com/Johannes-roth/paludarium/issues/472)). With 4.7 kΩ it would be approx. 0.9 V, too high.
- **12 V on the line:** (12 V − approx. 3.6 V) / 1 kΩ = **approx. 8 mA** into the pin, over its protection diode to the 3.3 V, where the ESP32 uses up more than that. R76 then turns approx. 0.07 W into heat (allowed 0.25 W). The datasheet of the ESP32-S3 was not checked for a limit of this current.
- **Rise at full speed:** 2000 rpm (NF-A12x25 PWM) give 67 pulses per second, half a period is 7.5 ms. The line needs approx. **1.4 ms** up to the High threshold (0.75 × 3.3 V, time constant 10 kΩ × 100 nF = 1 ms) and approx. 0.3 ms down to the Low threshold. Enough up to approx. 5000 rpm (half a period 3 ms).

## Heating by reversing the polarity

Electrically, any Peltier element can be reversed in polarity. Then the pipes get warm and the heat sink gets cold. At a small temperature difference (room approx. 18 °C, tank 22 °C) it pumps more heat into the water than it draws electrically.

**What the manufacturers say** (emails from 26.10.2026):

- **DYT:** in early development the chiller was planned as a **combined cooling and heating unit**. That is where the technical drawing on DYT's Instagram comes from, with two indicator LEDs “COOLING” and “HEATING”, according to DYT one of the very first design sketches. Only the cooling version with one LED is sold. **Reasons for dropping it:** safety certification differs from country to country, and the heating function would have caused extra cost, even though inexpensive heating elements exist.
- **Zensui:** the KAKErU is a cooling-only unit. A version with cooling and heating has not been decided on.
- **DYT, second email (28.10.2026):** in early development DYT **built a control board that could successfully cool and heat**. It never went into production. DYT does not approve changes to the original as a matter of principle. For a DIY conversion with heating, DYT names **two conditions**:
  1. **A robust overtemperature protection.**
  2. **Enough water flow at the metal pipes.** Otherwise heat builds up in the pipes, and they can become dangerously hot.
- **What this means for us:** the reasons for dropping it are certification and cost, not the technology, and at DYT the heating worked in the prototype. That does not speak against heating by reversing the polarity. There is no manufacturer approval, though; heating mode runs at our own risk. DYT's two conditions are a prerequisite for stage 4. How they are implemented is open ([open_questions](../../project/open_questions.md)). Today there is no limit for Peltier heating outside the firmware, only the main switch (V6). The role: the heater (E71) is the primary winter heater, Peltier heating the backup path ([control](../../software_design/firmware/control.md)). Whether Peltier heating later replaces the heater entirely is decided by stage 4 of the stage plan ([project_plan](../../project/project_plan.md)).

**To check:** in heating mode the heat sink draws heat from the room air and gets colder than the room while doing so. If it drops below the dew point, water condenses on the fins, right next to the electronics. Probably not critical at the small outputs in winter, but measure it. Countermeasure: heat via the Peltier element only as long as the heat-sink sensor stays above a minimum value. Otherwise the heater takes over, which is the primary winter heater anyway ([heating](heating.md)).

## Mechanics and installation location

- **Pipes in filter chamber 2.** According to the manufacturer, three sponges sit there, the top one is the coarse filter ([paludarium](../../industrial_design/paludarium.md)). Whether the four pipes fit alongside them, or sponges need to be shortened or rearranged, is checked in issue [#213](https://github.com/Johannes-roth/paludarium/issues/213). It will be tight. The heater sits in the passage between K1 and K2 (E71).
- **Do not put the temperature probes directly next to the pipes** and not next to the heater, otherwise they measure the local cold or heat instead of the tank temperature.
- **Condensation in cooling mode:** the pipe block and the pipes above the waterline are cold and fog up. What runs down the pipes drips into the tank. For the pipe block in the bridge and the electronics underneath there is a gutter ([enclosure](../../industrial_design/enclosure.md)). Insulate the cold side (the original has a black foam plate there).
- **Our own enclosure is a backpack behind the tank** (E78), the rest of the electronics sits under the heat sink. Consequences for condensation, fog from K1 and exhaust air are in [enclosure](../../industrial_design/enclosure.md).
- **Dust filter:** Zensui asks to remove the dust at the air inlet every two weeks `[KAKErU nameplate]`. Keep the dust filter behind the fan grille reachable in our own enclosure.
- **Hold on the tank:** the original clamps over the rim (“Snap on”). That fits the rule of not drilling into or gluing onto the tank. Take over the clamping in our own enclosure. Keep in mind the weight and leverage on the 5 mm glass.

## Sources

- Omron G2RL datasheet (K1) and the [DFRobot wiki page of the DFR0198](https://wiki.dfrobot.com/DFR0198/) (heat-sink sensor), both read on 19.12.2026: basis for the review of the connections.
- KAKErU at Zensui, Japanese product page: zensui.co.jp/products/cooler/kakeru.html (address from the research, not checked again). The figures tagged `[Zensui]` and the table from Zensui under “Cooling capacity” come from there.
- Datasheet of the AQ-75C, shop notes from DYT and the nameplates of the device and the original power supply: source not recorded. The values used are above tagged `[nameplate]`, `[DYT shop notes]` and under “Figure from DYT”.
- Nameplate of the KAKErU: screenshot shown by the user in the chat about the order, 20.12.2026. Tagged `[KAKErU nameplate]` above.
- Emails from DYT (26 and 28.10.2026) and Zensui (26.10.2026) to the user: kept by the user. The content is above under “Continuous running time” and “Heating by reversing the polarity”, tagged with `[DYT, email]` and `[Zensui, email]`.
