---
type: topic
status: current
description: "Constraints for the enclosure and cable routing: “backpack” form factor, lead-throughs, humidity, condensation, air routing, openings, build on plug-in boards and connectors."
decisions: [E67, E78, E79, E86, E99]
---
# Enclosure and cable routing (notes)

The enclosure is designed iteratively. Only the constraints to be observed in the design are listed here. Open questions about the enclosure (material and DC barrel sockets, boards, knob, light sensor behind the diffuser, sound opening, SMA plug) are in [open_questions](../project/open_questions.md) under “Device and hardware”, the air routing in the backpack under “Cooling”.

- **“Backpack” form factor (E78):** An enclosure at the back of the tank modeled on the AQ-75C, hardly visible from the front. From top to bottom: **bridge** over the tank rim with matrix and encoder, **heat sink** with fan, below it boards and CO2 system, **at the very bottom the pumps**. The pipes of the AQ-75C hang from the bridge into filter chamber 2 ([cooling](../hardware_design/actuators/cooling.md)).
- **Bridge as a lead-through:** Pipes, sensor cables, hoses and fogger cables go bundled from above into the water. What runs down them drips into the tank. The underside of the bridge, however, lies directly above the water surface in the fog: Seal every opening there with a cable gland or grommet.
- **Humidity:** The Mistflow in K1 fogs right next to it. Protect electronics against fog, do not let the fan draw in air from the fog area.
- **Condensation:** The cold side of the Peltier module gets covered in condensation in cooling mode, the heat sink in heating mode ([cooling](../hardware_design/actuators/cooling.md)). Insulate the cold side. Under the heat sink a **gutter** that leads drops past the electronics to the outside. The firmware can avoid condensation in heating mode via the heat-sink sensor, in cooling mode only at the expense of cooling power. That is why the gutter is mandatory.
- **Pumps at the very bottom, slots in the bottom:** If a hose comes loose, the liquid does not run over other parts and does not collect in the enclosure. The leak sensor sits underneath, in front of the slots (E79).
- **Pressure hose going up:** From the pumps the hose goes past the electronics to the bridge. If the outlet clogs, the peristaltic pump builds up pressure, and the hose is most likely to pop off at a joint. In the rising part no joints above the electronics, ideally route the hose in a channel of its own on the back wall.
- **Air routing:** In cooling mode the heat sink gives off far more than 75 W of heat. Exhaust air away from the tank and away from the electronics. Warm air rises to the bridge with matrix and encoder. The intake air can pass the converters beforehand and cool them too.
- **Warm parts:** CO2 coil, converters, H-bridge, main switch (without heat sink up to Prio 4 approx. 40 K above the enclosure air, E112). Do not enclose without air.
- **Openings:** No visible windows. Matrix and light sensor sit inside behind the thin white wall (splash protection, diffuser). Optically shield the light sensor from the matrix there. Sound opening for the piezo (sounder, [buzzer](../hardware_design/display_and_controls/buzzer.md); small, not facing up so that no water runs in), cutout for the encoder on the **top** of the enclosure, i.e. the bridge (E67, E78). Against dripping water from above the encoder has a shaft and front plate seal (IP68, E68). Dimensions of the cutout, wall thickness and seal in [encoder](../hardware_design/display_and_controls/encoder.md).
- **Mounting on the tank:** Clamping over the rim as on the original AQ-75C. Do not drill, do not glue ([paludarium](paludarium.md)). Consider weight and leverage on the 5 mm glass.
- **Hoses:** CO2, ATO and fertilizer through the bridge (E78).
- **Sensor cables:** 2× DS18B20, EC probe with 3 m SMA extension, 2× level sensor. Route SMA connectors dry (in the enclosure or safely above water and fog). Lead them from above into the filter chambers, with drip loops, lead-throughs in the enclosure with cable glands.
- **Build on plug-in boards (EPLZON, 2.54 mm perfboard):** All parts live on these boards. Where possible, modules are **plugged in instead of soldered**, so that they can easily be swapped.
  - **Signals and small currents** (below approx. 3 A): via pin headers and socket headers in 2.54 mm pitch.
  - **Power paths** (above approx. 3 A): **not** via pin or socket headers, they are mostly rated for only 3 A. Instead **screw terminals in 5.08 mm pitch** (exactly two holes of the main board). Applies to the 12 V input side (20 A), main switch, distribution to the fuses, H-bridge/Peltier, heater and the inputs of the converters. A module remains swappable anyway: loosen the screws, pull off the pin header for the signals.
  - **Power paths as wire** (E86): For the copper traces of the boards no current rating is given. Everything above approx. 1 A runs as wire with the cross-section of the connection, directly from solder pad to solder pad.
  - Which connection is made in which way is in the [connection table](../hardware_design/connection_table.md).
- **Connectors:** Where each cable and each mating connector comes from (ordered, on hand or from the workshop) is in the [order list](../hardware_design/procurement/order_list.md) under “External cables and mating connectors”.
- **Connector rule (E99):** First build and test with the supplied cables, then convert every cable that leaves the main board permanently and carries under approx. 3 A to **JST-XH**. Nothing is cut off from purchased parts. Which connector gets what: section “Connectors” in the [connection table](../hardware_design/connection_table.md).
- **Pluggable parts:** DIP chips (ATtiny85) in an IC socket so that they can be swapped and programmed separately. Fuses in fuse holders so that they can be swapped without soldering.
