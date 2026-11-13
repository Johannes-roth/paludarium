// Structure of variant B: “enter a page with a press” (user, 13.11.2026).
// The same rows and pages as variant A, with two differences:
//
//   enter    the row holds only the pages. Turning goes from page to page,
//            never over the buttons. A press on a page with buttons enters it:
//            the focus goes to its first button, turning goes over the title
//            and the buttons only, with an end stop at both ends, and a press
//            on the title leaves the page again. While inside, the pagination
//            is not shown (navigator.js, “entering”).
//   menu     the menu entries that trigger something are pages with a title
//            and a button, like every other page: “Fog” with “Start” (and
//            “Stop” while it runs), “Maintenance” with “Start”. Entries that
//            open a row (“Info”) and “Back” are still pressed themselves.
//
// Made from the data of variant A, so that both stay the same everywhere else.
// How a structure file is read is explained at the top of variant_a.js.
"use strict";

(function () {
const b = JSON.parse(JSON.stringify(HMI.structures.a));
b.label = "B · enter a page with a press";
b.enter = true;

// A menu entry as a page with a button. Both buttons have the same id, so the
// focus stays on it when “Start” becomes “Stop”.
function actionPage(id, title) {
  return {
    id, kind: "entry", title, body: "{action_state:" + id + "}",
    buttons: [
      { id: "go", label: "Start", do: "start_action:" + id, when: "!action:" + id },
      { id: "go", label: "Stop", do: "stop_action", when: "action:" + id },
    ],
  };
}

const menu = b.rows.menu.pages;
const at = (id) => menu.findIndex((p) => p.id === id);
menu[at("fog")] = actionPage("fog", "Fog");
menu[at("refill")] = actionPage("refill", "Refill");
menu[at("fertilize")] = actionPage("fertilize", "Fertilize");
menu[at("start_maintenance")] = {
  id: "start_maintenance", kind: "entry", title: "Maintenance", body: "{maintenance_state}",
  buttons: [{ id: "go", label: "Start", do: "start_maintenance", when: "!maintenance" }],
};

HMI.structures.b = b;
})();
