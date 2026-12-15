---
type: topic
status: current
description: Circulation pump JYC-D1022 (flintronic D1) as a replacement for the DOOA pump, with selection, labels, technical data and connection.
decisions: [E76, E95, E99]
---
# Circulation pump: replacement for the DOOA pump

**Source of the data:** from photos of the packaging and the pump ([E76](../../project/decisions.md)). `[nameplate]` = engraving on the pump, `[measured]` = tried out ourselves, `[estimate]` = our own derivation.

A pump from Amazon is used instead of the Terra 30's original pump. The packaging and the pump itself give different names and numbers, so everything is gathered here in one place.

## Selection

Several pumps were tried. This one was the **quietest** (important in the bedroom), and the **flow rate fits** the cascade `[measured]`. Which other pumps were tested is not recorded.

## Labels and technical data

**How to find it again:**

| Source | Label |
|---|---|
| Retailer name (Amazon listing, packaging) | **flintronic D1** |
| Packaging label, product line | “Submersible pump”, “FLI-A7-CE标-加工成品-3W USB (D-1022)”, Chinese “直流水泵底吸” (DC water pump, bottom suction) |
| Pump itself (engraving) | **JIAYAOCHENG JYC-D1022**, “DC Submersible Pump” |
| Other numbers on the packaging label | X001Z10169 (barcode), 3040711, D4976814 (meaning unclear, probably retailer/warehouse numbers) |

**Technical data (engraving on the pump)** `[nameplate]`: DC 5 V, 1–3 W, Hmax 0–120 cm, Qmax 0–150 L/h, IPX8 (permanently submersible), CE mark. Square housing, black cable.

**Manufacturer according to the packaging:** Shenzhen Xing Jia Yi Ke Ji You Xian Gong Si (China, Shenzhen). EU representative: Buren Sp. z o.o., Warsaw (info@buren.pl). UK representative: Legaltank Ltd, London. The pump carries the brand name Jiayaocheng, sold as flintronic: it is the same pump, the packaging gives the retailer name, the pump itself the manufacturer name.

**On the confusing information:**
- “**3W USB**” on the packaging means: a 5 V pump with a USB plug (USB supplies 5 V). The pump itself needs no USB protocol, just 5 V DC. **Connection (E95, E271):** cut off the USB plug and solder on a barrel plug that fits the output socket X17 in the enclosure wall, center plus, labeled “PUMP 5 V” like the other outputs (E80). The metal housing of the USB plug must not touch the switched negative.
- “**1–3 W**” is the range it works in depending on back pressure. For the power planning the maximum value of 3 W counts (approx. 0.6 A, [power_supply](../power_supply.md)).
- “**Hmax 120 cm**” and “**Qmax 150 L/h**” are maximum values that are not reached at the same time. In the Terra 30, lift height and flow rate controller act as brakes, so the real flow is lower `[estimate]`.

**Open:** Does the output suffice for a half-filled cascade spillway (a requirement for the Mistflow)? See issue [#183](https://github.com/Johannes-roth/paludarium/issues/183).
