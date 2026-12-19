---
type: topic
status: current
description: "Click prototype of the operation on the device in the browser: its tabs, columns and the panel Emulator, how to operate it with the keys, what each file does, the looks of the matrix including the diffused one, the steps and the brightness of the panel as the firmware shows them with the fade preview, the overview map, zones, page templates and building blocks with their switches, the motion (transitions, easing, presets, slow motion and single frames), the structures B and C, the scenarios with time lapse, the tasks with a protocol and the paths in every structure, the type tester with the pixel fonts and loading a font, the icon editor, the sound editor with RTTTL, saved choices and the marks “decided”, how the tool is to be built in the next steps, and where the prototype chooses because the concept is silent."
decisions: [E56, E59, E60, E61, E62, E63, E64, E65, E220, E228, E235]
---
# HMI prototype

Click prototype of the [HMI work package](../../project/project_plan.md#hmi-work-package): the matrix with exactly 64 × 32 pixels in the browser, operated like the encoder. It needs no firmware. What is decided with it goes into [`ux_design/`](../../ux_design/) and [decisions](../../project/decisions.md), not here (E220).

## Open it

Double-click `index.html`, it opens in Chrome. No server, no installation, no build step: the files are plain JavaScript, loaded as classic `<script>` tags (E220).

| Input | Effect |
|---|---|
| Arrow keys left/right | One detent each. The main way (user, 12.11.2026) |
| Enter or Space | Press. Holding the key is one press |
| Click on the matrix | Press |
| Mouse wheel | Extra, two modes under “Emulator” › “Input” in the top bar: **Mouse** counts every wheel event as one detent, **Trackpad** sums up the small events. The status line shows the size of the last wheel event |
| P · . · S | Pause and go on · one frame of the panel further · slow motion 1× ½× ¼× ⅒× ([Motion](#motion)) |

The keys work even when a control on the side was used last: every control gives the focus back after a change. Only a slider keeps the arrow keys while it is dragged, and a field to type in (the own texts of the type tester, the name of an icon) keeps them while the cursor is in it.

## Files

| File | Task |
|---|---|
| `index.html` | Page with the tabs, the three columns and the matrix, loads the scripts in order |
| `style.css` | Look of the tool (not of the matrix) |
| `js/config.js` | Values of the real hardware: resolution, LED pitch, detents, starting values for frame rate, color depth and brightness |
| `js/clock.js` | **The clock** the whole prototype runs on: follows the browser, or slower (slow motion), stands still (pause), moves on by one frame of the panel |
| `js/ui.js` | Controls of the tool: segmented switch, on/off switch, slider with its value, sections that fold in and out and remember it |
| `js/url_state.js` | Keeps the open tab and the chosen variants in the address after “#”, so that a link opens the same view |
| `js/variants.js` | **The switches** for comparing variants: the zone grid, one switch per building block, the timeout and the motion (style, duration, easing per element, the presets), each with its options and the item of open_questions it serves. The first option is the starting value unless a switch names its `start`. Also the marks “decided” |
| `js/store.js` | **Saved choices:** remembers every choice in the browser and restores it at the start, “Save as file” and “Load file” |
| `js/layout.js` | **Zones** (the 32 rows cut into status bar, top, middle, bottom, pagination) and **page templates** (which block sits in which zone) |
| `js/blocks.js` | **Building blocks:** one drawing function per block, each in the variants of its switch, clipped to its zone. The firmware is to be built the same way later |
| `js/motion.js` | **Motion:** the easing curves, the end stop, the breathing, and the transitions that put the old and the new page onto the matrix. No DOM, so that it can be tested without a browser |
| `js/panel_light.js` | The steps and the brightness of the panel as the firmware and its library show them: CIE table, bit planes, OE window, back to sRGB for the screen (#267) |
| `js/matrix.js` | Frame buffer of 64 × 32 RGB pixels and its drawing: LED look, flat or diffused, with the steps and the brightness of `panel_light.js` |
| `js/input.js` | Keys, click and mouse wheel become turn (+1/−1) and press |
| `js/test_scene.js` | Test image: frame, color bars, gray ramp, breathing pixel and a dot moved by the encoder, and the fade preview. A view of its own to check the emulator and the hardware limits |
| `js/fonts.js` | **The fonts:** the list of fonts, measuring, breaking into lines and drawing a text, reading a BDF file, writing a font as a font file. The format of a font is at the top of the file. No DOM, so that it can be tested without a browser |
| `js/fonts/*.js` | **One file per font,** bitmap data the firmware can take over (E220): `placeholder_3x5.js` (the font since step 1) and the X11 fonts `fixed_4x6.js`, `fixed_5x7.js`, `fixed_5x8.js`, `fixed_6x10.js` ([Type tester](#type-tester)). A further font is a further file and a `<script>` line in `index.html` |
| `js/font_loader.js` | “Load font” of the type tester: BDF, TTF, OTF, WOFF or a font file of the tool, kept in the browser, and “Save as font file” |
| `js/interface_texts.js` | The interface texts of the [glossary](../../project/glossary.md#interface-texts), **written by `make_texts.js`**: do not change it by hand |
| `make_texts.js` | Writes `js/interface_texts.js` from the glossary: `node src/hmi_prototype/make_texts.js` after the table “Interface texts” changed. `tests/type_test.js` fails while it is not up to date |
| `js/sounds.js` | **The sounds:** the events that make a sound, the sets A and B, RTTTL in and out, the sets as a sound file. The format of a tone is at the top of the file. No DOM, so that it can be tested without a browser |
| `js/sounds/sets.js` | **The sound sets of the repo,** data the firmware can take over ([Sound](#sound)), exactly as “Save sounds as file” writes them ([Sound](#sound)) |
| `js/sound_player.js` | Plays the tones as a square wave in the browser, also the sounds of the click-through |
| `js/device_serial.js` | Web Serial (Chrome) to the piezo test on the breadboard ([`piezo_test`](../breadboard/piezo_test/README.md)): sends the lines of `sounds.js` and passes the answers on |
| `js/sound_scene.js` | The tab **Sound:** the events in the left column, the picture and the table of the tones, RTTTL |
| `js/type_scene.js` | The tab **Type & icons**, half “Type”: the text on the matrix, the fonts and texts in the left column, the sheet under the matrix. Switches to the icon editor for the half “Icons” |
| `js/icons.js` | **The icons:** the list, picking the size that fits, drawing, editing, kept in the browser, the set as an icon file. The format is at the top of the file. No DOM, so that it can be tested without a browser |
| `js/icons/set.js` | **The icon set of the repo,** bitmap data the firmware can take over (E220), exactly as “Save icons as file” writes it ([Icon editor](#icon-editor)) |
| `js/icon_editor.js` | The half “Icons” of the tab: the list of icons, the grid to draw on with its tools, the sizes, the preview on the matrix |
| `js/structures/variant_a.js` | **Structure as data:** rows, pages, buttons and their conditions after E59–E66. How it is built is explained at the top of the file. A further variant is a further file that registers e.g. `HMI.structures.c`, and a `<script>` line in `index.html` |
| `js/structures/variant_b.js` | **Structure B, “enter a page with a press”:** made from the data of A, see [Structure B](#structure-b-enter-a-page-with-a-press) |
| `js/structures/variant_c.js` | **Structure C, “two groups”:** B with the menu split into the groups “Actions” and “Info”, both opened from the carousel, made from the data of B, see [Structure C](#structure-c-two-groups) |
| `js/device_sim.js` | The simulated device: alarm, lockout, ATO error, maintenance, actions and the component test, with placeholder values. It decides nothing about the device. Since step 6 also its own **device time** with time lapse and jumps, time of day, quiet hours, fog plan, measured values, the advance warning of the maintenance and the escalation of warnings and alarms ([Scenarios](#scenarios-and-time-lapse)) |
| `js/navigator.js` | **Navigation** from the structure file: focus chain, end stop, preselection, waking, timeout and home. It reports every move (page, focus, open, back, end stop, wake) for the transitions. No drawing, so it can be tested without a browser |
| `js/tasks.js` | **Tasks and paths:** the list of tasks with their situation and goal, the protocol of an attempt (turns, presses, seconds, mistakes) and the search for the shortest path in every structure file. No DOM, so that it can be tested without a browser ([Tasks and paths](#tasks-and-paths)) |
| `js/task_panel.js` | The sections “Task”, “Paths” and “Protocol” in the left column and the line of the running task under the matrix |
| `js/prototype_scene.js` | The tab “Click-through”: draws what the navigator says, the page (`drawPage`, what a transition moves) and what is on every page (`drawChrome`), both together as `drawView` for the pictures of the overview map, and fills the left column (situation, events) |
| `js/map.js` | The tab **Overview map**: every structure file as a map of rows and pages, a click opens the prototype there |
| `js/variant_panel.js` | The design options in the right column: “Zones”, “Blocks on a page”, “Blocks on every page”, “Display on and off”, “Motion” with its cards and curves, “Saved choices”, the marks ✓, and link, new window, reset |
| `js/zone_overlay.js` | The zone grid over the matrix, with the block of each zone and what overflows |
| `js/app.js` | Tabs, frame loop at the chosen frame rate on the clock, the panel “Emulator”, slow motion under the matrix, status line, real size with calibration |
| `tests/navigation_test.js` | Tests of the navigation: `node src/hmi_prototype/tests/navigation_test.js` (Node.js, no installation). The CI runs every file in `tests/` on a PR that changes the prototype ([`src/CLAUDE.md`](../CLAUDE.md#done)) |
| `tests/blocks_test.js` | Tests of the zones, templates and blocks: every page in every variant, what overflows, the countdown: `node src/hmi_prototype/tests/blocks_test.js` |
| `tests/scenario_test.js` | Tests of the scenarios: time lapse against the timeout, advance warning, escalation, quiet hours, fog plan, “Next event”, measured values: `node src/hmi_prototype/tests/scenario_test.js` |
| `tests/task_test.js` | Tests of the tasks and paths: what an input returns, the counts and mistakes of the protocol, a path in A and B for every task that reaches the goal without a mistake: `node src/hmi_prototype/tests/task_test.js` |
| `tests/motion_test.js` | Tests of the motion: the curves, the moves of the navigator, slide, cut, level, glide, end stop, waking, the presets and the clock: `node src/hmi_prototype/tests/motion_test.js` |
| `tests/icon_test.js` | Tests of the icons: the set of the repo, every icon a page names, the icon of a running action, picking the size, the set file written and read back, editing and back to the repo, a new size scaled, the icon on the status page: `node src/hmi_prototype/tests/icon_test.js` |
| `tests/sound_test.js` | Tests of the sounds: the sets of the repo, the set file written and read back, an event for every sound of the navigator and the device, quiet and louder, detent back, RTTTL in and out, editing, the confirmation after a command: `node src/hmi_prototype/tests/sound_test.js` |
| `tests/panel_test.js` | Tests of the steps and the brightness of the panel: the steps at 4 bits as `lit_share()` of the firmware, the transition bits at 6 and 8 bits (8 bits in the firmware, E235), the OE window, the default of the matrix, the fade preview: `node src/hmi_prototype/tests/panel_test.js` |
| `tests/type_test.js` | Tests of the fonts and the type tester: every font file, measuring and breaking, missing characters, reading BDF, a font file written and read back, `interface_texts.js` up to date, the switch “Font” on every page: `node src/hmi_prototype/tests/type_test.js` |

## Layout of the tool

**Five tabs** at the top. The open tab is in the address (`index.html#tab=map`), so a link or a second window opens the same view.

| Tab | Shows |
|---|---|
| **Click-through** | The prototype on the matrix, operated with the keys |
| **Overview map** | Every row and page of the structure ([below](#overview-map)). The keys keep operating the prototype here too, the frame on the map shows where the focus goes |
| **Type & icons** | Two halves, switched at the top of the left column: **Type**, pixel fonts side by side with every interface text, the texts too long for one line in red ([Type tester](#type-tester)), and **Icons**, the icon editor ([Icon editor](#icon-editor)) |
| **Sound** | The sounds of the piezo, one per event, in the sets A and B, with RTTTL ([below](#sound)). No matrix on this tab |
| **Test image** | Frame, color bars, gray ramp, breathing pixel and a dot moved by the encoder, to check the emulator and the hardware limits. The switch *View › Fades* in the left column shows white, orange and blue as a ramp and fading to black in 2 s |

**Three columns,** each column a stack of sections that fold in and out. A closed section shows its current values on the right of its title, the browser remembers which are open. The button “Design options” at the top right hides the right column, e.g. for a wide overview map. The right column is as wide as one drags it at its left edge, from 290 to 760 px, a double click sets it back to 360 px, the browser remembers the width. The window limits it: next to the left column the middle keeps 700 px, room for the matrix at 10 px per LED, so in a window of 1280 px the column is 310 px wide. A window made larger again gives the remembered width back (user, 15.11.2026: the design options were too tight). A row of choices that does not fit there wraps into a second line instead of cutting its labels off.

- **Left, the situation:** on top the *Task*, *Paths* and *Protocol* of step 6b ([Tasks and paths](#tasks-and-paths)), then what the device does by itself. *Alarms and errors* (none, the warnings “Temp. high” and “Conduct. high”, each about a measured value, or the alarm “Water in device”, watchdog lockout, ATO error), *Device by itself* (an automatic fog session, maintenance started or ended in the web app) and *Events* of the simulated device. On the tab “Test image” it says what the test image shows.
- **Middle, the matrix,** under it the **playback**, the **line of the running task** (its counts while it runs, the result at the end, only while there is a task, step 6b) (slow motion 1× ½× ¼× ⅒×, pause, one frame further, and what moves right now, e.g. “page change · frame 4 of 12”, [Motion](#motion)) and the **status line**: the focus chain of the current row, every page and its buttons in brackets, the station with the focus marked (e.g. “Temp. high → [Seen] → Temperature → Conductivity → Menu”), then what the timeout does next (“dark in 12 s”, “home in 8 s” during maintenance, “stays on: a part of the test is on”), in red what **overflows** on this page (e.g. “overflows: top (title)”, also without the zone grid), the counted detents and presses, the last sound (E66, played since step 7c, [Sound](#sound)) and the frame rate.
- **Right, the design options:** only what is to be decided (user, 13.11.2026).
  - **Variants:** the structure file, then **Copy link**, **New window** (opens the same variants, to switch one there and compare side by side), **Reset** (all switches back to their starting values) and **Show decided ✓** (every switch marked ✓ back to its decided option).
  - **Zones, Blocks on a page, Blocks on every page:** the switches of step 4, see [Zones and building blocks](#zones-and-building-blocks).
  - **Display on and off:** the timeout, dark after this time without input (E64).
  - **Motion:** everything that moves on the matrix, see [Motion](#motion).
  - **Saved choices:** see [Saved choices and the marks “decided”](#saved-choices-and-the-marks-decided).
- **The test image and the tabs “Type & icons” and “Sound”** have no design options: there the right column is not shown.

**Emulator,** a panel under its button in the top bar: how the browser shows the panel, not the design, so not in the columns (user, 13.11.2026). The button shows the look and the size. It closes with Escape, the button or a click outside, the arrow keys keep turning the encoder while it is open.

- **Matrix:** the look LED (round dots with gaps, an LED that is off stays a dark dot), flat (squares, for drawing) or **diffused**: the panel behind a translucent white plastic, the light spreads from round LEDs (user, 13.11.2026). Two sliders for diffused: **Diffusion** (how far the light of one LED spreads, in mm, starting value 0.5 mm) and **Room light** (how bright the plastic itself looks, 0 % is a dark room). An approximation to compare variants, the real look depends on the plastic and its distance to the LEDs and is checked on a sample. Then the size in pixels per LED, or **real size** 80 × 40 mm: calibrate once with a bank card against the screen, the browser keeps the value.
- **Hardware limits:** frame rate, color depth and brightness, as the firmware shows them (E228, E235, issue #267, `js/panel_light.js`). Not the look of the LEDs, only which values exist, where the steps lie and what dimming does.
  - **Color depth** 8 bits by default, as in the firmware (E235): **256 values per color.** The library maps every 8 bit value through its CIE 1931 table and rounds to steps that are even in light. At 8 bits it shortens the OE window of the four lowest bit planes (transition bit 4 at 10 MHz), rounded to whole clocks, and the prototype does the same. At 1 OE clock these planes light too long or not at all. On the screen the light is shown converted back to sRGB, so colors stay as they are and only the steps show. 4 and 6 bits to compare: at 4 bits **16 values per color**, big jumps near black and **the darkest values are black** (8 bit values below 55).
  - **Brightness** as the OE window, 1 to 30 of 32 clocks per row (E232), with *Night* (1 clock) and *Day* (30). It scales the light after the rounding and costs no steps. *Eye adapted to the brightness* shows full white of the setting as white, so that the steps at night can be seen on a monitor in a lit room.
  - **For states use few, clearly different values,** e.g. 255 / 194 / 122 / 0 (steps 15 / 8 / 3 / 0 at 4 bits). Whether a dim state is still visible at night is checked on the breadboard.
  - Not simulated: the white balance (it corrects the reddish white of this panel, a monitor is already neutral; with red at 210 as in `kWhiteBalance` of the firmware, red stays black up to the value 66, not 54). Settings of earlier versions for gray levels and brightness are not taken over.
- **Sound:** the sounds of the click-through on or off, and the volume of the speakers (starting value 30 %). Kept with the settings of the emulator.
- **Input:** the keys at a glance and the mode of the mouse wheel.

Controls: a **segmented switch** (a row of buttons, one pressed) where two to five short options are compared, so that all of them stay visible; an **on/off switch** for states of the device; a slider with its value for numbers; a select only where the list can grow (the structure files).

## Zones and building blocks

Step 4: the screen is built from **building blocks** in **zones**, and every block can be switched between variants, so that the open questions of open_questions, “Operation on the device”, can be compared on the matrix. The switches decide nothing: their first option is what the prototype showed before, the user decides later (user, 13.11.2026).

- **Zones:** the 32 rows from top to bottom are status bar, top, middle, bottom and pagination. Presets *No bar* (0 · 14 · 8 · 9 · 1 rows), *Bar 6* (status bar in the 3 × 5 font) and *Bar 8* (status bar in a 5 × 7 font, a quarter of the screen), *Tall* (0 · 7 · 6 · 18 · 1, a tall bottom zone for buttons one under the other), or the rows of each zone with a slider, the middle gets the rest. Without a row of its own the pagination lies on the lowest row of the bottom zone.
- **Zone grid over the matrix** (switch “Show the zones on the matrix”): a dashed line around every zone and on the right its name, its rows and the block the template puts there.
- **Overflow:** every block is clipped to its zone. What does not fit is not drawn and the zone turns red, on the matrix and under the picture on the overview map (“overflows: top”), with the reason where the block knows it: “2 lines, room for 1” for a title or text that wraps, “no room for the focus mark” for a frame that does not fit. So the map shows at once which pages a zone grid does not fit, e.g. the two-line titles under a status bar.
- **Page templates** in `js/layout.js`: *status* (title, icon and large value), *text* (title, text, buttons: alarm, lockout, ATO error, info, component test), *action* (title, countdown, buttons: maintenance, a running action) and *entry* (title that is itself pressed: menu entries, “Back”, “Menu”). A page names its template in the structure file, otherwise its kind decides. The map names the template under every picture.
- **Building blocks** in `js/blocks.js`: title, text, large value with icon, countdown, buttons, and on every page the pagination, the maintenance indicator, the status pixels and the status bar. Each switch in the right column names on the right of its label the item of open_questions it serves, and under it what the chosen option does, so that e.g. “Slide” and “Shared axis” can be told apart without hovering (user, 13.11.2026). The switches and their options are only in `js/variants.js`.
- **Status color in the page** (user, 13.11.2026): the color of the state of what the page shows, in its content instead of only in the status pixels: the title, the value, the icon or a vertical line left of the title. A measured value is colored by its own state (the temperature yellow while “Temp. high”, the conductivity stays green), an alarm by its level, lockout and ATO error red. A page names its state in the structure file (field `state`), pages without one (menu, info, test) stay white.
- **Status bar:** shows the temperature, where one is (only the row, e.g. “MENU”: the position is what the pagination shows) or nothing, normal (gray on dark) or **inverted** (dark text on a lit bar over the whole zone, user, 13.11.2026).
- **Signs of a change of level:** “˄ Back” and “Menu ˅” point where a change of level moves the page, up and down; “‹ Back” and “Menu ›” as before. ‹ › contradicted the vertical motion (user, 13.11.2026).
- **Font** (switch under “Blocks on every page”, open_questions, “Pixel font and labels”): every text of the page and the status bar in the placeholder or one of the X11 fonts of the [type tester](#type-tester), or **Tester**: the font on the matrix of the type tester, also a loaded one. A taller font makes zones overflow, the zone grid shows where.
- **Focus:** a frame around the text, a line under it, or only brighter text. Inverted text (dark on lit) is not among them, it cannot be read on the LEDs (user, 12.11.2026).
- **Feedback of 15.11.2026** (user), each a switch like the others:
  - **Value: Left or Centered** centers the measured value of a status page, together with its icon and its alert. The title has its own switch.
  - **Buttons: Stacked** puts the buttons one under the other. The bottom zone shows as many as it holds (one in 9 rows, two in the 18 rows of the zone grid *Tall*, with a frame around the focus). With more, the list moves so that the button with the focus is seen, and a small sign at the right edge says that there are more above or below.
  - **What can be pressed** tells a button, a menu entry, “Back” and “Menu” apart from a text that only informs, also while it has no focus: *Plain* (as before), *Box* (a dim frame, two boxes in a row share an edge), *Brackets* (only the sides of that frame, like [Seen]), *Dotted* (a dotted line under it, the focus line is solid) or *Color* (one color for everything a press triggers). A button that is done (“Seen” after the press) loses the look. Box and brackets cost width: “Seen” and “Stop fogger” no longer fit side by side in the 3 × 5 font, the zone turns red.
  - **Warning about a value: Own page or On the value page.** On the value page there is no special page “Temp. high”: the status page keeps its title “Temperature”, shows the alert after the value, gets the button “Seen” like the alarm page (E63) and the dot of the alarm in the pagination. Where the prototype chooses: the page stands at the far left meanwhile, where the alarm page would stand, so that waking shows it and “hard left” stays the most important thing (E60, E62). The focus stays on the page one looks at when it moves (E63). An alarm that is about no value (the leak), the lockout and the ATO error keep their pages. With the button the value has only the middle zone: the large value overflows there.
  - **Alert next to the value: Arrow or Words,** in yellow for a warning and red for an alarm: an arrow up or down, or “too high” and “too low”. Where the line is full, the words leave the unit out (“28.4 too high”).
  - **Chevrons** (under “Blocks on every page”): ‹ and › at the left and the right edge, 3 × 5 LEDs, while a turn leads to a page. None at an end stop, none inside an entered page of structure B. *With motion:* after a turn the chevron of its direction lights up and is pulled one LED along with the page, then comes back, in 260 ms. They stay where they are while the page slides. The page keeps 3 columns free on each side for them, so a line holds one or two characters less. With “Status pixels: Edge” the right chevron shares its place.
- **Value on status pages:** *Normal*, *Large* (the placeholder font doubled) or *Number large* (the number doubled, the unit in the normal font on the same baseline). A status page has no buttons, so its template gives the value the bottom zone too, the zone grid names it “value (no buttons)”: the large value needs 10 rows, the middle alone has at most 8.
- **In the address:** every switch that differs from its starting value, e.g. `index.html#zones=8-9-9-1&countdown=bar&timeout=20`, and `grid=1` for the zone grid.

## Motion

Step 5: everything that moves on the matrix, in the section **Motion** in the right column (user, 13.11.2026: snappy and modern). The switches decide nothing, like those of step 4.

**Where the matrix moves,** one card each, with the item of open_questions it serves:

| Card | What moves | Styles | Further |
|---|---|---|---|
| Page change | A turn to the next page of a row | Slide (both pages by the whole width), Shared axis (a way of 10 LEDs, the old page fades out, the new one in), Fade, Cut | Duration, easing |
| Change of level | Opening a row (Menu, Info, Test) and “Back” | the same, but **vertical**: down a level the new page comes from below, “Back” from above, so that a change of level looks different from a turn (“Mental model of the navigation”) | Duration, easing |
| Focus on a page | From the page to a button and from button to button | Glide (the frame or the line moves and changes its width), Cut | Duration, easing |
| End stop | The bounce (E60) | Spring (out, back with an overshoot, settles), Nudge (out and back once), Off | Way in px, duration |
| Display on and off | Waking and going dark (E64) | — | Fade in, fade out (0 = at once), easing |
| Pagination | The dots while turning | — | Fade in, stays, fade out |
| Breathing | The status pixels | Sine, Breath (in, out, a rest at the bottom) | Period; only in the dark or on every page too |

- **Every card** has the same parts: its style, its duration in ms with the **frames of the panel** next to it (“200 ms · 12 frames” at 60 fps, it follows the frame rate of the emulator), its easing, and a **curve** of what the element does over its duration. While it moves on the matrix, a dot runs along the curve. The closed card shows its values and a small curve.
- **Easing:** Linear, Out (fast start, soft stop), In-out, Expo (most of the way in the first frames, then a long soft stop) and Spring (overshoots by about 4 % and settles).
- **Presets** at the top set the feel at once: **Snappy** is the starting value, **Calm** is slower and softer, **Cut** is what the prototype showed before step 5. They do not change “Movement” and “Breathes”, which are design options of their own. No preset pressed: own values.
- **Movement:** *Whole LEDs* rounds every position to an LED, *Sub-pixel* shares the light of an LED between two positions: softer, but blurrier while moving. The panel can do both with its steps of brightness.
- **Only the page moves.** The status bar, the pagination, the maintenance indicator and the status pixels stay where they are and change at once.
- **Playback under the matrix:** slow motion holds every frame of the panel longer instead of making up frames in between, so that the frame rate stays a limit of the panel; pause stops the whole prototype, the simulated device included; “Frame ›” moves on by exactly one frame of the panel. A turn while paused starts its transition, which then goes on frame by frame. Not saved: the tool always opens at 1×.
- **How it is built** (`js/motion.js`): the page is drawn into a picture of its own, the transition puts the picture shown before (A) and the new page (B) onto the matrix with an offset and a brightness after the easing curve. A turn during a running transition starts the next one from what is shown at that moment.

## Scenarios and time lapse

Step 6a. The left column plays what the device does by itself, so that a situation of 30 min is seen in seconds (user and Claude, 12.11.2026).

- **Section “Time”:** the time of day of the device, large. **Time lapse** ×1, ×10, ×60, ×600: only the device runs faster, its clocks, countdowns and the escalation. The navigation, the timeout of the display and the motion stay in real time, so that a page change still takes its 200 ms. Pause (P) stops the device too. **+1 min, +10 min** jump, **Next event ›** jumps to 3 s before the next thing the device does by itself (its tooltip names it), so that one sees it happen. **Quiet hours** on and off (off = the day starts), **Fog plan**: a session of 10 min at every even hour ([FW-O05](../../software_design/requirements/firmware.md#fw-o05)).
- **Section “Measured values”:** temperature and conductivity as sliders. They fill the status pages, the test pages, the status bar and the body of the warning “Temp. high”. A value raises no warning, that is done by hand under “Alarms and errors”.
- **Advance warning** 2 min before the end of the maintenance ([FW-O08](../../software_design/requirements/firmware.md#fw-o08), E56), again after every “+30 min”: a soft tone, in the events and as “sound advance warning” under the matrix.
- **Escalation** after the table “Times per level, day and night” in [alarms](../../ux_design/alarms.md#times-per-level-day-and-night) ([FW-A03](../../software_design/requirements/firmware.md#fw-a03)): push, matrix on, piezo, louder, each step in the events with the time of day. The matrix turns on by itself after 5 min (alarm) or 30 min (warning), a warning in the quiet hours waits for the day start.
- **Switch “Warning keeps the display on”** in the section “Display on and off” on the right (open_questions, “Display on and off”).

## Tasks and paths

Step 6b: decisions with numbers instead of a feeling only (user and Claude, 12.11.2026). One list of tasks serves both, in `js/tasks.js`. Each task has a **situation** and a **goal**, e.g. “Acknowledge the alarm, woken at night”: quiet hours, alarm “Water in device” for 5 min, the matrix has just turned on by itself without a selection; the goal is “acknowledged”. The tasks so far: acknowledge an alarm woken at night, acknowledge a warning with the display dark, “Stop fogger” at the leak, re-enable after the watchdog lockout, start and stop a fog session, start, extend and end the maintenance, turn on the heater in the component test, read the firmware version.

- **Section “Task”** at the top of the left column: choose a task, **Start** sets up its situation on a fresh simulated device (the measured values are kept, time lapse, fog plan and alarms start afresh) in the structure shown. Then reach the goal with the keys. The line under the matrix shows the counts while it runs and the result at the end, e.g. “Done ✓ 2 turns · 1 press · 1.4 s · as the path”. **Give up** ends it. **Play path** lets the tool do it instead.
- **What is counted:** every turn and every press, the first one that only wakes included (E62). The seconds run from the first input to the goal, on the clock of the prototype, so slow motion slows them down and the time lapse does not; the time before the first input (reading) is kept apart. **Mistakes:** an *end stop*, an *empty press* (on a page without a button, E61) and an *other trigger*, a press that sends a command to the device without reaching the goal, e.g. “Seen” when “Stop fogger” was asked. The task goes on after a mistake.
- **Section “Paths”:** the shortest way to the goal in every structure file, found by the tool itself: it tries every turn and press from the situation (breadth-first search) until the goal holds, a branch with an other trigger is dropped. The table shows turns · presses per task and structure and the sum. Green: fewer inputs than the other structures, a tie marks nothing. The tooltip names every input (“→ wake · → Seen · ⏎ Seen”), a click plays it on the matrix, one input every 0.7 s after 1.2 s to see the situation; slow motion and pause apply, an input of yours stops it. Example: woken at night, A needs a turn and a press to acknowledge, B two presses (enter the page, “Seen”); B needs one press more to start fog, because “Fog” is a page with “Start”.
- **Section “Protocol”:** every attempt of yours, newest first, with structure, counts, seconds, mistakes and how many inputs it took more than the path. The tooltip has the date, the inputs (e.g. “→→⏎”), the reading time and the variants that differed from their starting values. Kept in the browser with the saved choices and in “Save as file”; given up before the first input is not an attempt. **Copy as table** copies every attempt as tab-separated text, for a spreadsheet or the chat; **Forget** clears the list.
- **Switching the structure or a click on the overview map** ends a running task without a line in the protocol, so that an attempt never mixes two structures.
- **A further task** is an entry in `HMI.tasks.LIST` with `setup` and `goal`. The path table and the protocol take it over, `tests/task_test.js` checks that every structure has a path for it.

## Type tester

Step 7a, the half “Type” of the tab “Type & icons”: which pixel font, with every interface text on the real matrix (open_questions, “Pixel font and labels”, user and Claude, 15.11.2026).

- **On the matrix** one text in one font, in the look of the emulator, as a title shows it: from 2 LEDs on the left, broken into lines at spaces. Every line after the first has a red mark on the left edge, a word longer than the line is red where it leaves the room. Lines that do not fit the 32 rows whole are left out, the last line shown gets a red mark on the right edge. **Turning** goes from text to text (end stop at both ends), a **press** to the next font that is compared. The status line names the text, the font, its width against the room, its lines and how many of them fit the matrix.
- **The sheet** under the matrix: one row per text, one column per font that is compared, every text in one line as LEDs of the matrix and 16 more on the right. **Red**: too long for one line, the part beyond the room red. **Amber**: the font lacks a character, it is drawn as a box. The head of each column counts the texts that are too long and names the missing characters. A click on a picture puts that text and font on the matrix, a click on the name of a font only the font.
- **Fonts** (left column): a tick puts a font into the sheet, a click on its name on the matrix. Under each name: characters per line (counted with an “n”), the size of the capitals (“capitals 4 × 6”, as open_questions names the candidates) and the rows of the font.
  - **The fonts in the repo:** the placeholder 3 × 5 and four X11 misc-fixed fonts (public domain): **4x6** (capitals 3 × 5 with small letters, 15 per line), **5x7** (capitals 4 × 6, 12 per line), **5x8** (capitals 4 × 6 with a free row above, 12), **6x10** (capitals 5 × 7, 10 per line). The chevrons ˄ ˅ are drawn for this project, X11 has none.
  - **Load font …** reads a BDF file, a TTF, OTF or WOFF at the chosen size in pixels, or a font file of the tool, without GitHub. A loaded font is kept in this browser and can be removed with ×. From an outline font the browser draws every character at that size, every pixel at least half covered is lit: right only for pixel fonts drawn for that size. A character the font lacks counts as missing, also when the system has no font with it. A font file whose characters do not fit its height (from 3 to 32 rows), or have rows of different widths, is refused with the reason; one kept in the browser from before is left out at the start.
  - **Save as font file** saves the font on the matrix as a font file of the tool. **Into the repo:** the file goes into `js/fonts/` with a `<script>` line in `index.html` and an option of the switch “Font”, in a PR.
- **Texts** (left column): from the **glossary** (the table “Interface texts”, without rejected texts, examples dropped with a rejected function, the counterexample of an unclear label and Apple's names, unless switched on), from the **pages** of the prototype (every title, second line and button in the example state of the overview map, with the signs ˄ ˅), or **own** texts, one per line. **All in capitals** compares the texts in capitals. **Room for a line**: 60 LEDs (2 free on each side, like the titles) or the whole 64.
- **Kept** with the saved choices: the font on the matrix, the fonts compared, the texts, the room, the size of the pictures.

## Icon editor

Step 7b, the half “Icons” of the tab “Type & icons”: the icons drawn pixel by pixel, at the size they have on the matrix (open_questions, “Icon language”, user and Claude, 15.11.2026).

- **Icons** (left column): every icon with its sizes as small pictures, a click chooses it. **New icon** with its name starts an empty 7 × 7; a name that gives the id of an icon already there gets a number (`drop_2`).
- **The grid** under the matrix: a click lights a dark LED or darkens a lit one, dragging goes on with the same. The faint lines mark the middle. Tools: **Undo** (also Ctrl+Z, only for the icon and size being drawn, emptied when another one is chosen, a size or icon is deleted or a set is loaded), **Clear**, **Invert**, **Mirror** left-right and up-down, and the arrows move everything by one LED. Above the grid the name, which can be changed, and **Delete icon**.
- **Sizes:** an icon can have several, e.g. 5 × 7 next to the normal value and 6 × 10 next to the large one. A page takes the largest that fits the height of its value or countdown, else the smallest, which then overflows its zone. **Add size** starts from the nearest size, scaled up or down LED by LED, so that a larger size does not begin empty.
- **On the matrix** (section “Preview”): the icon on the status page Temperature, on the page of a running fog session, or alone in all its sizes. The pages use the design options of the click-through with “Icon on status pages: Left of the value”; the status page shows exactly the size being drawn, in every font, an icon higher than 7 rows with the large value; the fog page shows the size that fits its countdown, at most 7 rows. **Turning** goes from icon to icon, a **press** to the next size.
- **Kept in this browser:** every change at once. The set drawn here replaces the set of the repo on every page of the prototype until **Back to the set of the repo**. **Save icons as file** writes the whole set as `set.js`; into the repo it replaces `js/icons/set.js` in a PR. **Load icons file** reads such a file back, e.g. on another computer; a file with two icons of one id is refused.
- **Which page shows which icon:** the field `icon` of the page in the structure file. The page of a running action names one icon per action (`fog`, `refill`, `fertilize`). The status pages and the pages of actions show it only with “Icon on status pages: Left of the value”, in gray, or in the color of the state with “Status color in the page: Icon”.
- **The set of the repo** is a first draft by Claude to start from: thermometer (temperature), wave (conductivity), drop (refill), fog cloud (fog), a bottle (fertilize), a wrench (maintenance). device_use names drop, thermometer, fog cloud and wave; the rest and the assignment are guesses until “Icon language” is decided.

## Sound

Step 7c, the tab “Sound”: the sounds of the piezo, one per event (open_questions, “Sound design”, user and Claude, 15.11.2026).

- **A sound is a list of tones**, because the piezo has no timbre: pitch in Hz (0 = a pause), duration in ms, volume in % (on the piezo the duty cycle) and **glide**: the pitch slides to the next tone ([sound_design](../../ux_design/sound_design.md)). No recording: the piezo cannot play one.
- **Events** (left column): Detent, Detent back, End stop, Click, Confirmation, Start sound, Advance warning, Warning, Alarm, each with its duration and ▶. **Detent back** is played for a turn to the left where it has tones, else the detent. **Confirmation** follows the click when the device carried out the command of a press, not when it refused it, not after “Back” or opening a row. The **start sound** is only played here. **Warning** and **Alarm** are the piezo stages of the escalation: the alarm first quietly (35 %), then louder.
- **Sets A and B:** switch **Sound set** in the right column, section “Sounds”, also at the top of the left column of this tab: the set changed here is the one the click-through plays. A: short ticks, a rising two-tone as confirmation, a siren-like glide as the alarm. B: the idea of open_questions, a detent forward rises and back falls, a pulsing alarm. Both are first drafts by Claude.
- **The editor** in the middle: the tones over time as a picture, the pitch on a log scale with the band of 2–5 kHz lit where the piezo sounds best; then one row per tone with pitch and its note (e.g. “C7”), duration, volume, glide, ↑ ↓, copy and delete; a pitch outside 2–5 kHz is amber. **▶ Play**, **▶ A** and **▶ B** play this event in the set shown or in A or B, to compare. Turning goes from event to event, a press plays.
- **RTTTL** (user, 15.11.2026): the text format of old ring tones that many piezo libraries play, e.g. `beep:d=16,o=6,b=180:c,e,g,8c7`. **Import** replaces the tones of the event, **Load file …** reads an .rtttl or .txt file, **Export** writes the tones as RTTTL, without volume and gliding, which the format does not know, and names the durations it had to round (the tempo goes up to 900, the shortest note is a 32nd). Import refuses `e#` and `b#`, which RTTTL does not know. The octaves follow the tone tables of Arduino (a5 = 880 Hz). Two notes of the same pitch in a row would sound as one: the first gives 10 % of its time to a pause.
- **In the click-through** every sound of the navigation and of the device is played in the chosen set, when “Emulator” › “Sound” has it on. The browser starts sound only after a key or a click on the page.
- **Kept in this browser:** every change at once, until **Back to the sets of the repo**. The sets are data the firmware can take over like the fonts and icons: one list of tones per event. **Save sounds as file** writes both sets as `sets.js`, into the repo it replaces `js/sounds/sets.js` in a PR; **Load sounds file** reads it back.
- **Square wave** in the browser, roughly like the piezo, enough to compare variants. The real check stays on the piezo ([#211](https://github.com/Johannes-roth/paludarium/issues/211)).
- **Piezo on the breadboard** (left column, [#457](https://github.com/Johannes-roth/paludarium/issues/457)): with the sketch [`piezo_test`](../breadboard/piezo_test/README.md) on the ESP32, **Connect …** opens the port over Web Serial (Chrome and Edge only) and switches **Plays on** to **Piezo**: every ▶ of the tab (Play, A, B, the events) then plays on the piezo instead of the browser, **■ Stop** stops it. **Stage** chooses 5 V or the 12 V stage, **Volume factor** scales every tone (100 % = the volume of each tone, 35 % = the alarm “quiet”); both go with every sound. Without Web Serial: **Copy as Serial line** copies the three lines of this event (stage, factor, tones) to paste into the Serial Monitor of the Arduino IDE. The click-through still plays in the browser. Not connected after a reload.

## Saved choices and the marks “decided”

- **Saved choices** (user, 13.11.2026): every choice is remembered in the browser after every change and restored at the next start: the variants, the timeout, the marks ✓, the open tab and the settings of the emulator. Chrome keeps it for every file opened by double-click on this computer. A link with variants in the address wins, so that a link still shows exactly its view. In the section “Saved choices”: **Save as file** downloads the same data as `hmi_prototype_settings.json`, **Load file** reads such a file back (e.g. on another computer), **Forget** opens with the starting values again and forgets everything else the tool keeps in this browser, e.g. loaded fonts, drawn icons and changed sounds. The calibration of the real size stays with the screen and is not in the file.
- **Marks ✓ “decided”** (user, 13.11.2026): a small box left of every switch. A click marks the switch as decided with the option shown at that moment: the box and the label turn green, the decided option gets a green edge. Switched to another option, the box turns amber and “Decided: …” names the decided option. The sections count the marks (“2 ✓”), the section “Variants” all of them (“3 of 15 ✓”). **The marks are only for the user:** nothing is written into [decisions](../../project/decisions.md) or [open_questions](../../project/open_questions.md) from them, that stays a step of its own.

## Structure B: enter a page with a press

The second structure file (user, 13.11.2026), switched under “Variants” › “Structure”, and on the overview map (switch “Structure”, or all side by side with “All”). It compares an idea against E61, where pages and buttons are equal stations of one focus chain (open_questions, “Mental model of the navigation”):

- **Turning goes from page to page only.** The buttons of a page are not in the row.
- **A press on a page with buttons enters it:** the focus goes to its first button, turning goes over the title and the buttons only, with the end stop at both ends. A press on the **title** leaves the page, turning goes over the pages again. The title has the focus mark then, because a press on it does something (E61).
- **Inside a page the pagination is not shown,** also with “Pagination: Always”: the turns go over the buttons, not over the pages.
- **Menu entries are pages with a button,** like every other page: “Fog” with “Start” (“Stop” while it runs), the same for “Refill” and “Fertilize”, “Maintenance” with “Start”. Starting an action takes two presses instead of one. Entries that open a row (“Menu”, “Info”) and “Back” are still pressed themselves, “Test” stays a button of the maintenance page.
- **Where B chooses:** entering puts the focus on the first button, not on the title, because that is why one enters. When the last button of an entered page goes (e.g. “Seen” becomes inert after the press), the page is left by itself. “Back”, opening a row, waking and the timeout leave it too. The motion of entering and leaving is the glide of the focus (card “Focus on a page”).
- **B is made from the data of A** (`js/structures/variant_b.js`), so that both stay the same everywhere else. The navigator reads the field `enter: true` of the structure.

## Overview map

A tab of its own, made from the same structure file as the prototype, so that map and prototype cannot drift apart:

- **One strip per row,** the levels from top to bottom, every opened row right below the row it is opened from. Every page is a real 64 × 32 picture, drawn with the same function as the prototype at 2, 3 or 4 px per LED (switch “Pictures”; the look LED is shown flat there, round dots are mush at that size). “How to read the map” folds out the legend.
- **Arrows:** ‹ › between neighboring pages is a turn, the bar at both ends the end stop. Under every page its buttons, in the order of the focus chain. A solid arrow goes from the station that opens a row to the entry it starts on, a dashed one from “Back” to where the row was opened.
- **Click** on a page or a button: the tab “Click-through” opens exactly there, with the way back filled as if it had been walked. What the page needs (an alarm, the maintenance, a part of the test switched on, …) is switched on in the simulated device, the events on the left say what.
- **Live:** pages that do not exist in the current situation are dim, the station with the focus is framed.
- **One structure at a time** (user, 15.11.2026: side by side the maps were too narrow): the switch “Structure” at the top of the map shows the map of A, B or C over the whole width. It is the structure of the prototype: a click here switches the prototype too, which ends a running task ([Tasks and paths](#tasks-and-paths)), and the map follows when the structure is switched elsewhere. **All** puts every structure file in `HMI.structures` side by side, each as wide as it is, and the view scrolls sideways. A click on the map of B switches the prototype to B.

## Structure C: two groups

The third structure file (user, 15.11.2026: carousel, menu and info are one level more than needed). It is a further development of [Structure B](#structure-b-enter-a-page-with-a-press) and compares an idea against the info as a third level (open_questions, “Mental model of the navigation”):

- **The menu becomes two groups, both opened from the carousel.** **“Actions”** is what triggers something: Fog, Refill, Fertilize, Maintenance. **“Info”** is what only informs: Connections, Firmware and uptime, Last restart. The carousel ends with “Actions” and then “Info”, at the right end stop.
- **Nothing is deeper than level 2** (E60): the info was level 3 behind the menu. Every way is as long as in B, and reading the firmware version takes 5 inputs instead of 9. The section “Paths” counts every task in A, B and C.
- **Everything of B stays:** turning goes over the pages only, a press enters a page with buttons, an action is a page with a title and a button (“Fog” with “Start”).
- **C is made from the data of B** (`js/structures/variant_c.js`). With “Menu in the pagination: Apart” the wider gap stands before the two groups, not between them.

## What the prototype is to become

How the tool is to be built (user and Claude, 12.11.2026). The questions about the concept that it is to decide, with their variants, are only in [open_questions](../../project/open_questions.md), “Operation on the device”. The order of the steps is in the [project_plan](../../project/project_plan.md#hmi-work-package).

### Layout of the tool

Done: see [Layout of the tool](#layout-of-the-tool). The line of the running task is under the matrix, its protocol in the left column (step 6b), because the right column holds only the design options (user, 13.11.2026).

### Structure as data and overview map

- The pages, rows and levels are described in a structure file. The prototype and the **overview map** both come from it, so that they cannot drift apart.
- **Overview map** (step 3, done): see [Overview map](#overview-map).
- **A/B for the information architecture** means two structure files, each shown as a map, one at a time or side by side with “All”, and both operable. The first B is [Structure B](#structure-b-enter-a-page-with-a-press), then [Structure C](#structure-c-two-groups).

### Building blocks, page templates and zones

Built in step 4, see [Zones and building blocks](#zones-and-building-blocks). The ideas behind it:

- **Two levels.** Building blocks: text line, button with focus, large value, icon, countdown, pagination, maintenance indicator, status pixels, possibly a status bar, each with its variants. Page templates: status (icon and value), alarm (text and buttons), action (icon, remaining time, “Stop”), menu entry. A template sets which block sits in which zone.
- **Every A/B switch is “block X: variant A or B”.** A decision on one block then applies on every page, and blocks are decided one by one.
- **The zone grid comes first,** because it frames every other block (open_questions, “Zones of the screen”).
- **The firmware is built the same way later:** one drawing function per block. The prototype is then nearly its template.

### Variants A/B

Built in step 4: one switch per open question, the chosen variants in the address. The transitions came in step 5, the second structure file in the feedback of 13.11.2026, the switch “Font” in step 7a, the icons of the editor in 7b on the switch “Icon on status pages”, the switch “Sound set” in 7c.

### Transitions and animations (step 5)

Built in step 5, see [Motion](#motion). The ideas behind it:

- The emulator draws frame by frame. A transition is a function “image A → image B over time”: page change, the bounce at the end stop (E60), the fade-out of the pagination, the breathing status pixels.
- **Transitions are blocks with variants too** (open_questions, “Transitions”).
- Slow motion and single frames for judging. Frame rate, color depth and brightness stay limits, so the browser shows no more than the panel can.
- **Later, still open:** the pagination dot gliding to its new place, a value that changes (e.g. the temperature) rolling to the new number, and a special page arriving (an alarm) with a motion of its own. They come when the user asks for them.

### Scenarios (step 6)

Built in step 6a, see [Scenarios and time lapse](#scenarios-and-time-lapse). The ideas behind it:

- **Triggered by hand:** alarm, warning, watchdog lockout, ATO error, maintenance with its countdown, a running fog session, quiet hours on or off, and **measured values** (e.g. the temperature) for the status pages. The first part is in the left column since step 2.
- **Time lapse** (×1, ×10, …), so that one need not wait e.g. 30 min for the advance warning before the end of maintenance.

### Tasks and paths (step 6)

Built in step 6b, see [Tasks and paths](#tasks-and-paths). The ideas behind it, two different things, both for decisions with numbers instead of a feeling only:

- **Task with protocol:** the tool sets a task, e.g. “Acknowledge the alarm”, and records how the person does it: turns, presses and seconds, mistakes included (e.g. “3 turns · 1 press · 4.2 s”). This checks e.g. whether turning and pressing works half asleep (E62).
- **Path:** a fixed sequence, e.g. “woken at night, acknowledge the alarm” or “extend maintenance”, that the tool plays in every variant and counts the steps. Result e.g.: variant B needs one step more to acknowledge, but two fewer to extend.

### Type tester, icons, sounds (step 7)

Three PRs, one function each (E126, user, 15.11.2026): 7a type tester, 7b icon editor, 7c sounds. 7a and 7b share the tab, which is then called “Type & icons”.

- **Type tester (7a):** built, see [Type tester](#type-tester).
- **Icon editor (7b):** built, see [Icon editor](#icon-editor).
- **Fonts and icons as bitmap data** the firmware takes over (E220). Since both use them, they may later move to `src/shared/`.
- **Sounds (7c):** built, see [Sound](#sound).

### Later: link to the real hardware

Over WebSerial (Chrome talks directly to a USB device) to the ESP32: the image from the browser appears on the real LEDs, and the real encoder operates the prototype. Then brightness and readability in the dark are judged on the panel itself. As soon as the encoder (hardware Prio 2) and the matrix run.

## What the prototype chooses where the concept is silent

The navigation follows E59–E66. Where they leave something open, the prototype has to do something. It does the following, to be decided in the work package with the items of [open_questions](../../project/open_questions.md), “Operation on the device”, named in brackets:

- **“Back”** returns to the station from which the row was opened: the page “Menu”, the entry “Info”, the button “Test” (“Mental model of the navigation”).
- **Menu entries** trigger directly and the focus stays on the entry, its second line shows “running” with the remaining time. The page “Action running” appears on the left of the carousel without pulling away (“Actions”).
- **After “Seen”** the button stays dim and is no longer a station, the focus goes back to the page (“Alarms on the device”).
- **When the focused page vanishes** (stopped, re-enabled, maintenance ended), the page now in its place gets the focus, without a button. When only the focused button vanishes, its page gets the focus.
- **Waking up** shows the first page of the carousel. Dark after 15 s without input (switch “Timeout” on the right), fading in and out in the card “Display on and off” of the section Motion (“Display on and off”).
- **The component test** has one switch per page whose label says what the next press does: “Turn on” or “Turn off”. When the maintenance ends during the test, the view returns to the carousel.
- **The pictures of the overview map** show an example state in which every page exists: alarm with a second button, lockout, ATO error, maintenance and a fog session at once. The device never runs an action during the maintenance (FW-O09), so this state is only for the map. A click on the page “Action running” therefore ends a running maintenance first.
- **The starting values of the switches** are what the prototype showed before step 4; they are not suggestions. The motion starts with the preset *Snappy* instead, because the user wants it snappy and modern (13.11.2026); the preset *Cut* is what was shown before (“Transitions”). *Bar 6* and *Bar 8* give the top zone 9 rows, enough for one line with the focus frame. With three buttons the frame comes close to the neighboring label (“Pagination”, “Make maintenance visible everywhere”).
- **Templates of the pages:** the info pages use *text* instead of *status*, because their values are sentences (“Mental model of the navigation”).
- **“Destination”** shows the title of the page that “Back” returns to: “˄ Menu”, “˄ Info”, “˄ Maintenance” (“Mental model of the navigation”).
- **Signs of a change of level** start with ˄ ˅, not with ‹ › as before, because the user found ‹ › contradicting the vertical motion (13.11.2026). The pagination starts with the menu as a dot like the others: the short dash of before read as two dots (user, 13.11.2026; “Pagination”).
- **Status pixels and the breathing pixel:** red also for the watchdog lockout and the ATO error, like their pagination dots, yellow for a warning, green otherwise (“Alarms on the device”). They are drawn last, over the maintenance indicator (E124).
- **Placeholders:** a page without an icon of its own shows a box with the first letter of the title, as high as the value, at most 7 rows where the zone has no more (the letter only from 7 rows, always in the placeholder font).
- **Icons** (step 7b, “Icon language”): drawn in gray like the rest that is not read first, the value stays white. The box for the icon is as high as the value, at least 7 rows where the zone has them, the icon of the largest size that fits is centered in it. The large value is the font doubled with one dark LED between two characters, so that “24.6 °C” fits the width. The status bar shows the temperature or the row.
- **Sounds** (step 7c, “Sound design”): the confirmation follows a press whose command the device carried out, so that it says “done”, not “pressed”: that is what the click says. The escalation plays the alarm quietly at 35 % of its volume, then at 100 %. A sound older than half a second when the frame is drawn is not played, and of one event only the newest of the frame, so that a jump in time does not play a burst and a jump over two steps of the escalation does not play the alarm twice at once. A command that has nothing to do (“Stop” without an action, “Acknowledge” without an alarm) gets no confirmation.
- **Fonts** (step 7a, “Pixel font and labels”): the switch “Font” sets the font of the page and of the status bar together. Lines follow each other at the height of the font plus one dark row, no dark row where the capitals leave the top row of the font free (5x8, 6x10), so that a descender does not touch the capitals of the next line (accented capitals and a few signs such as `@ { } & $ #` in 5x8 use the top row and can touch it). The focus mark starts below the free rows above the capitals. With “Number large” the unit sits on the baseline of the doubled number. The chevrons ˄ ˅ of the X11 fonts are drawn for this project.
- **Status pages without buttons** give the value the bottom zone too (template *status*, “Zones of the screen”). The normal value therefore sits lower than in step 4.
- **Motion** (“Transitions”): the end stop moves the page the way a turn would move it (a turn to the right pushes it to the left) and back; before step 5 it moved one LED the other way. A change of level moves vertically, a turn horizontally. Pages that come or go by themselves (an alarm, the end of maintenance) change with a cut, so that nothing moves without an input (E63). The focus glides only with the focus “Frame” or “Line”; with “Bright” there is nothing to glide. Status pixels that breathe on every page never go below 30 %, so that they stay readable.
- **Scenarios** (step 6a): the time of day starts at 14:00, so that the quiet hours and the fog plan are reached with the time lapse. The quiet hours are switched by hand, not by the clock (the day start needs signals the prototype does not have). A jump over several fog times starts one session, nothing is made up ([FW-S03](../../software_design/requirements/firmware.md#fw-s03)). The matrix that the escalation turns on shows the first page, like waking (“Display on and off”). A warning keeps it on until “Seen” as a starting value, the switch compares it with the timeout. The advance warning of the maintenance gives only its tone and does not turn the matrix on: interaction_concept names the tone and the countdown, not the display (“Display on and off”).
- **Countdown “Both”:** the bar is 2 rows high where the zone has 8 rows, else 1, so that text and bar fit into the 7 rows of *Bar 6* (“Actions”).

The order of the steps is in the [project_plan](../../project/project_plan.md#hmi-work-package). This state is step 7c (the tab “Sound” with the sets A and B, RTTTL and the sounds of the click-through), on top of step 7b (the icon editor in the tab “Type & icons”, the icons on the status pages and the pages of actions), on top of step 7a (the type tester with the X11 fonts, loading a font and the switch “Font”), on top of step 6b (tasks and paths) and step 6a (scenarios with time lapse in the left column), on top of step 5 (the motion: transitions, easing, presets, slow motion and single frames), on top of step 4 with the feedback of the user of 13.11.2026 (design options alone on the right, the panel Emulator, saved choices, marks ✓, nothing clipped that should fit): zones, page templates and building blocks with their switches, on top of step 3 (the overview map, the tool in tabs and columns that fold) and step 2 (structure as data and navigation, the test image, the keys as the main input, the diffused look).
