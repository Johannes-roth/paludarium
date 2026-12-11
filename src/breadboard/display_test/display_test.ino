// Display test for the breadboard (issue #138), Arduino IDE.
//
// Drives the LED matrix (Houkem P1.25 64x32) with the library
// ESP32-HUB75-MatrixPanel-DMA: fast output with DMA and grayscale, on the pins
// of the connection table, through the level shifters. Test images, brightness
// and settings are chosen with single keys in the Serial Monitor.
//
// This is a test tool, not the firmware (src/firmware/, ESP-IDF). It drives
// only the matrix: no load, no main switch, no heartbeat. How to use it is in
// README.md next to this file.
//
// Arduino IDE settings: board "ESP32S3 Dev Module", USB CDC On Boot
// "Enabled" (the output goes over the port "USB", GPIO43 is matrix R1,
// FW-H02), Flash Size "16MB", PSRAM "OPI PSRAM".

#include <Arduino.h>
#include <Preferences.h>
#include <WiFi.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>

// ---------------------------------------------------------------------------
// Pins: connection table, group D, the same numbers as
// src/firmware/components/pins/include/pins.h. The test pins_header_test.py in
// src/firmware/test compares every PIN_ constant here with pins.h. The library's "red" and "blue" outputs
// are swapped on purpose, because R1 lights blue and B1 red on this panel
// (led_matrix.md, "HUB75 pinout"): what the sketch calls red lights red.
const int PIN_R1 = 43;   // D01, HUB75 R1, lights blue
const int PIN_G1 = 0;    // D02, HUB75 G1, green
const int PIN_B1 = 45;   // D03, HUB75 B1, lights red
const int PIN_A = 47;    // D07, row clock
const int PIN_B = 48;    // D08, rows off (1 = dark)
const int PIN_C = 2;     // D09, row data
const int PIN_CLK = 42;  // D12
const int PIN_LAT = 41;  // D13
const int PIN_OE = 40;   // D14, R20 keeps it High (dark) without a signal

// The panel as the library sees it: one data line per color feeds a whole
// row of 32 pixels (32 clocks per row), and 64 rows are selected one after
// another by the row shift register on A and C (1/64 scan). The library
// splits its height into two halves (R1 and R2), so it is set up as
// 32 wide x 128 high: the upper 64 rows are ours, the lower half goes to
// R2/G2/B2, which are not connected (-1, held Low on the board, E182).
const int LIB_WIDTH = 32;
const int LIB_HEIGHT = 128;

// The panel as we see it: landscape, 64 x 32 (led_matrix.md,
// "Pixel order and orientation").
const int PANEL_W = 64;
const int PANEL_H = 32;

MatrixPanel_I2S_DMA *display = nullptr;
Preferences prefs;

// Settings, kept over a restart (Preferences, namespace "disptest").
uint8_t brightness = 16;   // 0-255, starts low on purpose
uint8_t speedIndex = 0;    // index into SPEEDS
bool clkPhase = true;      // clock edge of the library (clkphase)
uint8_t depthIndex = 0;    // index into DEPTHS
uint8_t rowOffset = 0;     // shifts the rows if the image starts one row off

// On the ESP32-S3 the library knows only three clock dividers: up to 10 MHz
// it runs at 10 MHz, below 20 MHz at 16 MHz, from 20 MHz at about 22.9 MHz
// (gdma_lcd_parallel16.cpp). The names are the real clocks. 10 MHz is the
// slowest the library offers without a build flag.
const HUB75_I2S_CFG::clk_speed SPEEDS[] = {HUB75_I2S_CFG::HZ_10M, HUB75_I2S_CFG::HZ_16M,
                                           HUB75_I2S_CFG::HZ_20M};
const char *SPEED_NAMES[] = {"10 MHz", "16 MHz", "22.9 MHz"};
const uint8_t SPEED_COUNT = 3;

// Color depth in bits. At 8 bits and 200 Hz the library lets the lowest bit
// planes light equally long (lsbMsbTransitionBit > 0) to reach the refresh
// rate, so grayscale steps are not even. With fewer bits the binary weighting
// (BCM) is complete: the info shows the transition bit, 0 means clean BCM.
const uint8_t DEPTHS[] = {8, 6, 5, 4};
const uint8_t DEPTH_COUNT = 4;

char currentImage = '0';
bool wifiLoad = false;
uint32_t lastAnimation = 0;
int animationStep = 0;

