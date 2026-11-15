// Structure C: “two groups” (user, 15.11.2026), a further development of B.
// Carousel → menu → info was one level more than needed. The menu held two
// kinds of things, so it becomes two groups, both opened from the carousel:
//
//   actions  what triggers something: fog, refill, fertilize, maintenance.
//            The menu without “Info”, called “Actions”.
//   info     what only informs: connections, firmware and uptime, last
//            restart. Opened by “Info”, the last page of the carousel, at the
//            right end stop. It was level 3 behind the menu, now it is level 2.
//
// Nothing is deeper than level 2 (E60).
//
// Everything of B stays: turning goes over the pages only, a press enters a
// page with buttons, and an action is a page with a title and a button
// (“Fog” with “Start”).
//
// Made from the data of variant B, so that both stay the same everywhere else.
// How a structure file is read is explained at the top of variant_a.js.
"use strict";

(function () {
const c = JSON.parse(JSON.stringify(HMI.structures.b));
c.label = "C · B with two groups: “Actions” and “Info”";

const carousel = c.rows.carousel.pages;
const menu = c.rows.menu.pages;

// “Info” leaves the menu and becomes the last page of the carousel, after
// “Actions”. Its row is one level higher.
const [info] = menu.splice(menu.findIndex((p) => p.id === "info"), 1);
info.dot = "menu";
carousel.push(info);
c.rows.info.level = 2;

// The page that opens the actions keeps its id "menu" and the row its name,
// so that the navigation, the pagination and the tasks treat B and C alike.
carousel.find((p) => p.id === "menu").title = "Actions";

HMI.structures.c = c;
})();
