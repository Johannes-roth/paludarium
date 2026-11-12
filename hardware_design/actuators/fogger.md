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
