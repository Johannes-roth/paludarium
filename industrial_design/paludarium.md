---
type: topic
status: current
description: The DOOA System Terra 30 tank and what is already attached to it (circulation pump, fogger, light, CO2) at a glance, its structure, what the manuals mean for tank, water level and light, and maintenance according to the manufacturer.
decisions: [E7, E21, E78, E185, E216]
---
# Tank (DOOA System Terra 30)

The device is built around an existing tank. Here is what is already there, which technical data the manufacturer manuals give and what follows from it for the concept. Planting and animal keeping do not belong here.

**Source of the data:** `[manufacturer]` = manual from ADA or manufacturer data at retailers (see [Sources](#sources)), `[nameplate]` = read off our own device (19.10.2026), `[measured]` = measured or tried out ourselves (19.10.2026, unless another date is given), `[retailer]` = retailer page, `[estimate]` = own derivation.

## Overview

Circulation pump, fogger and CO2 have files of their own with their data. Here only what belongs to the tank is given about them.

| Part | Model | Key data |
|---|---|---|
| Tank | **DOOA System Terra 30** (ADA) | 30 × 30 × 40 cm (W × D × H), glass 5 mm `[retailer]`. Filter with 3 chambers behind the rear wall, cascade over 6 Wabi-Kusa mats |
| Water | – | approx. 10 L in total `[retailer]`. ADA recommends heaters “for 10 L” `[manufacturer]`. Front tank inside **29 × 20.5 × 12.5 cm**, can be filled up to 2 mm below the rim `[measured]`. Gross thus at most approx. 7.3 L, minus substrate and hardscape. **Real water volume approx. 12 L** when filled to the brim, with substrate and hardscape in the tank `[measured]` (user, 10.11.2026). More than the front tank holds, the rest is in the filter chambers, the cascade and the pipes `[estimate]` |
| Circulation pump | **Jiayaocheng JYC-D1022**, sold as “**flintronic D1**” (Amazon). Replaces the DOOA pump because it is the quietest of several tested ones | Data in [circulation_pump](../hardware_design/actuators/circulation_pump.md). Is attached to outflow pipe C of the Terra 30, flow rate controller stays |
| Fogger | **DOOA Mistflow** | Data and supply in [fogger](../hardware_design/actuators/fogger.md) |
| Light | **DOOA Sol Stand G** | LED, 18 W, 850 mA ± 5 %, 1,200–1,500 lm, 7,500–8,500 K, 54 LEDs at 0.3 W each, lifetime > 30,000 h, operation 0–35 °C `[manufacturer]`. Touch on/off only, no dimmer. Power supply Fuyuan FY2101200: **LED driver 18–24 V / 0.8 A**, output 24 V DC / 0.8 A, center positive `[nameplate]` |
| Cover | DOOA Glass Cover for Terra 30 | 28.2 × 9.5 cm `[retailer]`, covers only a strip. Tank otherwise open at the top |
| CO2 | Mini disposable set with 12 V solenoid valve, **on hand**, details in [co2](../hardware_design/actuators/co2.md) | Tank has a pipe opening in the side pane for CO2 `[manufacturer]`, it is not needed (E78, below) |

## Operation until the device takes over

The tank has been running since 01.11.2026: planted and filled, with only the circulation pump and with timers for light and fogger (user, 10.11.2026), later also for the CO2 set. There are no shrimp in the tank yet, and CO2 on an ordinary timer is accepted, as in many aquariums (user, 21.12.2026). It stays that way until the device moves to the tank (E282, [project plan](../project/project_plan.md#phases-where-the-work-happens)). The measured values are recorded outside the repo for now and are imported into the web app later ([platform](../software_design/platform.md)).

## Structure of the System Terra 30

```
                 Cascade spillway (at the top above the rear wall)
                   ▲ Outflow point          │ Water + periodically fog
                   │                        ▼
  ┌─ Filter behind ─┐            Rear wall: 6 Wabi-Kusa mats
  │ the rear wall   │                       │
  │ K1: 2 sponges   │                       ▼
  │     + Mistflow  │            Front tank (water, substrate,
  │ K2: 3 sponges   │            land section)
  │ K3: Pump        │                       │
  └────────▲────────┘                       │
           └──── Inflow slits at the ◄──────┘
                 bottom of the filter wall
```

- **Water path:** Through the inflow slits at the bottom of the filter wall into the filter chambers. Pump in chamber 3 → outflow pipe C → outflow pipe B → flow rate controller → outflow pipe A (elbow, with 2 mm backflow preventing hole) → outflow point at the top → cascade spillway → over the mats down into the front tank `[manufacturer]`.
- **Chambers:** K1 two sponges standing (below the outflow point) plus Mistflow on top. K2 three sponges lying, the top one is the coarse filter. K3 pump on pump stand `[manufacturer]`. On top a filter lid covers all chambers.
- **Heaters** belong, according to ADA, in the free space at the bottom of K1 or K2 `[manufacturer]`.
- **Flow rate controller:** At the setting “low” some water emerges at the controller. That is intended and stays in the filter `[manufacturer]`.

## What the manuals mean for our concept

### Tank

- **Do not modify** `[manufacturer]`: No drilling, no gluing on the glass. Sensors, hoses and heaters must be clamped, hung or placed in the filter chambers. Everything that goes into the tank runs bundled through the bridge of the backpack from above into the water (E78, [enclosure](enclosure.md)). The **pipe opening in the side pane** (intended for CO2) is not needed for this.
- **No water above 40 °C, heater not directly on the glass** (stress cracks) `[manufacturer]`. Also applies to the heater (E71): It must not touch the glass.
- **Do not place next to electrical devices**, because splashing water can cause an electric shock `[manufacturer]`. The electronics sit in the backpack next to the tank (E78), so splashing water is a design task ([enclosure](enclosure.md)).
- **Stand surface:** level, torsion-resistant, with a rubber or PU mat underneath. ADA advises against furniture such as sideboards `[manufacturer]`. Also concerns the base plate of the reservoirs.

### Water level and pump

- **The water level must always be above the pump.** It drops continuously through evaporation, ADA requires regular topping up. Dry running damages the pump `[manufacturer]`. This is exactly what our ATO takes over.
- **One water level for front tank and filter chambers:** they are connected at the bottom through the inflow slits. The pump does not fill the chambers, it draws the water out of K3, and the water flows back from the front tank through the slits and the sponges. When water evaporates, the level therefore falls in the front tank and in every chamber, in K3 with the pump running somewhat lower (measured in issue [#222](https://github.com/Johannes-roth/paludarium/issues/222)). If the pump stops, the water stays in the chambers and only the flow stops. The heater at the bottom of the passage between K1 and K2 falls dry only in an almost empty tank ([heating](../hardware_design/actuators/heating.md), E216).
- **The Mistflow wants an exact level:** The tip of its water sensor should lie approx. **1 cm** below the surface. Too deep or too shallow gives less fog `[manufacturer]`. So the ATO keeps not only the pump wet but also the amount of fog constant. The level of the ATO should therefore be matched to the Mistflow ([open_questions](../project/open_questions.md), “Set the target level of the ATO”).
- **Water surface:** The front tank measures 29 × 20.5 cm inside, i.e. approx. **595 cm²** `[measured]`. For the volume per millimeter of level only the area at the height of the water surface counts:
  - Substrate and hardscape **under water** displace volume, but do not change this.
  - It becomes **less** through everything that sticks out through the surface (stones, branches, land section).
  - It becomes **more** through the filter chambers, which are connected to the front tank via the inflow slits. Their area has not been measured yet (issue [#220](https://github.com/Johannes-roth/paludarium/issues/220)).
  - Roughly: 1 mm level ≈ 60 ml, 3 mm sensor distance ≈ 180 ml. Re-measuring is done with a measuring cup (issue [#169](https://github.com/Johannes-roth/paludarium/issues/169)).
- **Little margin:** It can be filled up to 2 mm below the rim `[measured]`. The target level of the ATO must therefore be set deliberately below it, and the overfill sensor must sit below this limit. Water above the rim runs over the front glass to the outside, the construction of the tank does not let it into the filter chambers (user, 10.11.2026). Overfilling thus puts water on the stand surface. The distance between target level and limit also determines the permissible size of the RO reservoir (passive protection, E7, [reservoirs](reservoirs.md)). How far the level lies below the rim and how large the reservoir becomes as a result is open ([open_questions](../project/open_questions.md), “Set the target level of the ATO” and “Reservoir vs. passive protection”).
- **Space for the level sensors:** The filter chambers lie in the dark under the filter lid. That solves the stray-light problem of the optical sensors ([water_level](../hardware_design/sensors/water_level.md)). The level sensors sit in K3 next to the pump, in their stilling tube ([water_level](../hardware_design/sensors/water_level.md)), K1 is ruled out because of the Mistflow splash water (E185). Whether the level in K3 differs from the front tank while the pump runs is measured in issue [#222](https://github.com/Johannes-roth/paludarium/issues/222).
- **Pump off during water change** `[manufacturer]`. Fits with maintenance mode.
- **Circulation pump:** The original DOOA pump is replaced by a quieter **JYC-D1022** (trade name flintronic D1), details in [circulation_pump](../hardware_design/actuators/circulation_pump.md). Its current is measured by U14 (E109): If the motor stands still, it is noticed. With max. 150 L/h it is slightly below the original pump (approx. 3 L/min = 180 L/h `[retailer]`). The cascade is still adjusted via the flow rate controller.
- **Power supply of the pump:** Outlet preferably higher than the tank. Otherwise a drip loop, so that no water runs along the cable into the outlet `[manufacturer]`. Does not apply to us, the pump is on the 5 V circuit of the device (E58, [hardware_design/overview](../hardware_design/overview.md)).

### Light: DOOA Sol Stand G

- **Not a 230 V device in the narrow sense:** The lamp runs via a plug-in power supply (100–240 V AC). At the lamp itself direct voltage arrives: 24 V DC, 0.8 A `[nameplate]`. This affects the reasoning of V8 (see [decisions](../project/decisions.md)).
- **The power supply is an LED driver:** Label “18–24 V 0.8A LED Driver”. That points to a **constant-current driver** that delivers 0.8 A and adapts the voltage in the range 18–24 V `[estimate]`. Consequences:
  - Do **not connect the lamp directly to a fixed 24 V voltage** (e.g. our boost converter). Whether the lamp itself limits the current is unknown. Without limiting, the LEDs could be overloaded.
  - The device does not switch the lamp, no cable leads from the backpack to the driver. The lamp stays on the Matter outlet (E21, V8).
- **Touch switch only, no dimmer.** ADA recommends the NA Control Timer II as a timer `[manufacturer]`. **Tested:** The lamp turns on by itself when the smart outlet switches on `[measured]`. The solution with Matter outlet (E21) thus works.
- **Mechanics:** Stainless steel rod next to the tank, the lamp slides up and down on it, a stopper fixes the height. Swiveling only to a limited extent, otherwise the stand tips over. An optional holder for 5 mm glass prevents that `[manufacturer]`. Compatible with System Aqua 30, System Terra 30 and Neo Glass Air `[manufacturer]`.
- **Brightness** can only be changed via the height. Luminous area approx. 35 × 8.5 cm.
- **Light sensor diagnostics:** Our ambient light sensor checks whether the light is really on. Since the lamp has no dimmer, “on” or “off” is unambiguous.

## Maintenance according to the manufacturer

| Interval | Task |
|---|---|
| Regularly | Rinse the top sponge in K2 (coarse filter) in tank water, not in tap water |
| As needed | Clean the cascade spillway of dirt and algae with a brush before the flow suffers |
| Every 3–4 months | Replace the vibration plate of the Mistflow |
| Every 2 weeks (optional) | Replace Aqua Clean AC (activated carbon + activated alumina) at the top in K2 |

Adopted into the maintenance plan of [operation](../software_design/firmware/operation.md).

## Sources

Manufacturer manuals (ADA, Japanese, Chinese and English):
- [System Terra 30 (PDF)](https://www.adana.co.jp/wp-content/uploads/sites/2/2018/04/DOOA_SYSTEM-TERRA30_S.pdf) (filter chambers, 10 L, power supply of the pump)
- [Mistflow (PDF)](https://www.adana.co.jp/wp-content/uploads/sites/3/2018/10/DOOA_MISTFLOW_S_WEB-2.pdf), linked from the [product page at DOOA](https://dooa.jp/en/products/2018/10/mistflow/)
- Sol Stand G: The lamp has been discontinued, a manual from ADA can no longer be found. The technical data are given identically at retailers, e.g. [Gensou – DOOA Sol Stand G](https://gensou.sg/cabinets-stands/ada-dooa-sol-stand-g-c-plug/)

Retailer pages:
- [Aquasabi – DOOA System TERRA](https://www.aquasabi.com/DOOA-System-TERRA) (dimensions, glass)
- [Horizon Aquatics – DOOA System Terra 30](https://horizonaquatics.co.uk/products/dooa-system-terra-30) and [Nature Aquariums – System Terra 30](https://www.natureaquariums.com.au/products/dooa-system-terra-30-wout-usb-power-adaptor) (approx. 10 L, pump 3 L/min)
- [Gensou – DOOA Glass Cover for System Terra 30](https://gensou.sg/?p=9855) (dimensions of the cover)
- CO2 in the Terra 30: [ADA – All about DOOA (PDF)](https://www.adana.co.jp/en/contents/support/pdf/all_about_dooa/all_about_dooa.pdf), [ADA – Enjoy DOOA vol.08](https://www.adana.co.jp/en/aquajournal/enjoy-dooa-vol-08/)
