---
type: topic
status: current
description: "Arduino sketch for the piezo test on the breadboard (issue #457): plays the sounds of sets A and B of the HMI prototype at 5 V or through the 12 V stage, single tones, volume as duty cycle and a frequency sweep over the Serial Monitor, wiring, setup and what to listen for."
decisions: [E85, E121, E182]
---
# Piezo test (breadboard)

> **Result (19.12.2026):** the piezo runs on 5 V only, the 12 V stage was dropped with E276 (loudest at approx. 3000 Hz, [buzzer](../../../hardware_design/display_and_controls/buzzer.md)). This README and the sketch document the test as it was run, including the 12 V stage.

A test tool for the piezo LS1, for issue [#457](https://github.com/Johannes-roth/paludarium/issues/457): it decides whether the **12 V stage** (E85) is fitted before boards C and E are soldered (#452), so that the wiring over X6 is planned once (E229 (6)). It is **not the firmware**: that is ESP-IDF in [`src/firmware/`](../../firmware/README.md). The sketch runs in the Arduino IDE and drives only the piezo: no load, no main switch, no heartbeat. Like the [display test](../display_test/README.md) it is controlled with short commands in the Serial Monitor.

It holds the sounds of **sets A and B** of the [HMI prototype](../../hmi_prototype/README.md#sound) as a copy of `src/hmi_prototype/js/sounds/sets.js` (19.12.2026), each tone `{hz, ms, volume, glide}` as there. If the sets change in the prototype, copy them into the sketch again.

## Wiring

On **breadboard 1** (display test): it has the 5 V rail (5 V supply, also feeds the 5V pin of the ESP32) and no ATtiny. The matrix stays dark without its sketch (R20 holds OE High). Parts and nets as in the [connection table](../../../hardware_design/connection_table.md), group E (rows E06–E11). The same list with the reasons is in the [comment on #457](https://github.com/Johannes-roth/paludarium/issues/457#issuecomment-7867154710).

**5 V path (always):**

| Part | From | To |
|---|---|---|
| D1 1N5819 | anode at `+5V` | cathode (ring) at node “K” |
| R29 100 Ω | node “K” | LS1 plus |
| R30 1 kΩ | LS1 plus | LS1 minus (directly across the piezo) |
| LS1 minus | | Q5 collector |
| Q5 BC547 | emitter at GND | |
| R27 4.7 kΩ | ESP32 **GPIO17** | Q5 base |
| R28 100 kΩ | Q5 base | GND |

**12 V stage (for the comparison):**

| Part | From | To |
|---|---|---|
| R31 100 Ω | 12 V+ **on breadboard 2** | the wire to breadboard 1 → Q6 emitter |
| Q6 BC557 | collector at node “K” (D1 cathode, before R29) | |
| R33 10 kΩ | Q6 base | Q6 emitter (off without a signal) |
| R32 10 kΩ | Q6 base | Q7 collector |
| Q7 BC547 | emitter at GND | |
| R34 10 kΩ | ESP32 **GPIO3** | Q7 base |
| R35 100 kΩ | Q7 base | GND |

- **GPIO3 instead of MCP GPA7:** breadboard 1 has no MCP23017, so a spare ESP32 pin switches Q7 (GPIO3, one of the three spare pins, E182). It is a strapping pin and an input at start: R35 keeps Q7 off until the sketch drives it Low. In the device it stays GPA7 (connection table row E11).
- **12 V:** from the GST220A12 through X2 of the test board, as on breadboard 2. Its fuse holder is empty, so these 12 V are not fused. Therefore **R31 sits on breadboard 2**, one leg in the 12 V+ row (the row of the Q1 source), the other in a free row; from there a red wire goes to the Q6 emitter on breadboard 1, a black wire joins the two GND rails. The wire then carries only 12 V through 100 Ω: if it lands in a wrong row, at most approx. 120 mA flow, and on the 5 V rail it cannot pull 12 V. The circuit is the same as in the table. The ESP32 of breadboard 2 stays without USB, so Q1 stays off.
- **Transistors** (flat side towards you, legs down): BC547 and BC557 both C – B – E from left to right.
- **LS1 polarity:** by the datasheet plus is a black dot on the top, possibly under the sticker ([#328](https://github.com/Johannes-roth/paludarium/issues/328#issuecomment-7867176748)). Without a visible dot either way round is fine for this test.

With 12 V on, Q6 puts 12 V through R31 on node “K”, D1 blocks the way back into the 5 V. The piezo then gets about 12 V instead of about 4.7 V; the datasheet allows 1–30 Vp-p.

## Setup in the Arduino IDE

- Board package **esp32** by Espressif, version 3.x. Board **ESP32S3 Dev Module**, **USB CDC On Boot: Enabled** (the output goes over the port “USB”). No library needed.
- Upload over the port “USB”. After an Arduino sketch the firmware later needs the manual download mode (hold BOOT, press RST).
- The sketch does not drive the matrix pins, so BOOT is harmless here; with the display test it is not (GPIO0 is matrix G1).
- Serial Monitor: **115200** baud, line ending **Newline**. `h` shows the list.
- **Order:** 5 V supply on, then the power strip for the 12 V, then USB. Off in reverse.

## Commands

One command per line (Enter sends it).

| Command | What |
|---|---|
| `a <name>` / `b <name>` | a sound of set A or B, e.g. `a alarm`, `b detent`. Names: `detent`, `detent_back`, `end_stop`, `click`, `confirm`, `start`, `advance_warning`, `warning`, `alarm` (`l` lists them). An empty `detent_back` plays `detent`, as in the prototype |
| `t hz [ms] [volume]` | one tone, e.g. `t 4000 1000 100` (default 1000 ms, 100 %) |
| `w [from] [to] [step] [ms] [volume]` | sweep, default `w 1000 8000 100 150 100`: every pitch is printed as it starts. At most 128 steps |
| `5v` / `12v` | 5 V, or the 12 V stage on. Switches only while silent: a running sound stops |
| `f 0-100` | volume factor in % for all tones (starts at 100) |
| `s` | stop |
| `i` | info: stage, factor |
| `h` | the list |

**Volume:** 100 % of a tone is **50 % duty cycle**, a symmetric square wave, the cleanest and loudest sound (buzzer.md, “at full duty cycle”). A volume of v % gives v % of that, times the factor: `t 4000 1000 50` with `f 100` runs at 25 % duty cycle. Quieter this way also means thinner and more rasping (buzzer.md, “Duty cycle”): that is one of the things to listen for. This mapping is the one of this tool only; the firmware sets its own after the listening test. **The duty cycle does not scale the loudness in proportion:** the fundamental of a square wave grows with sin(π × duty cycle), so 17.5 % duty cycle (`f 35`) is still about half as strong as 50 %, not a third. The steps between sounds are therefore smaller than in the browser, and `f 35` is louder than “quiet” (35 %) in the prototype: find “quiet” by ear. Pitches are clamped to 100–20 000 Hz, a tone to 10 s. Gliding moves the pitch in a straight line to the next tone, one step per millisecond, as the browser does.

## What to listen for

1. **Resonance:** `w` at 5 V, then the range around the loudest pitch finer, e.g. `w 3000 5000 50 300`. The datasheet says 4000 ± 500 Hz. Note the loudest pitch.
2. **Alarm at 5 V:** `a alarm` and `b alarm` at factor 100, in the bedroom, door closed, with the piezo roughly as far from the bed as the device will be. **Would it wake you?** Then turn the factor down (`f 50`, `f 30`, `f 15` …) until it is “quiet”: at which factor is it still noticed?
3. **Alarm at 12 V:** the same after `12v`. How much louder is it? Is the difference needed?
4. **Interaction sounds at 5 V:** `detent`, `end_stop`, `click`, `confirm` of both sets at their own volumes (they are quieter through the duty cycle). Do they still **sound good**, or thin and clicking? Turn the factor down until they are quiet enough for the night: is the sound still clean there?
5. **Interaction sounds at 12 V** for comparison: do they sound fuller at the same loudness (factor lower)? That is the idea of the 12 V stage in buzzer.md: quieter by voltage with the same sound.
6. **A against B:** every sound in both sets.

The piezo sits on the breadboard without its enclosure: in the device it sounds different (enclosure, sound opening). The result goes into [#211](https://github.com/Johannes-roth/paludarium/issues/211) and [`buzzer.md`](../../../hardware_design/display_and_controls/buzzer.md), the decision on the 12 V stage gets an E number.
