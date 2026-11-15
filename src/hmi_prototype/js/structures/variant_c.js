// Structure C: “two levels” (user, 15.11.2026). Carousel → menu → info was
// one level more than needed:
//
//   info     the pages of the info (connections, firmware, last restart) are
//            status pages of the carousel, after the measured values. They
//            only inform, like the measured values, so they stand with them.
//            The row “info” and its “Back” are gone.
//   actions  what is left of the menu triggers something: fog, refill,
//            fertilize, start maintenance. The menu is therefore called
//            “Actions”. It stays the last page of the carousel, at the right
//            end stop (E60).
//
// Nothing is deeper than level 2 (E60). The price: three more pages between
// the measured values and “Actions” in the carousel.
//
// Made from the data of variant A, so that both stay the same everywhere else.
// How a structure file is read is explained at the top of variant_a.js.
"use strict";

(function () {
const c = JSON.parse(JSON.stringify(HMI.structures.a));
c.label = "C · two levels: info in the carousel, menu “Actions”";

const carousel = c.rows.carousel.pages;
const menu = c.rows.menu.pages;

// The info pages move into the carousel, in front of the menu.
const info = c.rows.info.pages.filter((p) => p.kind !== "back");
carousel.splice(carousel.findIndex((p) => p.id === "menu"), 0, ...info);
delete c.rows.info;
menu.splice(menu.findIndex((p) => p.id === "info"), 1);

// The page that opens the row keeps its id "menu" and the row its name, so
// that the navigation, the pagination and the tasks treat A and C alike.
carousel.find((p) => p.id === "menu").title = "Actions";

HMI.structures.c = c;
})();
