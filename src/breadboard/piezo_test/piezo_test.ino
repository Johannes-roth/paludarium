// Piezo test for the breadboard (issue #457), Arduino IDE.
//
// Plays the sounds of the HMI prototype on the piezo LS1 through Q5, at 5 V
// or through the 12 V stage (Q6, Q7), so that the user can hear whether the
// 12 V stage is needed (E85, buzzer.md). Commands come as text lines over the
// Serial Monitor or from the tab "Sound" of the HMI prototype (Web Serial).
//
// This is a test tool, not the firmware (src/firmware/, ESP-IDF). It drives
// only the piezo: no load, no main switch, no heartbeat. How to use it is in
// README.md next to this file.
//
// Arduino IDE settings: board "ESP32S3 Dev Module", USB CDC On Boot
// "Enabled" (the output goes over the port "USB").

#include <Arduino.h>

// ---------------------------------------------------------------------------
// Pins. GPIO17 is E08 of the connection table, the same number as pins::kPiezo
// in src/firmware/components/pins/include/pins.h (pins_header_test.py
// compares them). In the device the 12 V stage is switched by MCP23017 GPA7
// (E11); on the breadboard a spare ESP32 pin takes its place (GPIO3, E182,
// comment on #457). R35 keeps Q7 off while GPIO3 is still an input at start.
const int PIN_PIEZO = 17;    // E08, Q5 base via R27
const int STAGE_12V_GPIO = 3; // stands in for E11 (MCP GPA7), Q7 base via R34

// LEDC: 10 bits, so 1024 steps per period. Full volume is 50 % duty cycle
// (512): a symmetric square wave, the cleanest sound and the strongest
// fundamental (buzzer.md, "at full duty cycle"). Volume v % of a tone gives
// v % of 512, times the volume factor. A smaller duty cycle is quieter but
// thinner (buzzer.md, "Duty cycle").
const uint8_t RESOLUTION = 10;
const uint32_t FULL_DUTY = 512;

// Range of pitches the sketch plays; outside it a tone is clamped.
const uint32_t HZ_MIN = 100;
const uint32_t HZ_MAX = 20000;
const uint32_t MS_MAX = 10000;  // one tone at most 10 s

// A tone as in src/hmi_prototype/js/sounds.js: [hz, ms, volume, glide].
struct Tone {
  uint32_t hz;     // 0 = a pause
  uint32_t ms;
  uint8_t volume;  // 0-100 %
  bool glide;      // slides to the pitch of the next tone during this one
};

const int MAX_TONES = 128;
Tone tones[MAX_TONES];
int toneCount = 0;

// Playing, without blocking, so that "s" stops at once.
bool playing = false;
bool sweeping = false;      // prints every pitch as it starts
int current = 0;
uint32_t toneStart = 0;     // millis() at the start of the current tone
uint32_t lastHz = 0;        // the pitch LEDC runs at now, 0 = not set yet

uint8_t factor = 100;       // volume factor 0-100 %, for all tones
bool stage12 = false;       // 12 V stage on

String line;                // the command line being received

// ---------------------------------------------------------------------------
// Output

void silence() {
  ledcWrite(PIN_PIEZO, 0);  // Q5 off: R30 discharges the piezo, no current
}

void setPitch(uint32_t hz) {
  hz = constrain(hz, HZ_MIN, HZ_MAX);
  if (hz == lastHz) return;
  if (ledcChangeFrequency(PIN_PIEZO, hz, RESOLUTION) == 0) {
    Serial.printf("ERROR: LEDC cannot run at %lu Hz\n", (unsigned long)hz);
    return;
  }
  lastHz = hz;
}

uint32_t dutyOf(uint8_t volume) {
  return (uint32_t)volume * factor * FULL_DUTY / 10000;
}

void stopPlaying();

// Switches only while silent: a running sound stops first.
void setStage(bool on) {
  stopPlaying();
  stage12 = on;
  digitalWrite(STAGE_12V_GPIO, on ? HIGH : LOW);
  Serial.println(on ? "12 V stage ON (Q7 on, Q6 feeds 12 V)" : "5 V (12 V stage off)");
}

// ---------------------------------------------------------------------------
// Playing

