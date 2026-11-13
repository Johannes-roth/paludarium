---
type: topic
status: current
description: Drop-in reservoirs for reverse osmosis water and fertilizer with the tank valve of a Nespresso machine, home-built from acrylic glass, parts list, operation and maintenance.
decisions: [E7, E37, E183, E211, E216]
---
# Reservoirs

The device needs two stocks: **reverse osmosis (RO) water for the ATO** and **liquid fertilizer** for the fertilizer pump, one reservoir each. The fertilizer is mixed so that one reservoir covers everything important (E183). The narrow gap behind the tank and a place under the tank are possible locations (E78), this is open ([open_questions](../project/open_questions.md)). Here is how the reservoirs are built and connected. The pumps are in [hardware_design/actuators/dosing_pumps.md](../hardware_design/actuators/dosing_pumps.md), the water level in the tank in [hardware_design/sensors/water_level.md](../hardware_design/sensors/water_level.md).

## Requirements

| Requirement | Why |
|---|---|
| Slim and custom-made | The gap behind the tank is narrow |
| **Drop-in:** lift out blind upward, fill, lower again | Behind the tank you cannot see anything and can hardly reach with your hand |
| Hose connection at the bottom, **without operating a valve or latch** | A button or lever behind the tank is out of reach |
| Closes **drip-free** when lifted | No water and no fertilizer on furniture or near cables |
| RO reservoir not larger than the free space in the tank | Passive overfill protection (E7): Even a permanently running pump cannot make the tank overflow |

## Principle: the tank valve of a Nespresso machine

Nespresso capsule machines solve exactly this problem: The water tank is taken off, filled and put back on, drip-free and without touching the valve. The parts are matched to each other from the factory and are cheap as spare parts.

How it works:
- In the **tank bottom** sits a self-closing valve.
- The **base** (“valve opener”) is permanently mounted. It has a spike, a lip seal and a strainer.
- **Placing on:** The spike pushes the tank valve open, the lip seal seals the transition. The liquid flows through the strainer into the hose to the pump.
- **Lifting off:** The valve closes again before the tank leaves the seal.