// ---------------------------------------------------------------------------
// Drawing in panel coordinates.

// x 0-63: the row of the row driver, 0 at the IN connector (left).
// y 0-31: 0 at the long edge where the red core of the ribbon cable lies (top).
// The 32 column bits run from the middle out to the top edge (steps 0-15)
// and from the bottom edge back to the middle (steps 16-31). Step 31 is
// shifted in first, which is pixel 0 of a library row.
void setPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b) {
  if (x < 0 || x >= PANEL_W || y < 0 || y >= PANEL_H) return;
  int step = (y <= 15) ? (15 - y) : (47 - y);
  int libX = 31 - step;
  int libY = (x + rowOffset) % PANEL_W;
  display->drawPixelRGB888(libX, libY, r, g, b);
}

void fillPanel(uint8_t r, uint8_t g, uint8_t b) {
  for (int x = 0; x < PANEL_W; x++)
    for (int y = 0; y < PANEL_H; y++) setPixel(x, y, r, g, b);
}

void drawRect(int x0, int y0, int w, int h, uint8_t r, uint8_t g, uint8_t b) {
  for (int x = x0; x < x0 + w; x++)
    for (int y = y0; y < y0 + h; y++) setPixel(x, y, r, g, b);
}

// ---------------------------------------------------------------------------
// Test images.

void imageCheckerboard() {
  for (int x = 0; x < PANEL_W; x++)
    for (int y = 0; y < PANEL_H; y++) {
      uint8_t v = ((x + y) % 2 == 0) ? 255 : 0;
      setPixel(x, y, v, v, v);
    }
}

// White frame, red top left, green top right, blue bottom left, white
// bottom right: shows orientation and whether a row or column is missing.
void imageFrame() {
  fillPanel(0, 0, 0);
  for (int x = 0; x < PANEL_W; x++) {
    setPixel(x, 0, 255, 255, 255);
    setPixel(x, PANEL_H - 1, 255, 255, 255);
  }
  for (int y = 0; y < PANEL_H; y++) {
    setPixel(0, y, 255, 255, 255);
    setPixel(PANEL_W - 1, y, 255, 255, 255);
  }
  drawRect(2, 2, 4, 4, 255, 0, 0);
  drawRect(PANEL_W - 6, 2, 4, 4, 0, 255, 0);
  drawRect(2, PANEL_H - 6, 4, 4, 0, 0, 255);
  drawRect(PANEL_W - 6, PANEL_H - 6, 4, 4, 255, 255, 255);
}

// Four bands (white, red, green, blue), each a ramp from dark to bright in
// 16 steps of 4 pixels: shows whether grayscale works and is even.
void imageGrayscale() {
  for (int x = 0; x < PANEL_W; x++) {
    uint8_t v = (uint8_t)((x / 4) * 17);  // 0, 17, ... 255
    for (int y = 0; y < 8; y++) {
      setPixel(x, y, v, v, v);
      setPixel(x, y + 8, v, 0, 0);
      setPixel(x, y + 16, 0, v, 0);
      setPixel(x, y + 24, 0, 0, v);
    }
  }
}

// About what the device will show later: a few small blocks, roughly 10 %
// of the pixels lit, for the current draw of a typical image.
void imageTypical() {
  fillPanel(0, 0, 0);
  drawRect(4, 6, 14, 3, 255, 255, 255);
  drawRect(4, 12, 3, 14, 255, 255, 255);
  drawRect(22, 6, 14, 3, 255, 255, 255);
  drawRect(33, 12, 3, 14, 255, 255, 255);
  drawRect(44, 20, 6, 6, 0, 180, 255);
  drawRect(54, 20, 6, 6, 255, 120, 0);
}

void drawImage(char key) {
  switch (key) {
    case '0': fillPanel(0, 0, 0); break;
    case '1': fillPanel(255, 255, 255); break;
    case '2': fillPanel(255, 0, 0); break;
    case '3': fillPanel(0, 255, 0); break;
    case '4': fillPanel(0, 0, 255); break;
    case '5': imageCheckerboard(); break;
    case '6': imageFrame(); break;
    case '7': imageGrayscale(); break;
    case '8': fillPanel(0, 0, 0); animationStep = 0; break;  // running line, see loop()
    case '9': imageTypical(); break;
    default: return;
  }
  currentImage = key;
}