void startTone(int i) {
  const Tone &t = tones[i];
  current = i;
  toneStart = millis();
  if (t.hz == 0) {
    silence();
    return;
  }
  setPitch(t.hz);
  ledcWrite(PIN_PIEZO, dutyOf(t.volume));
  if (sweeping) Serial.printf("%lu Hz\n", (unsigned long)t.hz);
}

void startPlaying(bool sweep) {
  if (toneCount == 0) {
    Serial.println("Nothing to play.");
    return;
  }
  sweeping = sweep;
  playing = true;
  startTone(0);
}

void stopPlaying() {
  silence();
  playing = false;
  sweeping = false;
}

void updatePlaying() {
  if (!playing) return;
  const Tone &t = tones[current];
  uint32_t elapsed = millis() - toneStart;
  if (elapsed >= t.ms) {
    if (current + 1 >= toneCount) {
      stopPlaying();
      Serial.println("done");
      return;
    }
    startTone(current + 1);
    return;
  }
  // Gliding: the pitch moves in a straight line to the next tone, as the
  // player in the browser does (sound_player.js).
  if (t.glide && t.hz > 0 && current + 1 < toneCount && tones[current + 1].hz > 0) {
    int32_t from = t.hz;
    int32_t to = tones[current + 1].hz;
    setPitch(from + (int32_t)((int64_t)(to - from) * elapsed / t.ms));
  }
}

// ---------------------------------------------------------------------------
// Commands

// All whole numbers of a text, in order; anything else separates them. So
// "4000 50 100 0", "4000,50,100,0" and "[[4000, 50, 100, 0], …]" (copied from
// sounds.js) all read the same. Returns how many were found, at most max.
int numbersOf(const String &text, long *out, int max) {
  int n = 0;
  long value = 0;
  bool inNumber = false;
  for (unsigned int i = 0; i <= text.length(); i++) {
    char c = i < text.length() ? text[i] : ' ';
    if (c >= '0' && c <= '9') {
      value = value * 10 + (c - '0');
      if (value > 1000000) value = 1000000;
      inNumber = true;
    } else if (inNumber) {
      if (n < max) out[n] = value;
      n++;
      value = 0;
      inNumber = false;
    }
  }
  return n;
}

void loadTones(const String &text) {
  static long v[MAX_TONES * 4];
  int n = numbersOf(text, v, MAX_TONES * 4);
  if (n == 0 || n % 4 != 0) {
    Serial.printf("ERROR: %d numbers, a tone has 4 (hz ms volume glide)\n", n);
    return;
  }
  if (n > MAX_TONES * 4) {
    Serial.printf("ERROR: %d tones, at most %d\n", n / 4, MAX_TONES);
    return;
  }
  stopPlaying();
  toneCount = n / 4;
  uint32_t total = 0;
  for (int i = 0; i < toneCount; i++) {
    tones[i].hz = v[i * 4] == 0 ? 0 : constrain(v[i * 4], (long)HZ_MIN, (long)HZ_MAX);
    tones[i].ms = constrain(v[i * 4 + 1], 1L, (long)MS_MAX);
    tones[i].volume = constrain(v[i * 4 + 2], 0L, 100L);
    tones[i].glide = v[i * 4 + 3] != 0;
    total += tones[i].ms;
  }
  Serial.printf("play %d tones, %lu ms, factor %u %%, %s\n", toneCount,
                (unsigned long)total, factor, stage12 ? "12 V" : "5 V");
  startPlaying(false);
}

// One tone: t hz [ms] [volume]
void oneTone(const String &args) {
  long v[3] = {4000, 1000, 100};
  int n = numbersOf(args, v, 3);
  if (n == 0) {
    Serial.println("t hz [ms] [volume], e.g. t 4000 1000 100");
    return;
  }
  stopPlaying();
  toneCount = 1;
  tones[0] = {(uint32_t)constrain(v[0], (long)HZ_MIN, (long)HZ_MAX),
              (uint32_t)constrain(v[1], 1L, (long)MS_MAX), (uint8_t)constrain(v[2], 0L, 100L), false};
  startPlaying(false);
}

