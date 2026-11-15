// The icons of the matrix (README, “Icon editor”), drawn in the icon editor of
// the HMI prototype. Format: js/icons.js. One HMI.icons.add per icon, each
// size of an icon its rows from top to bottom, "#" lit, "." dark.
"use strict";

HMI.icons.add({
  id: "thermometer",
  label: "Thermometer",
  note: "Status page Temperature (device_use: own icons). First draft by Claude.",
  sizes: {
    "5x7": [
      "..#..",
      ".#.#.",
      ".#.#.",
      ".###.",
      "#####",
      "#####",
      ".###.",
    ].join("|"),
    "6x10": [
      "..##..",
      ".#..#.",
      ".#..#.",
      ".#..#.",
      ".#..#.",
      ".####.",
      "######",
      "######",
      "######",
      ".####.",
    ].join("|"),
  },
});

HMI.icons.add({
  id: "wave",
  label: "Wave",
  note: "Status page Conductivity, a first guess: device_use names a wave among the own icons. First draft by Claude.",
  sizes: {
    "7x7": [
      ".......",
      ".#...#.",
      "#.#.#.#",
      ".......",
      ".#...#.",
      "#.#.#.#",
      ".......",
    ].join("|"),
    "10x10": [
      "..........",
      ".##...##..",
      "#..#.#..#.",
      "....#....#",
      "..........",
      "..........",
      ".##...##..",
      "#..#.#..#.",
      "....#....#",
      "..........",
    ].join("|"),
  },
});

HMI.icons.add({
  id: "drop",
  label: "Drop",
  note: "Action Refill (device_use: own icons). First draft by Claude.",
  sizes: {
    "5x7": [
      "..#..",
      "..#..",
      ".###.",
      "#####",
      "#####",
      "#####",
      ".###.",
    ].join("|"),
  },
});

HMI.icons.add({
  id: "fog_cloud",
  label: "Fog cloud",
  note: "Action Fog (interaction_concept: “fog cloud and 3:20”). First draft by Claude.",
  sizes: {
    "7x7": [
      ".......",
      "..###..",
      ".#####.",
      "#######",
      ".......",
      "##.###.",
      ".###.##",
    ].join("|"),
  },
});

HMI.icons.add({
  id: "fertilizer",
  label: "Fertilizer",
  note: "Action Fertilize: a bottle. Not named in device_use, first draft by Claude.",
  sizes: {
    "5x7": [
      ".###.",
      "..#..",
      ".###.",
      "#...#",
      "#.#.#",
      "#...#",
      "#####",
    ].join("|"),
  },
});

HMI.icons.add({
  id: "wrench",
  label: "Wrench",
  note: "Page Maintenance. Not named in device_use, first draft by Claude.",
  sizes: {
    "7x7": [
      "#.#....",
      "#.#....",
      ".###...",
      "...#...",
      "....#..",
      ".....#.",
      "......#",
    ].join("|"),
  },
});