// Image 8: a white column runs from left to right, then a white row from
// top to bottom. Shows the order of the rows and flicker on movement. Only
// the previous line is erased, so the sketch itself does not make the line
// disappear for a moment.
void drawLine(int step, uint8_t v) {
  if (step < PANEL_W) {
    for (int y = 0; y < PANEL_H; y++) setPixel(step, y, v, v, v);
  } else {
    int y = step - PANEL_W;
    for (int x = 0; x < PANEL_W; x++) setPixel(x, y, v, v, v);
  }
}

void stepAnimation() {
  const int count = PANEL_W + PANEL_H;
  drawLine((animationStep + count - 1) % count, 0);
  drawLine(animationStep, 255);
  animationStep = (animationStep + 1) % count;
}

// ---------------------------------------------------------------------------
// Serial Monitor.

void printHelp() {
  Serial.println();
  Serial.println("=== Display test (issue #138) ===");
  Serial.println("Images:  0 black   1 white   2 red   3 green   4 blue");
  Serial.println("         5 checkerboard   6 frame + colored corners   7 grayscale ramps");
  Serial.println("         8 running column/row   9 typical image (~10 % lit)");
  Serial.println("Brightness:  + brighter   - darker   l lowest (1)   m middle (128)   x max (255)");
  Serial.println("Wi-Fi load:  w on/off (scans networks continuously, no connection)");
  Serial.println("Settings (restart): s clock speed   c clock phase   g color depth");
  Serial.println("Settings (at once):  r row offset +1   R row offset -1");
  Serial.println("Other:  i info   h this help   z reset all settings");
  Serial.println();
}

void printInfo() {
  Serial.println();
  Serial.printf("Chip: %s rev %d, %d cores\n", ESP.getChipModel(), ESP.getChipRevision(), ESP.getChipCores());
  Serial.printf("Flash: %u MB\n", (unsigned)(ESP.getFlashChipSize() / (1024 * 1024)));
  Serial.printf("PSRAM: %u KB (about 8 MB expected on the N16R8, a little less than 8192 KB is normal)\n",
                (unsigned)(ESP.getPsramSize() / 1024));
  Serial.printf("Free RAM: %u KB\n", (unsigned)(ESP.getFreeHeap() / 1024));
  Serial.printf("Image: %c   brightness: %u/255   Wi-Fi load: %s\n", currentImage, brightness, wifiLoad ? "on" : "off");
  Serial.printf("Clock: %s   clock phase: %s   row offset: %u\n", SPEED_NAMES[speedIndex],
                clkPhase ? "true" : "false", rowOffset);
  Serial.printf("Color depth: %u bits   transition bit: %d (0 = full binary weighting)   latch blanking: %u\n",
                DEPTHS[depthIndex], display->get_lsbMsbTransitionBit(), display->getCfg().latch_blanking);
  Serial.println();
}

void saveAndRestart(const char *what) {
  prefs.putUChar("speed", speedIndex);
  prefs.putBool("phase", clkPhase);
  prefs.putUChar("depth", depthIndex);
  Serial.printf("%s -> saved, restarting ...\n", what);
  Serial.flush();
  delay(200);
  ESP.restart();
}

void setBrightness(int value) {
  brightness = (uint8_t)constrain(value, 0, 255);
  display->setBrightness8(brightness);
  prefs.putUChar("bright", brightness);
  Serial.printf("Brightness %u/255\n", brightness);
}

