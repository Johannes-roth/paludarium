---
type: topic
status: current
description: Why there is no pH probe in the device and what that means for the handheld meter and the rest of the concept.
decisions: [E33, E173]
---
# pH value

## Finding: the pH electrode is a wear part

A pH electrode **will certainly fail**. The quality only decides how often you have to calibrate and when it has to be replaced.

**Why it ages:** A pH electrode consists of two half cells, the measuring electrode (thin glass membrane) and the reference electrode (usually silver/silver chloride in KCl electrolyte, with a diaphragm toward the water). What is measured is the voltage between the two. The glass membrane gets slower over time, but the real weak point is almost always the **reference side**: the diaphragm clogs with biofilm, proteins or precipitates, and the electrolyte gets diluted or contaminated. In nutrient-rich, biologically active aquarium water exactly this is the main problem.

**What calibration achieves:** It corrects the **offset** (voltage at pH 7, ideally 0 mV) and the **slope** (theoretically 59.16 mV per pH unit at 25 °C). It does **not** correct: slow response time, noisy values, nonlinearity at the ends of the scale and above all nothing in the time *between* two calibrations.

**Reading the state of health:** Offset and slope from the calibration *are* the state of the electrode.

| Slope | State |
|---|---|
| 95–102 % | New / healthy |
| 85–95 % | Usable, calibrate more often |
| < 85 % | Get a replacement |
| < 80 % | Unusable |

An offset above ±30 mV at pH 7 points to a problem of the reference, even if the slope is still good.

**Types differ:**
- **Single vs. double junction reference** (single/double junction): double junction is clearly more robust against poisoning by sulfides and proteins, a real advantage in an aquarium.
- **Diaphragm:** Ceramic is standard, but clogs most easily. PTFE or open diaphragms are less sensitive to dirt, but partly more prone to drift.
- **Gel-filled vs. refillable:** Gel is maintenance-free, but a wear part in the literal sense. Refillable ones last longer, need fresh KCl and an upright mounting position.
- **ISFET/solid state:** Without a glass membrane, robust, can be stored dry, but still drift via the reference and are more expensive.

**Realistic service life in an aquarium:** gel-filled standard electrode 6–12 months, a decent industrial probe with double junction reference rather 18–24 months. DFRobot states more than half a year for its industrial probe in continuous operation, depending on water quality.

## Consequence: no pH probe in the device (E33)

**pH is measured once a week by hand with an external meter.** The value is recorded as a manual entry on the platform ([WA-E01](../../software_design/requirements/web_app.md#wa-e01)).

Reasons:
- A permanent probe is expensive (kits approx. $65–175, in the concept even double plus isolator boards) and has to be replaced every 6–24 months.
- You still cannot rely on it: to detect unnoticed drift, you would have to cross-check regularly by hand anyway. Then the manual measurement can just as well be the measurement.
- Fewer parts in the water, no galvanic isolation pH ⟷ conductivity, less calibration effort.
- Fits “Stay reasonable”: the pH value changes slowly in an established tank.

## What the findings mean for the handheld meter

The handheld meter has the same kind of electrode and ages just the same. Therefore:
- **Write down the calibration values** (slope and offset with date, if the meter shows them), e.g. as an entry on the platform. Electrodes do not die suddenly, you see the deterioration months in advance.
- **Occasional one-point check** with pH 7 buffer: do not calibrate, only read.
- **Independent cross-check:** With a KH drop test, the CO2 content can be calculated from pH and KH. The platform can do that ([BE-D06](../../software_design/requirements/backend.md#be-d06)), and it gives a plausibility check at the same time. The KH test comes once a month together with a pH measurement. Below 2 °dKH it is dropped, the calculation does not work any more then (E173).
- When buying, look for a **double junction reference** and a **replaceable electrode**.

## Consequences for the rest of the concept

Without a pH probe, CO2 is purely time-controlled, and the device has no CO2 diagnostics of its own. What that means for dosing, diagnostics, failures and maintenance is in [firmware](../../software_design/firmware/) and [co2](../actuators/co2.md). The comparison with the rejected pH concept is in the [archive](../../archive/09_ph_konzept_alt.md#aus-09-folgen-für-den-rest-des-konzepts).

**Deliberately accepted:** The device does not notice by itself when the CO2 cylinder is empty or too much CO2 goes into the water. An empty cylinder is harmless for the animals. Against overdosing, the passive restriction protects (safety layer 3). That is why the conservative setting of the needle valve is especially important.

The pH sensors looked at are in the [archive](../../archive/09_sensorik_recherche.md#angesehene-ph-sensoren), and so is the rejected pH concept with the passages that were moved there from the other files for it ([old pH concept](../../archive/09_ph_konzept_alt.md)).
