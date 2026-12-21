// Pulse meter for the breadboard (issue #446), Arduino IDE.
//
// A second ESP32 that listens to the heartbeat, EN and the lines of the
// watchdog on breadboard 2 and prints lengths, gaps and counts, in place of a
// logic analyzer. It only listens: every line is an input behind a series
// resistor. Wiring and commands are in README.md next to this file.
//
// This is a test tool, not the firmware (src/firmware/, ESP-IDF).
//
// Arduino IDE settings: board "ESP32S3 Dev Module", USB CDC On Boot
// "Enabled" (the output goes over the port "USB").

#include <Arduino.h>
#include <atomic>
#include <esp_timer.h>

#include "pulse_meter_logic.h"

using namespace pulse_meter;

// Pins of this ESP32, not of the device. In the order of Channel. None of them
// is a matrix pin, so the display test can stay wired on breadboard 1.
const uint8_t INPUT_GPIO[kChannels] = {
    16,  // heartbeat   ← GPIO16 of the device (B10)
    4,   // EN          ← RST of the device
    5,   // enable      ← ATtiny PB3 (B08)
    6,   // reset       ← ATtiny PB4 (B12)
    7,   // clear       ← MCP23017 GPB7 (B11)
    15,  // main switch ← GPIO15 of the device (B07)
};
const uint8_t TEST_GPIO = 18;  // pulses to check the meter itself, only after "t"

const int64_t SUMMARY_US = 600LL * 1000 * 1000;  // every 10 min

// ---------------------------------------------------------------------------
// The interrupt only stores the edges, loop() works them out. All interrupts
// run on one core, so there is one writer and one reader.
struct Edge {
  int64_t t;
  uint8_t channel;
  bool high;
};
const uint32_t RING = 2048;  // a power of two; approx. 4 min of heartbeats
Edge ring[RING];
std::atomic<uint32_t> head{0};
std::atomic<uint32_t> tail{0};
std::atomic<uint32_t> lost{0};

void IRAM_ATTR onEdge(void *arg) {
  const uint32_t channel = (uint32_t)arg;
  const int64_t t = esp_timer_get_time();
  const bool high = digitalRead(INPUT_GPIO[channel]);
  const uint32_t h = head.load(std::memory_order_relaxed);
  if (h - tail.load(std::memory_order_acquire) >= RING) {
    lost.fetch_add(1, std::memory_order_relaxed);
    return;
  }
  ring[h % RING] = {t, (uint8_t)channel, high};
  head.store(h + 1, std::memory_order_release);
}

void printLine(const char *line) { Serial.println(line); }

Meter meter(printLine);
int64_t lastSummary = 0;

// ---------------------------------------------------------------------------
// Test pulses: 5 ms every 250 ms at GPIO18, to be fed into GPIO16.
esp_timer_handle_t testStart = nullptr;
esp_timer_handle_t testEnd = nullptr;
bool testing = false;

void toggleTest() {
  testing = !testing;
  if (testing) {
    pinMode(TEST_GPIO, OUTPUT);
    esp_timer_start_periodic(testStart, 250000);
  } else {
    esp_timer_stop(testStart);
    esp_timer_stop(testEnd);  // fails if it is not running, that is fine
    pinMode(TEST_GPIO, INPUT);
  }
  Serial.printf("test pulses at GPIO%u: %s\n", TEST_GPIO, testing ? "on" : "off");
}

void help() {
  Serial.println("i = summary, z = counters to zero, t = test pulses at GPIO18 on/off, h = this list");
}

void setup() {
  Serial.begin(115200);
  delay(1500);  // the USB port needs a moment, or the first lines are lost
  esp_timer_create_args_t args = {};
  args.callback = [](void *) {
    digitalWrite(TEST_GPIO, HIGH);
    esp_timer_start_once(testEnd, 5000);
  };
  args.name = "test_start";
  ESP_ERROR_CHECK(esp_timer_create(&args, &testStart));
  args.callback = [](void *) { digitalWrite(TEST_GPIO, LOW); };
  args.name = "test_end";
  ESP_ERROR_CHECK(esp_timer_create(&args, &testEnd));

  Serial.println("pulse meter start");
  help();
  for (int i = 0; i < kChannels; i++) {
    pinMode(INPUT_GPIO[i], INPUT);
    const bool high = digitalRead(INPUT_GPIO[i]);
    meter.begin((Channel)i, high);
    Serial.printf("GPIO%u level=%d\n", INPUT_GPIO[i], high);
  }
  const int64_t now = esp_timer_get_time();
  meter.clear(now);
  lastSummary = now;
  for (int i = 0; i < kChannels; i++) {
    attachInterruptArg(INPUT_GPIO[i], onEdge, (void *)i, CHANGE);
  }
}

void loop() {
  const int64_t now = esp_timer_get_time();  // before the edges are read, so no edge is missed by tick()
  uint32_t i = tail.load(std::memory_order_relaxed);
  while (i != head.load(std::memory_order_acquire)) {
    const Edge e = ring[i % RING];
    tail.store(++i, std::memory_order_release);
    meter.edge((Channel)e.channel, e.high, e.t);
  }
  meter.tick(now);

  if (now - lastSummary >= SUMMARY_US) {
    lastSummary = now;
    meter.summary(now, lost.load());
  }
  while (Serial.available()) {
    switch (Serial.read()) {
      case 'i': meter.summary(now, lost.load()); break;
      case 'z':
        meter.clear(now);
        lost.store(0);
        Serial.println("counters at zero");
        break;
      case 't': toggleTest(); break;
      case 'h': help(); break;
      default: break;  // line endings
    }
  }
  delay(1);
}