void handleKey(char key) {
  switch (key) {
    case '0': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9':
      drawImage(key);
      Serial.printf("Image %c\n", key);
      break;
    case '+': setBrightness(brightness < 16 ? brightness + 1 : brightness + 16); break;
    case '-': setBrightness(brightness > 16 ? brightness - 16 : (brightness > 1 ? brightness - 1 : 1)); break;
    case 'l': setBrightness(1); break;
    case 'm': setBrightness(128); break;
    case 'x': setBrightness(255); break;
    case 'w':
      wifiLoad = !wifiLoad;
      if (wifiLoad) {
        WiFi.mode(WIFI_STA);
        WiFi.scanNetworks(true);  // asynchronous, restarted in loop()
      } else {
        WiFi.scanDelete();
        WiFi.mode(WIFI_OFF);
      }
      Serial.printf("Wi-Fi load %s\n", wifiLoad ? "on" : "off");
      break;
    case 's':
      speedIndex = (speedIndex + 1) % SPEED_COUNT;
      saveAndRestart(SPEED_NAMES[speedIndex]);
      break;
    case 'g': {
      depthIndex = (depthIndex + 1) % DEPTH_COUNT;
      char text[24];
      snprintf(text, sizeof(text), "color depth %u bits", DEPTHS[depthIndex]);
      saveAndRestart(text);
      break;
    }
    case 'c':
      clkPhase = !clkPhase;
      saveAndRestart(clkPhase ? "clock phase true" : "clock phase false");
      break;
    case 'r': case 'R':
      rowOffset = (rowOffset + (key == 'r' ? 1 : PANEL_W - 1)) % PANEL_W;
      prefs.putUChar("rowoff", rowOffset);
      drawImage(currentImage);
      Serial.printf("Row offset %u\n", rowOffset);
      break;
    case 'i': printInfo(); break;
    case 'h': case '?': printHelp(); break;
    case 'z':
      prefs.clear();
      Serial.println("All settings reset, restarting ...");
      Serial.flush();
      delay(200);
      ESP.restart();
      break;
    default: break;  // line endings and other keys
  }
}

// ---------------------------------------------------------------------------

void setup() {
  Serial.begin(115200);
  delay(1500);  // time for the Serial Monitor to connect over native USB

  prefs.begin("disptest", false);
  brightness = prefs.getUChar("bright", 16);
  speedIndex = prefs.getUChar("speed", 0) % SPEED_COUNT;
  clkPhase = prefs.getBool("phase", true);
  rowOffset = prefs.getUChar("rowoff", 0) % PANEL_W;
  depthIndex = prefs.getUChar("depth", 0) % DEPTH_COUNT;

  HUB75_I2S_CFG::i2s_pins pins = {
      PIN_B1, PIN_G1, PIN_R1,  // r1, g1, b1: red and blue swapped, see above
      -1, -1, -1,              // r2, g2, b2: not connected (E182)
      PIN_A, PIN_B, PIN_C,
      -1, -1,                  // d, e: not used on this panel
      PIN_LAT, PIN_OE, PIN_CLK};
  HUB75_I2S_CFG cfg(LIB_WIDTH, LIB_HEIGHT, 1, pins);
  cfg.driver = HUB75_I2S_CFG::SHIFTREG;      // DP5125F: plain shifting, no start configuration
  cfg.line_decoder = HUB75_I2S_CFG::SM5368;  // A row clock, B blanking, C row data (RT5960)
  cfg.i2sspeed = SPEEDS[speedIndex];
  // The constructor derived the latch blanking from its default clock; set it
  // again for the clock chosen here, as the library does (8 above 10 MHz).
  cfg.latch_blanking = (SPEEDS[speedIndex] > HUB75_I2S_CFG::HZ_10M) ? 8 : 4;
  cfg.clkphase = clkPhase;
  cfg.min_refresh_rate = 200;                // led_matrix.md: rather 200 Hz than 100 Hz
  cfg.setPixelColorDepthBits(DEPTHS[depthIndex]);

  display = new MatrixPanel_I2S_DMA(cfg);
  // FW-H05 (no flash at start) is not guaranteed here: begin() hands OE to
  // the LCD peripheral before the DMA stream runs. Whether a row flashes at
  // start or after a restart (s, c, g, z) is one of the things to look for.
  if (!display->begin()) {
    Serial.println("ERROR: display->begin() failed (not enough memory?). OE set High, matrix dark.");
    delete display;
    display = nullptr;
    pinMode(PIN_OE, OUTPUT);
    digitalWrite(PIN_OE, HIGH);
    return;
  }
  display->setBrightness8(0);
  display->clearScreen();
  display->setBrightness8(brightness);

  printHelp();
  printInfo();
  drawImage('6');  // frame with colored corners
  Serial.println("Image 6 (frame). Type a key and press Enter.");
}

void loop() {
  if (display == nullptr) return;

  while (Serial.available() > 0) {
    handleKey((char)Serial.read());
  }

  if (currentImage == '8' && millis() - lastAnimation >= 50) {
    lastAnimation = millis();
    stepAnimation();
  }

  if (wifiLoad && WiFi.scanComplete() != WIFI_SCAN_RUNNING) {
    WiFi.scanDelete();
    WiFi.scanNetworks(true);
  }
}
