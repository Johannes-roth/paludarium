---
type: topic
status: current
description: Fogger DOOA Mistflow with its data, what its manual means for the concept and how the device powers it.
decisions: [E73, E109]
---
# Fog: DOOA Mistflow

**Source of the data:** `[manufacturer]` = manual from ADA (see [Sources](#sources)), `[nameplate]` = read off the original power supply (19.10.2026), `[retailer]` = retailer page (see [Sources](#sources)).

## Data

Ultrasonic, 37 mm Ø × 25 mm `[retailer]`. Operation 1–35 °C `[manufacturer]`. Where it sits in the tank is in [paludarium](../../industrial_design/paludarium.md) under “Structure of the System Terra 30”.

## From the manual

- **Own dry-run protection:** If the water sensor reads dry, the Mistflow switches itself off `[manufacturer]`. An additional layer of protection independent of the device.
- **Only switch on once it is under water.** Switch off before taking it out `[manufacturer]`. → Maintenance mode must cut power to the fogger.
- **Generates heat** and cools itself via the tank water. Can raise the water temperature `[manufacturer]`. → Additional heat load in summer, and also a reason for a temperature rise during fog sessions. With the sessions of [FW-O05](../../software_design/requirements/firmware.md#fw-o05) (10 min every 2 h) and approx. 15–24 W one session brings roughly 0.2–0.3 °C into the approx. 12 L, on average over the day approx. 1–2 W, about as much as the circulation pump `[estimate]`. The upper limit of the water temperature never disables the fogger for that, it is off only while the main switch is off (E105, [FW-S33](../../software_design/requirements/firmware.md#fw-s33)).
- **Do not touch:** The vibration plate and the water column above it hurt to touch, animals must not be able to reach it `[manufacturer]`. The fog itself is not hot.
- **The filter lid must be on** (with the protective sticker on the underside), otherwise water splashes `[manufacturer]`. Important if electronics or cables sit in the filter area.
- **Install it level,** otherwise the water jet permanently hits acrylic parts and deforms them `[manufacturer]`.
- **Keep the cascade spillway half filled** (flow rate controller), then the fog performs best. The glass cover calms the air `[manufacturer]`.
- **Wear part:** replace the vibration plate every 3–4 months. Replacement and tool are included. When doing so, unplug the power supply, take the unit out of the water and dry it, do not remove the O-ring under the plate, white side up `[manufacturer]`.
- **Runs only periodically,** not continuously.

## Supply

The original power supply, a Fuyuan FY2401000, delivers **24 V DC, max. 1 A** (DC barrel connector, center plus) `[nameplate]`. Connector 5.5 × 2.1 mm, plug on the fogger, socket on the power supply (measured 27.10.2026). This fits the concept in [hardware_design/overview](../overview.md): boost converter 12 → 24 V (Pololu U3V50F24, approx. 2 A, E73), switched on the input side via a D4184, calculated with approx. 27 W including converter loss. The Mistflow can therefore be powered directly by the device, its own power supply is not needed. The 1 A is the power supply's limit, the real consumption is probably lower. Measuring is not necessary, because everything is designed for the full 1 A. In operation the device measures the current in the supply line anyway (U13, E109), so that a fogger that has stopped is noticed.

## Sources

Manufacturer manuals (ADA, Japanese, Chinese and English):
- [Mistflow (PDF)](https://www.adana.co.jp/wp-content/uploads/sites/3/2018/10/DOOA_MISTFLOW_S_WEB-2.pdf), linked from the [DOOA product page](https://dooa.jp/en/products/2018/10/mistflow/)

Retailer page:
- [Aquasabi – DOOA Mistflow](https://www.aquasabi.com/DOOA-Mistflow) (dimensions)

Boost converter (U11):
- Pololu U3V50F24, item 2569, product page with the tabs “Specs” and “Resources” (read on 21.12.2026, issue [#355](https://github.com/Johannes-roth/paludarium/issues/355)). There is no separate datasheet, only a dimension drawing, a 3D model and a drill guide. Input 2.9 V up to the output voltage, output 24 V ± 4 %. The switch limits the input current to approx. 5 A, above that the output voltage drops. Reverse-voltage protection (no maximum voltage stated), thermal shutdown at approx. 165 °C, undervoltage lockout below approx. 2.5 V. ENABLE has 100 kΩ to the input and switches only the converter: the input voltage still reaches the output, so ENABLE cannot make the load dead (as in E73). If the input is above the output, it appears at the output. Quiescent current typically 1–5 mA, at most 30 mA (at 3 V input). 48 × 15 × 10.5 mm without terminals, 7.5 g. Efficiency typically 80–95 %. **The output current at 12 V input is only given as a curve, which could not be read: unchecked.** The approx. 2 A of E73 follow from the 5 A at the input: 5 A × 12 V ÷ 24 V × approx. 90 % ≈ 2.2 A `[estimate]`. The page names no short-circuit protection at the output and no inrush current. On 21.12.2026 the page showed “Rationed”, U11 is already ordered ([order list](../procurement/order_list.md)). [pololu.com](https://www.pololu.com/product/2569)