// Sweep: w [from] [to] [step] [ms] [volume]. Every pitch is printed as it
// starts: the loudest one is near the resonance (4000 ± 500 Hz by the
// datasheet).
void sweep(const String &args) {
  long v[5] = {1000, 8000, 100, 150, 100};
  numbersOf(args, v, 5);
  long from = constrain(v[0], (long)HZ_MIN, (long)HZ_MAX);
  long to = constrain(v[1], (long)HZ_MIN, (long)HZ_MAX);
  long step = max(1L, v[2]);
  if (to < from) {
    long x = from; from = to; to = x;
  }
  int count = (to - from) / step + 1;
  if (count > MAX_TONES) {
    Serial.printf("ERROR: %d steps, at most %d: a larger step or a smaller range\n", count, MAX_TONES);
    return;
  }
  stopPlaying();
  toneCount = count;
  for (int i = 0; i < count; i++) {
    tones[i] = {(uint32_t)(from + i * step), (uint32_t)constrain(v[3], 1L, (long)MS_MAX),
                (uint8_t)constrain(v[4], 0L, 100L), false};
  }
  Serial.printf("sweep %ld to %ld Hz in steps of %ld Hz, %ld ms each\n", from, to, step, v[3]);
  startPlaying(true);
}

void help() {
  Serial.println();
  Serial.println("Piezo test (#457). One command per line:");
  Serial.println("  p hz ms volume glide  hz ms volume glide ...   play these tones");
  Serial.println("      (also [[4000, 50, 100, 0], ...] as in sounds.js; a line that");
  Serial.println("       starts with [ plays as well)");
  Serial.println("  r              play the last tones again");
  Serial.println("  t hz [ms] [v]  one tone, e.g. t 4000 1000 100");
  Serial.println("  w [from] [to] [step] [ms] [v]  sweep, default w 1000 8000 100 150 100");
  Serial.println("  5v / 12v       5 V, or the 12 V stage on");
  Serial.println("  f 0-100        volume factor in % for all tones (now: " + String(factor) + ")");
  Serial.println("  s              stop");
  Serial.println("  i              info");
  Serial.println("  h              this list");
  Serial.println("Volume 100 % = 50 % duty cycle; v % = v % of that, times the factor.");
}

void info() {
  Serial.printf("stage %s, factor %u %%, %d tones loaded, %s\n", stage12 ? "12 V" : "5 V",
                factor, toneCount, playing ? "playing" : "silent");
}

void command(String text) {
  text.trim();
  if (text.length() == 0) return;
  String lower = text;
  lower.toLowerCase();
  if (lower == "5v" || lower == "5") {
    setStage(false);
  } else if (lower == "12v" || lower == "12") {
    setStage(true);
  } else if (lower == "s") {
    stopPlaying();
    Serial.println("stopped");
  } else if (lower == "r") {
    startPlaying(false);
  } else if (lower == "h" || lower == "?") {
    help();
  } else if (lower == "i") {
    info();
  } else if (lower[0] == 'f') {
    long v[1];
    if (numbersOf(text.substring(1), v, 1) == 1) {
      factor = constrain(v[0], 0L, 100L);
      Serial.printf("volume factor %u %%\n", factor);
    } else {
      Serial.println("f 0-100, e.g. f 35");
    }
  } else if (lower[0] == 'p') {
    loadTones(text.substring(1));
  } else if (lower[0] == '[') {
    loadTones(text);
  } else if (lower[0] == 't') {
    oneTone(text.substring(1));
  } else if (lower[0] == 'w') {
    sweep(text.substring(1));
  } else {
    Serial.println("Unknown command \"" + text + "\", h shows the list.");
  }
}

// ---------------------------------------------------------------------------

void setup() {
  // Off first: the 12 V stage and the piezo stay silent from the start.
  pinMode(STAGE_12V_GPIO, OUTPUT);
  digitalWrite(STAGE_12V_GPIO, LOW);
  Serial.begin(115200);
  if (!ledcAttach(PIN_PIEZO, 4000, RESOLUTION)) {
    Serial.println("ERROR: LEDC on GPIO17 could not be set up");
  }
  lastHz = 4000;
  silence();
  delay(1500);  // time for the Serial Monitor to connect over USB
  help();
  info();
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (line.length()) command(line);
      line = "";
    } else if (line.length() < 4096) {
      line += c;
    }
  }
  updatePlaying();
}
