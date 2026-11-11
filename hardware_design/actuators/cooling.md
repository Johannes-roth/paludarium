---
type: topic
status: current
description: Cooling and Peltier heating with the converted DYT AQ-75C, with the device, cooling capacity, plan, electrics, heating by reversing the polarity, mechanics and installation location.
decisions: [E40, E97, E98, E106, E162]
---
# Cooling and Peltier heating: DYT AQ-75C (converted)

*Not ordered yet, comes only before summer with Prio 6 (stage 3 in the [project_plan](../../project/project_plan.md)). The power supply, fuse, wiring and enclosure are designed for it from the start, though.*

## The device

| Property | Value |
|---|---|
| Manufacturer | Dun Yu Technology Co., Ltd. (**DYT**), Taiwan, dunyutech.com |
| Model | **AQ-75C** “Snap on! Aquarium Chiller” `[nameplate]` |
| Japanese name | **KAKErU (カケル)**, sold by Zensui (ゼンスイ株式会社), Japan. Apparently the same device under a different brand: also 75 W, Peltier, hang-on unit for small tanks, similar dimensions (22 × 10 × 22.5 cm, 1.3 kg) `[Zensui]`. Japanese product page under [Sources](#sources) |
| Supply | **12 V DC, 75 W** `[nameplate]`, so approx. 6.3 A |
| Original power supply | KSPOWER KS150DU-1201000, 12 V / 10 A, DC barrel connector center plus `[nameplate]`. Not used |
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

1. **Before disassembling it, run it once in original condition:** let it run at the tank and record as a reference how far below room temperature it cools, how loud it is and how much current it draws.
2. **Remove the original controller** (board with display, physical buttons and probe input). The display and the probe are dropped, the matrix and the DS18B20 take over.
3. **Peltier element directly on the BTS7960 H-bridge**: cooling and heating by reversing the polarity. According to the stage plan, the H-bridge comes only in stage 4. In stage 3 the converted device at first runs only as a cooler ([project_plan](../../project/project_plan.md)).
4. **Replace the fan with a Noctua** (at 120 mm: NF-A12x25 PWM), controlled via PWM from the ESP32, speed (tach) monitored.
5. **Install the cold block with pipes, Peltier element and heat sink in our own enclosure,** together with the rest of the electronics.

Reverse engineering is not needed in the strict sense: the original controller is replaced, not rebuilt. We only need to find out what is connected to the Peltier element, the fan and any protective components.

## To find out when opening

- [ ] **Peltier element:** according to DYT a **custom part from the supplier**, not a standard type, power approx. 75 W `[DYT, email 28.10.2026]`. So a datasheet is not to be expected. Determine ourselves: one or two elements, imprint on the edge (if present), current at 12 V in operation, internal resistance.
- [ ] **How the original controller switches:** relay or MOSFET, only on/off or PWM. Best measured in operation before disassembling it (voltage at the Peltier element, current).
- [x] **Does the original controller limit the running time?** No. According to Zensui there is no protective device, the unit keeps running (email 26.10.2026).
- [ ] **Fan:** size and depth, connector (2-, 3- or 4-pin), voltage. Does an NF-A12x25 (120 × 25 mm) fit the frame?
- [ ] **Other sensors or protective components:** thermal switch at the heat sink, NTC at the cold block? **Keep any thermal switch that is present** and wire it in series.
- [ ] **Structure of the cold side:** how is the Peltier element clamped between the heat sink and the pipe block? Thermal paste, insulation, sealing against condensation.
- [ ] **How deep do the pipes dip in,** and how much of them must be under water?

## Electrics

- **BTS7960** on the 12 V rail behind the main switch, its own fuse (value under “Fusing” in [power_supply](../power_supply.md)), wiring for at least 7 A continuous. 75 W per the nameplate matches the 6.5 A for the Peltier element and the fan in the section “Current demand” ([power_supply](../power_supply.md)). **In stage 3**, a D4184 switches the Peltier element instead of the H-bridge, its gate sits on the same pin of the MCP23017 that later becomes RPWM of the H-bridge (E97).
- **Fan:** 12 V from the same branch, ground permanently to GND, never to the Peltier switch. PWM via a transistor, because the fan internally pulls its PWM input up to as much as 5 V (E98).
- **Peltier element only on/off with hysteresis, not dimmed via PWM** (V20). Fast thermal cycles wear out the element.
- **A pause before every direction change,** of a few minutes. Abrupt reversal suddenly flips the temperature gradient and stresses the solder joints in the element.
- **Continuous running time:** the original controller does not limit it, the 2 hours are a design rule (see Cooling capacity). Our own firmware only logs the running time per cooling cycle, without a warning or a pause of its own. If the water gets too warm, the temperature warning informs (E162, V89).
- **The fan runs as long as the Peltier element is on,** in both directions, and runs on briefly after that. The controlled variable is the heat-sink temperature ([FW-C05](../../software_design/requirements/firmware.md#fw-c05)). **After the run-on it stays off,** even if the heat sink is warm: only this way does a hot heat sink reveal a Peltier element that is running unintentionally (E106).
- **Heat-sink sensor:** a DS18B20 at the heat sink. Supplies the controlled variable for the fan and cuts off on overtemperature (e.g. fan failed). If the Peltier element should be off and the heat sink gets hot anyway, its switch is stuck: then the firmware switches off the main switch (E106). In heating mode it also detects a heat sink that is too cold (condensation, see below).
- **Diagnosis:** Peltier element on, tach reports standstill → off ([FW-S38](../../software_design/requirements/firmware.md#fw-s38)). In heating mode a water temperature that hardly rises gives the warning “Heating has no effect” ([FW-D02](../../software_design/requirements/firmware.md#fw-d02), pattern E10). Cooling has no time window of its own, the temperature warning informs (E162, E168).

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

- **Pipes in filter chamber 2.** According to the manufacturer, three sponges sit there, the top one is the coarse filter ([paludarium](../../industrial_design/paludarium.md)). Whether the four pipes fit alongside them, or sponges need to be shortened or rearranged, is open ([open_questions](../../project/open_questions.md), “Space in filter chamber 2”). It will be tight. The heater sits in the passage between K1 and K2 (E71).
- **Do not put the temperature probes directly next to the pipes** and not next to the heater, otherwise they measure the local cold or heat instead of the tank temperature.
- **Condensation in cooling mode:** the pipe block and the pipes above the waterline are cold and fog up. What runs down the pipes drips into the tank. For the pipe block in the bridge and the electronics underneath there is a gutter ([enclosure](../../industrial_design/enclosure.md)). Insulate the cold side (the original has a black foam plate there).
- **Our own enclosure is a backpack behind the tank** (E78), the rest of the electronics sits under the heat sink. Consequences for condensation, fog from K1 and exhaust air are in [enclosure](../../industrial_design/enclosure.md).
- **Hold on the tank:** the original clamps over the rim (“Snap on”). That fits the rule of not drilling into or gluing onto the tank. Take over the clamping in our own enclosure. Keep in mind the weight and leverage on the 5 mm glass.

## Sources

- KAKErU at Zensui, Japanese product page: zensui.co.jp/products/cooler/kakeru.html (address from the research, not checked again). The figures tagged `[Zensui]` and the table from Zensui under “Cooling capacity” come from there.
- Datasheet of the AQ-75C, shop notes from DYT and the nameplates of the device and the original power supply: source not recorded. The values used are above tagged `[nameplate]`, `[DYT shop notes]` and under “Figure from DYT”.
- Emails from DYT (26 and 28.10.2026) and Zensui (26.10.2026) to the user: kept by the user. The content is above under “Continuous running time” and “Heating by reversing the polarity”, tagged with `[DYT, email]` and `[Zensui, email]`.
