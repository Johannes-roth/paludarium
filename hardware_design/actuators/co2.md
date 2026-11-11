---
type: topic
status: current
description: CO2 system (mini disposable set with 12 V solenoid valve), with parts, gas chain, electrics, control logic, cartridges, remaining amount and a checklist for the set.
decisions: [E33, E39, E84, E94, E102, E110, E155, E172]
---
# CO2 system

*The set is on hand (checked by the user).*

## Parts of the set

| Part | Details |
|---|---|
| Set | Mini disposable CO2 set (AliExpress, imprint “WYIN AQUA”), aluminum, gray, **variant with solenoid valve** |
| Cartridges | Disposable **16 g**, thread **3/8"-24 UNF** (bicycle standard), sit in a sleeve on the base |
| Pressure regulator | With needle valve (knurled knob on the side) |
| Pressure gauge | Analog, psi. Shows the **cylinder pressure**, not the working pressure |
| Bubble counter | Plugged on, push-in fittings for the tube |
| Solenoid valve | **12 V DC**, connecting cable with a **DC barrel connector 5.5 × 2.1 mm** (measured 27.10.2026), the socket sits on the power supply |
| Check valve | Present separately |
| Power supply | 12 V plug-in power supply (EU). **Not used in the device**, only for tests on the bench |

## Gas chain

```
Cartridge ─► Pressure regulator (gauge: cylinder pressure) ─► Needle valve ─► Solenoid valve
          ─► Bubble counter ─► Tube ─► Check valve (near the tank) ─► Diffuser
```

- The order of the needle valve and the solenoid valve is fixed by the set. Functionally it does not matter.
- **Check valve:** outside the water, as close to the tank as possible, arrow pointing toward the tank. Prevents water from flowing back into the bubble counter, valve and regulator when the cartridge is empty or the solenoid valve is closed.
- Tube through the bridge of the backpack (E78), the tank is not modified ([paludarium](../../industrial_design/paludarium.md)). Diffuser into the flow of the circulation pump.
- **Do not change the cartridge early:** it gets pierced when screwed in. A half-full cartridge cannot be taken out without venting the rest.

## Electrics

- Branch as in [power_supply](../power_supply.md): 12 V rail → main switch → its own fuse (value under “Fusing” in [power_supply](../power_supply.md)) → **D4184** → solenoid valve. The gate has a pull-down, so the valve is closed at boot, crash and reset (E5, E94).
- **Feedback (E102):** a voltage divider at the switched negative shows the MCP23017 whether the valve is really unpowered. This way a shorted switch stands out before it lets CO2 in at night. What happens then is in E102 and E110.
- **Do not cut off the valve cable.** Provide a matching panel-mount socket on the enclosure, then the valve stays replaceable and can also be tested on its own with the supplied power supply.
- **Protection against mix-ups:** through labeling of cables and connectors (E80). The Mistflow has the same barrel connector as the valve.
- **Polarity:** the coil is not polarity-sensitive, the flyback diode is. Measure the pinout of the supplied power supply, usually center = plus, and wire the panel-mount socket the same way.
- **Flyback diode 1N4007** (E84) in parallel with the output socket in the device, **cathode at +12 V**.
- **Current:** estimated in the current budget at approx. 5 W / 0.45 A. Measure the real value, with valves like this usually 0.2–0.5 A. Not critical for the D4184.
- **Heat:** the coil gets noticeably warm during continuous operation over the photoperiod. That is normal. Do not enclose it without airflow.

## Control logic

