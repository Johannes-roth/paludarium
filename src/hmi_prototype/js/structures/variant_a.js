// Structure of variant A: the pages, rows and levels of the interaction concept
// as it stands (ux_design/interaction_concept.md, E59–E66). Only data, no logic:
// the navigation (navigator.js) and later the overview map are made from it, so
// that they cannot drift apart. A second variant is a second file like this one
// that registers HMI.structures.b.
//
// How to read it:
//   rows     every row of the navigation. A row is a list of pages, one detent
//            moves the focus one station on (E60). End stop at both ends.
//   page     one thing per page (E60). Fields:
//              id      unique within the row
//              kind    "special", "status", "entry", "back" or "test"; the
//                      drawing and the pagination use it
//              dot     look of its pagination dot: a color for special pages,
//                      "menu" for the menu (open_questions, “Pagination”)
//              state   what the switch “Status color in the page” colors it
//                      by: "alarm", "fault" or a measured value (device_sim.js)
//              opens   a press opens a row (drawn with “›”)
//              template  page template of layout.js: which block sits in
//                      which zone. Without it the kind decides
//              countdown  a clock of the simulated device whose remaining
//                      time the template “action” shows as a bar
//              icon    the icon of js/icons/ left of the value or the
//                      countdown (switch “Icon on status pages”), or one per
//                      action: { fog: "fog_cloud", … } by the running action
//              alert   a measured value: the page shows the warning or the
//                      alarm about it itself and stands at the far left
//                      meanwhile (switch “Warning about a value”)
//              when    the page exists only while this condition holds
//                      (special pages appear only when needed, E60)
//              title   text, may contain {placeholders} that the simulated
//                      device fills in (device_sim.js)
//              body    second text line, same rules
//              do      a press on the page itself does this (menu entries,
//                      “Back”, “Menu”). Without it a press on the page does
//                      nothing (E61)
//              buttons stations after the page in the focus chain (E61)
//              onLeave command when the focus leaves the page (E65)
//   button   label, do, when; inert: drawn but not a station, a press cannot
//            reach it (e.g. “Seen” after acknowledging, E63)
//   do       "open:<row>" opens a row with preselection (E62), "back" goes back
//            to where the row was opened, every other value is a command to
//            the simulated device
//   when     a condition name of the simulated device, "!" in front negates it
//   home     where the device goes after the timeout (E64)
//
// The texts are the interface texts of project/glossary.md. Values such as
// "24.6 °C" are placeholders of the simulated device.
"use strict";

HMI.structures = HMI.structures || {};

