---
type: topic
status: current
description: Heating with the chosen heater Nissō Super Mini 20 W (one piece), installation, safety, the supplied power supply, heat demand, the result of the test heater (stage 1) and the review of the connections (#233).
decisions: [E7, E71, E97, E216, E270, E277]
---
# Heating

This is where everything about the heater is: the chosen model, installation, safety and heat demand. The market overview and the research on a DIY build are in the [archive](../../archive/19_heizung_recherche.md). **Elsewhere are:** current, fuse F3 and pins in [hardware_design/overview](../overview.md) (whole system) and [power_supply](../power_supply.md), the control and interlocks in [control](../../software_design/firmware/control.md), heating via the Peltier element in [cooling](cooling.md#heating-by-reversing-the-polarity), the order of implementation in the stage plan in [project_plan](../../project/project_plan.md). Heating and cooling stay in separate files.

## Chosen heater

E71. **Ordered:** one Nissō at Amazon.co.jp together with the cooler (user, 20.12.2026), delivery announced for 31.12.2026 ([order Prio 5 and 6](../procurement/order_prio5_6.md)). It is installed in stage 2 of the [project_plan](../../project/project_plan.md).

**Target:** **one Nissō NEW Protect Auto Super Mini 20 W** (Marukan Nissō, model NHA-110) or the apparently identical model from **MINEHO** (also 12 V / 20 W, the same marketing claims; that it is the same device is an assumption). A ready-made aquarium heater that runs directly on 12 V. **One** is enough (E270, [result of stage 1](#result-of-stage-1)). No spare Nissō is ordered (E277): the spare is the 230 V test heater of stage 1 ([below](#result-of-stage-1)), which keeps the tank warm on its own until a new Nissō arrives.

| Property | Value |
|---|---|
| Voltage | **12 V DC** |
| Power | 20 W, so approx. 1.7 A |
| Thermostat | **fixed 26 °C ± 2.5 °C**, not adjustable, no display |
| Designed for | up to approx. 8 L (manufacturer) |
| Dimensions | 130 × 40 × 16 mm (per the listing; the manufacturer page states 25 × 16 × 130 mm) |
| Material | Ceramic heating element, housing made of ABS |
| Source | Nissō only in Japan (e.g. Monotaro, Rakuten, Amazon.co.jp, approx. ¥4,000), MINEHO only in the USA (eBay, approx. $25). Plus shipping and 19% import VAT |
| Connector | 12 V DC barrel connector, center plus, size open (see “Supplied power supply”) |
| Dry-run protection | **Yes, it limits itself** `[retailer page]`: without water the ceramic element stays at 160 °C or below, with a broken temperature sensor at 180 °C or below. It must still never be powered out of the water: hot enough to burn |
| Not confirmed | Cable length |
| **Not to be mixed up with** | **NHA-109:** same name and size, but 10 W and **5 V over USB** `[manufacturer page]`. On our 12 V it would be overloaded. Check on delivery that the box says NHA-110, 20 W, DC 12 V |

**Installation location:** in the passage at the bottom between filter chambers 1 and 2, measured **200 × 75 × 60 mm**. Water flows through this passage from K1 to K2, so it must not be blocked. The heater has to be inserted from above through the shaft, whose dimensions are still open (issue [#214](https://github.com/Johannes-roth/paludarium/issues/214)).

**Electrically:** its own D4184 module, fuse F3 with 3.15 A time-delay (E270), the same hysteresis logic as the Peltier element. One output socket X20, approx. 1.7 A. Connections in the [connection table](../connection_table.md), group G.

**Why a ready-made heater** (E71):
- **No self-built sealing.** A dip sleeve with epoxy or a cable gland is a leak risk (V51).
- **Its own thermostat as a coarse second limit** against water that is too warm, independent of our firmware. The target temperature of approx. 22 °C is below it, so it does not interfere with the control.
- **Fixed value:** we switch the heater on and off constantly. An adjustable heater would have to remember its setpoint without power, with the fixed value there is nothing to forget.
- **No display** (Calm Tech), flat, fits in the passage.

**Roles:** the heater is the primary winter heater (silent, the fan does not need to run). Peltier heating stays the backup path. In what order this gets built in, and whether Peltier heating later replaces the heater, is decided by the stage plan ([project_plan](../../project/project_plan.md)).

**Safety requirements:**
1. **Operation only under water and in the flow.** The heater lies at the bottom of the passage. Front tank and filter chambers are connected at the bottom, so in operation it falls dry only in an almost empty tank. That is accepted, the firmware does not couple it to the water level (E216). For cleaning: pull X20 first, then take the heater out (R6-08, [below](#review-of-the-connections-233)). The heater limits itself without water, but its surface then still reaches 140–180 °C (table above): danger of burns, and plastic next to it can melt. It heats only while the circulation pump runs ([FW-S32](../../software_design/requirements/firmware.md#fw-s32)): if the pump stops, the water stays in the chambers, but the heat is no longer distributed.
2. **Position in the flow** of the circulation pump, so that the heat is distributed. The temperature probes not directly next to it ([temperature](../sensors/temperature.md)).
3. **No contact with the glass.** According to the tank's manufacturer, localized heat and rapid temperature changes can crack the glass ([paludarium](../../industrial_design/paludarium.md)).
4. **Target temperature well below 23.5 °C**, otherwise the heater's own thermostat switches off (tolerance ± 2.5 °C), see [control](../../software_design/firmware/control.md).
5. **Limit of the thermostat itself:** in the worst case it only kicks in at 28.5 °C. For the Caridina that is already dangerously warm. It is an emergency brake, not a substitute for our own control.

**How much power?** One 20 W heater is enough, measured with the test heater of stage 1 ([below](#result-of-stage-1), E270).

## Supplied power supply

According to the nameplate (screenshot from a YouTube review, see [Sources](#sources)), distributed by Marukan Nissō:

| Property | Value |
|---|---|
| Model | XY-1202000-P (Xing Yuan Electronics) |
| Input | 100–240 V, 50/60 Hz, 0.6 A |
| Output | **12 V DC, 2.0 A**, barrel connector **center plus** |
| Other | Certification marks PSE (Japan) and TÜV SÜD, IP20, up to 40 °C ambient, mains plug type A (Japan/USA) |

**What this means:**
- **Confirms 12 V DC.** The device powers the heater directly, the power supply is not used (as with the Mistflow and the AQ-75C).
- **2 A is the power supply's rating, not the heater's consumption.** 20 W at 12 V is approx. 1.7 A, so the power supply has around 20% reserve. Probably also for a brief inrush current, in case the ceramic element draws a bit more when cold. F3 (3.15 A, time-delay) carries that.
- **Barrel connector center plus:** the size (5.5 × 2.1 or 5.5 × 2.5 mm) is still open (issue [#215](https://github.com/Johannes-roth/paludarium/issues/215)). So, like the CO2 valve, the heater ends in a 12 V barrel connector. **Protection against mix-ups through labeling (E80):** if swapped, the CO2 valve would open whenever heating happens, also at night, and the heater would run on the CO2 schedule ([power_supply](../power_supply.md)).
- **100–240 V:** with a travel adapter for type A, the power supply also works in Germany. This lets a heater be tested on its own right after arrival, e.g. in a bucket with a thermometer, to see where its thermostat really switches off. Keep the power supply (IP20) away from the water while doing so. At the tank with shrimp this is not continuous operation: on its own the heater heats up to its 26 °C.

## Requirement

- **12 V** (our power supply), approx. 20 W.
- **Fits in the passage** between filter chambers 1 and 2 (measured 200 × 75 × 60 mm) and can be inserted from above through the shaft.
- **Made for continuous operation under water.** No self-built sleeve or sealing (V51).
- **Only shrimp-safe materials in the water:** stainless steel (316 better than 304), glass, silicone, PTFE, plastics for aquariums. **No copper, brass or nickel.**

## Heat demand (estimate)

Rough estimate for water at 22 °C with approx. 18 °C room temperature (4 °C difference):

| Item | Calculation | Result |
|---|---|---|
| Loss through glass and wet outer surfaces | approx. 0.15 m² × approx. 8 W per m² and degree × 4 °C | approx. 5 W |
| **Evaporation** | Assumption 285 ml per day ([dosing_pumps](dosing_pumps.md), not yet measured). Each evaporated gram takes approx. 2.45 kJ with it | approx. 8 W |
| Waste heat of the circulation pump | 1–3 W end up in the water | approx. −2 W |
| **Demand in continuous operation** | | **approx. 10–13 W**, realistic range 8–25 W |

- **Evaporation is the biggest item.** The cascade over the wet mats and the fogger drive it up. A closed cube tank with 8 L loses markedly less.
- **That balances out:** the Nissō is built for 26 °C, its figure “up to approx. 8 L” probably applies to 8–10 °C above room temperature. We only need approx. 4 °C, and the heat loss grows roughly with this difference. A 20 W heater therefore has roughly double the reserve.
- **Our tank holds approx. 12 L** ([paludarium](../../industrial_design/paludarium.md)), more than the 8 L of the manufacturer figure. The estimate above hardly depends on it: the losses come from surfaces and evaporation, the deficit after a water change from the changed water. More water only makes every change of temperature slower `[estimate]`.
- **After a water change:** 2.5 L of tap water at 15 °C bring a deficit of approx. 73 kJ. By the rough derivation from stage 1 the tank loses approx. 8 W at 4 °C difference, so approx. 12 W remain: catching up takes about 1.7 hours `[estimate]`.
- **Later the firmware logs the on-time** ([control](../../software_design/firmware/control.md)): if the heater runs half the time, the tank loses 10 W.

## Result of stage 1

Test heater of stage 1 ([project_plan](../../project/project_plan.md)), measured by the user (15.12.2026, issue [#217](https://github.com/Johannes-roth/paludarium/issues/217)):

- **Heater:** Hygger Alertness Nano Heater 20 W (HG142), 230 V, adjustable, with an external controller and display ([Hygger](https://www.hygger-online.com/product/hygger-alertness-nano-heater/)). Not connected to the device. At the bottom of the middle filter chamber (K2), not in the passage where the Nissō will sit.
- **Everyday operation:** in the cool bedroom it held the tank at 23 °C without problems `[measured]`.
- **Short test:** window open, room air approx. 14 °C, heater set to 27 °C, for approx. 1 hour. Its controller reported 27 °C reached, the analog ADA thermometer in the front tank showed 24 °C `[measured]`. One hour is not a steady state (heating 12 L by 10 °C takes approx. 7 hours at 20 W), so the short test only supports the everyday result.
- **What follows (E270):** 20 W are enough, one Nissō. Certain is only: at the temperature of the bedroom (not measured) the tank loses less than 20 W. **Rough derivation:** in the short test 20 W still raised the tank at approx. 10 °C difference, so it lost less than 20 W there; scaled to 4 °C that is approx. 8 W, less than the estimate above (10–13 W) `[estimate]`. Only rough, because after one hour glass and surroundings are still warm and the evaporation, the biggest item, does not grow with the difference alone. The logged on-time later gives the real value.
- **Cold nights:** in a very cold room (window open for long) the one heater may run at its limit and the tank may stay somewhat below its target. That harms nothing: Caridina tolerate a few degrees cooler, and the logged on-time shows it. Below approx. 13 °C in the room the warning “Heating has no effect” ([FW-D02](../../software_design/requirements/firmware.md#fw-d02)) can come too, because the water then rises by less than 0.2 °C per hour `[estimate]`.
- **The 3 °C between controller and front tank:** probably mostly the sensor of the Hygger, which sits in or at the heater rod and measures its own heat, plus the tolerances of both thermometers. With the circulation running the real difference in the water should be well below 1 °C: 20 W warm a flow of 100 L/h by only approx. 0.2 °C `[estimate]`. **It matters for the Nissō:** its fixed thermostat trips in the worst case at 23.5 °C, measured at its own place (safety requirement 4). If it is several degrees warmer there than in the front tank, the Nissō switches off before the tank reaches its target. Checked on the part with issue [#216](https://github.com/Johannes-roth/paludarium/issues/216), by comparing the water next to the heater with the front tank.

## Review of the connections (#233)

Steps 3 and 4 of the technical review ([review](../../project/review.md), “When steps are repeated”) for the heater and its branch (A14, F3, G33–G36, M4, R55, X20, X29, X34, X36), caught up on 21.12.2026 (issue [#233](https://github.com/Johannes-roth/paludarium/issues/233)), before the heater arrived. The failures are FF02, FG17–FG19, FG38, FG50 and FG51 in the [failure analysis](../failure_analysis.md). **The circuit stays as it is, no part is missing** except X20, whose size waits for the plug.

| No. | Finding | Rating |
|---|---|---|
| R6-08 | **Heater out of the water after maintenance** (second look). Taken out for cleaning and forgotten: maintenance ends by itself after 30 min ([FW-S53](../../software_design/requirements/firmware.md#fw-s53)), the pump runs, the water is cool after the change, so the heater heats in the air. Until now only the almost empty tank was considered (FG18) | accepted with a rule: **pull X20 first, then take the heater out**, plug it in again only when it lies under water. The heater limits itself, but gets 140–180 °C hot: danger of burns, no direct danger for the animals |
| R6-09 | **Plug of the heater swapped** with X15, X16 or X17, if it has the same size (5.5 × 2.1 mm). The worst case is X17: the pump gets 12 V instead of 5 V, and only while the device heats. The heater on 5 V draws approx. 0.7 A, U14 can take that for a running pump (second look, FG51) | accepted with the labels (E80) and a function test: after every re-plugging check that the cascade runs and the heater gets warm |
| R6-10 | **Seal of the heater ages, water inside** (second look, FG50). Current then flows between its two poles through the water and dissolves metal, copper is toxic for shrimp. No current sensor watches the heater | fixed as far as it is checkable: before installing, measure both poles against the water with the plug pulled, after some hours in a bucket (issue [#215](https://github.com/Johannes-roth/paludarium/issues/215)), and look at the housing and the cable entry at every cleaning. The rest is accepted |
| R6-11 | **M4 was tested nowhere under the current of the heater:** the test of the modules ([#158](https://github.com/Johannes-roth/paludarium/issues/158)) pointed to [#206](https://github.com/Johannes-roth/paludarium/issues/206), which covers only the Peltier (second look) | fixed: the test is in issue [#215](https://github.com/Johannes-roth/paludarium/issues/215) |
| R6-12 | **Only the switch-off point of the thermostat was to be measured.** If it switches on again only below 21.5 °C, the heater stays off after a warm day although the device wants to heat (second look) | fixed: both points and the start after an interruption of the power are in issue [#216](https://github.com/Johannes-roth/paludarium/issues/216). Until then [FW-D02](../../software_design/requirements/firmware.md#fw-d02) reports it after 60 min |
| R6-13 | **The failure analysis was too pessimistic in two rows:** both probes out of the water (FF02) and a shorted heater switch (FG17) are noticed earlier than written there, by FW-D02 and by the temperature limits ([FW-A02](../../software_design/requirements/firmware.md#fw-a02)) | fixed in the failure analysis, calculation below |

**Step 4** (second look from outside, a Claude without prior knowledge, 21.12.2026): the findings marked above come from it, as does R6-13. Accepted from it: from stage 3 on the cooler can work against a shorted heater switch without the water getting warm. Then only the long run time of the cooler in the log shows it.

**Checked without a finding, on paper:** return current only over G35 and G36, the control line is single-core (E122). Off at start, crash and reset (R55 pulls the gate down, the watchdog opens the main switch) and with X29, X34 or X36 pulled. F3 at 54 %, 0.5 mm² for 1.7 A. The supplied power supply has only 2 A, so the inrush current is probably small `[assumption]`, F3 is time-delay. **Not checkable without the part:** plug size, cable length and the fit in the shaft ([#214](https://github.com/Johannes-roth/paludarium/issues/214)). **Basis:** no datasheet or manual was found, only the product pages of the manufacturer and of two retailers ([Sources](#sources)); Monotaro could not be opened (21.12.2026).

**How fast the water gets too warm** when the heater stays on `[estimate]`: 12 L store approx. 50 kJ per °C, and the tank loses approx. 2 W per °C above the room (rough derivation in [stage 1](#result-of-stage-1)). At 18 °C in the room 20 W end at approx. 28 °C, approached ever more slowly: from 22 °C approx. 3 hours to 24 °C (warning), 8 hours to 26 °C (alarm), 12 hours to 27 °C (upper limit). In a warmer room it goes faster. The thermostat of the heater can switch off before that.

## Ready-made low-voltage heaters

The market overview of ready-made low-voltage heaters and the heating elements reviewed for a DIY build (V51, V52, with the calculation for a heating cable in the passage) are in the [archive](../../archive/19_heizung_recherche.md). What applies to the current state from that:

- **USB heater as a fallback option:** two at 10 W each on their own 5 V converter **behind** the main switch. Not on the existing 5 V circuit: that sits before the main switch and is already loaded by the matrix.

## Sources

- Nissō Super Mini 20 W: [Marukan](https://page.mkgr.jp/product/13294/), [Monotaro](https://www.monotaro.com/g/07048475/), [Aqua Tailors](https://aquatailors.jp/SHOP/443000122000.html), dry-run behavior, materials and warnings: [Kaden no Sakura](https://www.kaden-sakura.jp/shopdetail/000000122549/) (all NHA-110, read on 21.12.2026 except Monotaro)
- Not our model, for telling them apart: [NHA-109, 10 W, 5 V USB](https://page.mkgr.jp/product/13293/)
- [MINEHO 12 V / 20 W (Amazon USA)](https://www.amazon.com/MINEHO-Aquarium-Heater%EF%BC%9ALow-Covering-Ultrathin/dp/B08LKN39RS)
- Nameplate of the supplied power supply: screenshot from a [review of the Nissō Super Mini by VIVA AQUA on YouTube](https://www.youtube.com/watch?v=rvaSz9tEAZE) (09.11.2021, 10 W and 20 W). The values are above under “Supplied power supply”.

Sources for the other heaters and heating elements reviewed are in the [archive](../../archive/19_heizung_recherche.md#quellen).