- **Purely time-controlled** (E33), no feedback via pH.
- **CO2 starts with the start of the day, no lead time.** Off before lights-out, never at night ([FW-O02](../../software_design/requirements/firmware.md#fw-o02)).
- Background: the rule of thumb from the aquarium hobby is CO2 approx. 1 h before lights-on, because the concentration first has to build up. But the start of the day follows waking up (E18, E19), so the device only knows the time with the event. A lead time would complicate the logic and brings little here: at approx. 12 L of water ([paludarium](../../industrial_design/paludarium.md)) the target concentration is presumably reached within roughly 45–60 min `[estimate]`, the daily curve with the pH handheld meter shows it ([open_questions](../../project/open_questions.md), “Set the CO2 amount”), and the emersed plants are not affected by it at all. **Deliberately accepted:** in the first hour of light there is still little CO2 in the water. Re-evaluate if there are algae problems.
- **The shrimp (Caridina) take priority over plant growth.** They react sensitively to too much CO2 and to pH swings. So: dose low (Easy), do not reduce surface movement, no CO2 overnight. Warning signs: shrimp gather at the surface or become sluggish → close the valve, turn the needle valve down.
- **Safe state: valve closed.** Nothing is made up after a fault (E9).
- The most important barrier against overdose remains the **conservatively set needle valve**: the setting must be safe even with the solenoid valve permanently open (E7, [open_questions](../../project/open_questions.md)).

## Cartridges and running time

Basis: Tropica table for 10 L, converted to 16 g (16 / 95 = 0.168) and corrected to the real water volume of approx. 12 L ([paludarium](../../industrial_design/paludarium.md), 10 / 12, i.e. approx. −17 %).

| Demand | CO2 in the water | Bubbles/min | 16 g (10 L) | **16 g (approx. 12 L)** |
|---|---|---|---|---|
| Easy | 3 mg/L | 1 | approx. 100 days | **approx. 85 days** |
| Medium | 10 mg/L | 4 | approx. 30 days | **approx. 25 days** |
| Advanced | 25 mg/L | 9 | approx. 13 days | **approx. 11 days** |

- The table applies to fully submersed planting. **Emersed plants in the paludarium get their CO2 from the air**, so the real demand is more likely below that. Start with Easy to Medium, fine-tune via the weekly pH value (E33).
- Cost: 16 g cartridges in a multipack approx. €0.80–1.20 each (approx. 6 ct/g), about half as expensive per gram as 95 g cartridges.
- **95 g need 5/8" UNF.** Switching to the large cartridges requires the matching adapter, and the sleeve holds at most 40 × 180 mm.

## Remaining amount and monitoring

- The pressure gauge shows the cylinder pressure. As long as there is liquid CO2 in the cartridge, it stays nearly constant at room temperature (vapor pressure, approx. 57 bar ≈ 830 psi at 20 °C) and only drops steeply **shortly before empty**. So it is barely useful as an advance warning.
- **No electronic pressure monitoring with this set:** no free G1/4 port, only push-in fittings. A pressure sensor would only work via a T-piece in the tube, and would not measure the bubble rate anyway.
- **Idea:** load cell (HX711) under the base. Gives the remaining amount in grams instead of a pressure that stays constant until shortly before the end. With 16 g of content the resolution needs to be good, though, and tube pull distorts the measurement.
- **Idea:** optical bubble counting (IR LED and phototransistor at the bubble counter). Does not replace the bubble counter, but automates it. “Valve open, no bubbles” would be the diagnosis “cartridge empty” (pattern E10).
- **Decided (E172):** none of these ideas, an empty cartridge is accepted (V90). The platform reminds “Check the CO2 cartridge” after a fixed interval since the entered cartridge change ([BE-R04](../../software_design/requirements/backend.md#be-r04), E206). At the weekly pH measurement a glance at the bubble counter.

## Checks on the set

- [x] Barrel connector: 5.5 × 2.1 mm (measured 27.10.2026, same as the Mistflow)
- [ ] Measure the polarity of the supplied power supply.
- [ ] Measure the coil current, warming after several hours of continuous operation. Afterward lower F6 from 2 to 1 A if needed ([power_supply](../power_supply.md), “Fusing”).
- [ ] Tube size of the push-in fittings (probably 4/6 mm) and connection of the check valve.
- [ ] Is a 5/8 UNF adapter included?
- [ ] Check all connections for leaks with soapy water.
- [ ] Does the solenoid valve close cleanly (no bubbles in the counter when the valve is closed)?