(function () {
HMI.structures.a = {
  label: "A · concept E59–E66",

  // E64: home is the dark idle state, during maintenance the maintenance page.
  // Waking up shows the first page of the carousel, the most important one (E62).
  home: {
    row: "carousel",
    lit: { when: "maintenance", page: "maintenance" },
  },

  rows: {
    // Level 1. Special pages on the left, ordered by importance (suggestion in
    // open_questions: alarm, lockout, ATO error, maintenance, action), then the
    // status pages, the menu always at the far right (E60).
    carousel: {
      level: 1,
      pages: [
        {
          // "alarm_page": every alarm, but with the switch “Warning about a
          // value: On the value page” not the one about a measured value.
          id: "alarm", kind: "special", dot: "alarm", state: "alarm", when: "alarm_page",
          title: "{alarm_title}", body: "{alarm_body}",
          buttons: [
            { id: "seen", label: "Seen", do: "acknowledge", when: "alarm_unacked" },
            // Acknowledging changes only the button, the page stays (E63).
            { id: "seen_done", label: "Seen", inert: true, when: "alarm_acked" },
            // A second button only where the alarm catalog needs one (E175).
            { id: "second", label: "{alarm_second}", do: "alarm_second", when: "alarm_second" },
          ],
        },
        {
          id: "lockout", kind: "special", dot: "red", state: "fault", when: "lockout",
          title: "Watchdog does not enable", body: "",
          buttons: [{ id: "reenable", label: "Re-enable", do: "clear_lockout" }],
        },
        {
          id: "ato_error", kind: "special", dot: "red", state: "fault", when: "ato_error",
          title: "ATO error", body: "",
          buttons: [{ id: "reenable", label: "Re-enable", do: "clear_ato_error" }],
        },
        {
          id: "maintenance", kind: "special", dot: "blue", when: "maintenance",
          template: "action", countdown: "maintenance", icon: "wrench",
          title: "Maintenance", body: "{maintenance_left}",
          buttons: [
            { id: "extend", label: "+30 min", do: "extend_maintenance" },
            { id: "end", label: "End", do: "end_maintenance" },
            { id: "test", label: "Test", do: "open:test" },
          ],
        },
        {
          id: "action", kind: "special", dot: "white", when: "action",
          template: "action", countdown: "action", icon: { fog: "fog_cloud", refill: "drop", fertilize: "fertilizer" },
          title: "{action_name}", body: "{action_left}",
          buttons: [{ id: "stop", label: "Stop", do: "stop_action" }],
        },
        valuePage("temperature", "Temperature", "thermometer"),
        valuePage("conductivity", "Conductivity", "wave"),
        { id: "menu", kind: "entry", dot: "menu", title: "Menu", do: "open:menu", opens: true },
      ],
    },

    // Level 2. The menu never changes (E61). “Back” at the left end stop, never
    // preselected (E62). Menu entries trigger directly, without a subpage
    // (starting point in open_questions, “Actions”).
    menu: {
      level: 2,
      pages: [
        { id: "back", kind: "back", title: "Back", do: "back" },
        { id: "fog", kind: "entry", title: "Fog", body: "{action_state:fog}", do: "start_action:fog" },
        { id: "refill", kind: "entry", title: "Refill", body: "{action_state:refill}", do: "start_action:refill" },
        { id: "fertilize", kind: "entry", title: "Fertilize", body: "{action_state:fertilize}", do: "start_action:fertilize" },
        { id: "start_maintenance", kind: "entry", title: "Start maintenance", body: "{maintenance_state}", do: "start_maintenance" },
        { id: "info", kind: "entry", title: "Info", do: "open:info", opens: true },
      ],
    },

    // Level 2, via “Test” on the maintenance page (E65). Exists only during
    // maintenance: the component test ends at the latest with it.
    // Whoever leaves a page switches its part off (E65).
    test: {
      level: 2,
      when: "maintenance",
      pages: [
        { id: "back", kind: "back", title: "Back", do: "back" },
        testPage("heater", "Heater", "{temperature}"),
        testPage("peltier", "Peltier", "{temperature}"),
        testPage("fogger", "Fogger", ""),
        testPage("ato_pump", "ATO pump", "{level}"),
        {
          // One press pumps exactly one daily dose, then it stops by itself (E177).
          id: "fertilizer", kind: "test", title: "Fertilizer", body: "{part_state:fertilizer}",
          onLeave: "test_off",
          buttons: [{ id: "dose", label: "One dose", do: "test_dose:fertilizer", when: "!test_on:fertilizer" }],
        },
        testPage("co2", "CO2", ""),
        testPage("circulation_pump", "Circulation pump", ""),
        // Tested with a wet finger, no switch (E178).
        { id: "leak_sensor", kind: "test", title: "Leak sensor", body: "{leak}" },
        {
          id: "self_test", kind: "test", title: "Self-test", body: "{part_state:self_test}",
          onLeave: "test_off",
          buttons: [{ id: "start", label: "Start", do: "test_self", when: "!test_on:self_test" }],
        },
      ],
    },

    // Level 3 for now (open_questions, “Mental model of the navigation”).
    info: {
      level: 3,
      pages: [
        { id: "back", kind: "back", title: "Back", do: "back" },
        { id: "connections", kind: "status", template: "text", title: "Connections", body: "{connections}" },
        { id: "firmware", kind: "status", template: "text", title: "Firmware and uptime", body: "{firmware}" },
        { id: "last_restart", kind: "status", template: "text", title: "Last restart", body: "{last_restart}" },
      ],
    },
  },
};

// A status page of a measured value. With the switch “Warning about a value:
// On the value page” it shows the warning or the alarm about its value itself
// and has “Seen” meanwhile, like the alarm page (E63): field "alert".
function valuePage(id, title, icon) {
  return {
    id, kind: "status", state: id, alert: id, icon, title, body: "{" + id + "}",
    buttons: [
      { id: "seen", label: "Seen", do: "acknowledge", when: "alert_unacked:" + id },
      { id: "seen_done", label: "Seen", inert: true, when: "alert_acked:" + id },
    ],
  };
}

// A page of the component test with a switch: the label says what a press does (E61).
function testPage(id, title, body) {
  return {
    id, kind: "test", title, body: body || "{part_state:" + id + "}",
    onLeave: "test_off",
    // One station whose label changes, so the focus stays on it after a press.
    buttons: [
      { id: "switch", label: "Turn on", do: "test_on:" + id, when: "!test_on:" + id },
      { id: "switch", label: "Turn off", do: "test_off", when: "test_on:" + id },
    ],
  };
}
})();