That means neither a coupling nor a latch is needed (for rejected options see [below](#rejected)).

```
        ┌─────────────┐  ← Lid with vent hole (1–2 mm)
        │             │
        │  Acrylic    │  ← Body, custom-made, welded with Acrifix
        │  reservoir  │
   ║    │             │    ║  ← U-profiles as guide (sled)
   ║    └───┬─────┬───┘    ║
   ║        │Flange │      ║  ← sawn-out Nespresso tank bottom with valve,
   ║        └──┬──┘        ║     inserted with 2K acrylate adhesive
 ══╩═══════[Base]══════════╩══  ← Valve opener (spike, lip seal, strainer),
               │                   screwed onto the base plate
               └── Hose 4/6 mm ──► Peristaltic pump ──► Tank
```

## Parts list (per reservoir)

For RO water and fertilizer everything is needed twice. Source for the Nespresso parts: Juraprofi.

| Part | Function |
|---|---|
| **Valve opener for Krups XN761510** ([Juraprofi, item 19782](https://www.juraprofi.de/Nespresso-Ersatzteile/Krups/Gehaeuse-und-Wassertank/Ventiloeffner-fuer-Krups-XN761510-Nespressomaschine::19782.html)) | Base. Screwed onto the base plate behind the tank. Contains spike, lip seal and strainer. The spigot pointing down goes directly into the hose to the pump |
| **Complete water tank for Krups Nespresso Citiz** ([Juraprofi, item 19677](https://www.juraprofi.de/Nespresso-Ersatzteile/Krups/Gehaeuse-und-Wassertank/Wassertank-komplett-fuer-Krups-Nespresso-Citiz::19677.html)) | “Organ donor”: Bought only for its bottom, in which the valve is fitted tightly from the factory |
| Acrylic glass sheets (PMMA) | Side walls, bottom, lid of the custom reservoir |
| Acrifix 116 or 192 | Glue acrylic to acrylic |
| 2K acrylate adhesive (e.g. UHU Plus Acrylit, Stabilit Express) | Glue the Nespresso bottom to acrylic |
| 2 U-profiles (aluminum or plastic) | Vertical guide |
| Cable ties | Secure the hose on the spigot |

## Build

1. **Prepare the donor part.** Saw a rectangular plate (e.g. 5 × 5 cm) with the valve in the middle out of the bottom of the Nespresso tank. Do not cut directly at the valve, the edge serves as a flange. Sand the edges flat.
2. **Build the acrylic body.** Cut walls and bottom to size, saw a suitable window for the flange into the bottom. Glue the acrylic parts **only with Acrifix**. That is a cold-welding agent: The edges fuse and become tight and clear.
3. **Glue in the flange.** Here two different plastics meet (Nespresso tank presumably SAN or ABS, open in issue [#226](https://github.com/Johannes-roth/paludarium/issues/226); plus acrylic). Acrifix does not work reliably here. Therefore **2K acrylate adhesive**, fill the gap completely and let it cure. The joint must withstand the pressure when placing on the spike.
4. **Mount the guide.** Two U-profiles vertically on the back wall or on the base cabinet. The reservoir runs in them like a sled and meets the spike straight and centered. Without a guide it can tilt, leak or bend the spike.

## Operation and safety

- **Venting:** The lid needs a small hole (1–2 mm). Otherwise a vacuum develops during suction, delivery stops or the reservoir deforms.
- **Secure the hose:** Tighten the hose on the spigot of the base with a cable tie.
- **Label the hoses** “ATO” and “FERT” at both ends (E211): swapped, the ATO pump would draw fertilizer ([failure analysis](../hardware_design/failure_analysis.md), FG40).
- **Each reservoir fits only on its own base** (E216): put on the wrong base, the ATO would pump fertilizer as well, and a label hardly helps when inserting blind ([failure analysis](../hardware_design/failure_analysis.md), FG42). The fertilizer reservoir is the smaller one, because much less fertilizer is used. Smaller alone is not enough, it would fit into the wider guide of the RO reservoir: the coding has to work in both directions. Its form is set with the dimensions (issue [#225](https://github.com/Johannes-roth/paludarium/issues/225)).
- **The pump is the second valve.** Between base and pump there is always liquid. This section is sealed only by the peristaltic pump, whose rollers pinch the hose shut at standstill. This applies to the DFR0523 (ATO) as well as to the fertilizer pump. Consequences:
  - Before changing a hose in the pump head, **lift off the reservoir first**. Then only the hose contents run out.
  - Check that the pump clamps reliably at standstill (issue [#181](https://github.com/Johannes-roth/paludarium/issues/181)).
- **Siphon effect:** If the bottom of the reservoir is higher than the hose outlet in the tank, the liquid wants to flow by itself. If it is lower and the outlet dips into the water, water from the tank wants to flow back into the reservoir. In both cases only the pump holds against it. Obvious remedy: End the **outlet above the waterline**, then nothing can flow back. Open ([open_questions](../project/open_questions.md), “Siphon effect”).
- **New leak point at the reservoir location.** Base, seal and glue joint are places where it can drip, and the pump seals only the section behind the base. A leak sensor at the reservoir location is nevertheless not planned, because the reservoir holds little (E7, V58).
- **Size of the RO reservoir:** The limit from E7 applies. The free space in the tank exists only because the target level of the ATO lies below the rim ([paludarium](paludarium.md), “Little margin”). How large the RO reservoir may become as a result is open ([open_questions](../project/open_questions.md), “Reservoir vs. passive protection”). The custom build has the advantage that the volume can be matched exactly to this.

## Maintenance

| Interval | Task |
|---|---|
| Every few months, when filling | Clean the strainer of the base with warm water and a small brush. Liquid fertilizer crystallizes easily, and biofilm settles |
| As needed | Clean the reservoir inside. Transparent acrylic lets light through. If algae or biofilm grow, mask the reservoir from the outside and leave a narrow viewing strip for the fill level |

## Remaining amount and reservoir change

A **load cell under the base plate** (HX711) could weigh the remaining amount directly, because the reservoir always stands at the same place on the base. That would make the time-based counter of the DFR0523 more accurate. That is an idea for later ([open_questions](../project/open_questions.md), “Ideas for later”). A reservoir change is not detected by the device, not even via a contact “reservoir seated”: It is entered in the web app (E55, V38).

## Rejected

Rejected are industrial quick couplings and blind-mate couplings (V25) and gluing with aquarium silicone (V26), the reasons are in [decisions](../project/decisions.md).

## Open

The open questions on the reservoirs (location, siphon effect) are in [open_questions](../project/open_questions.md) under “Reservoirs”, the tasks are issues: dimensions [#225](https://github.com/Johannes-roth/paludarium/issues/225), material of the reservoir bottom [#226](https://github.com/Johannes-roth/paludarium/issues/226), hose transition [#227](https://github.com/Johannes-roth/paludarium/issues/227), compatibility with fertilizer [#228](https://github.com/Johannes-roth/paludarium/issues/228).
