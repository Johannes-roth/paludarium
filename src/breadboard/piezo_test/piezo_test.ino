// Piezo test for the breadboard (issue #457), Arduino IDE.
//
// Plays the sounds of sets A and B of the HMI prototype on the piezo LS1
// through Q5, at 5 V or through the 12 V stage (Q6, Q7), so that the user can
// hear whether the 12 V stage is needed (E85, buzzer.md). Commands over the
// Serial Monitor.
//
// This is a test tool, not the firmware (src/firmware/, ESP-IDF). It drives
// only the piezo: no load, no main switch, no heartbeat. How to use it is in
// README.md next to this file.
//
// Arduino IDE settings: board "ESP32S3 Dev Module", USB CDC On Boot
// "Enabled" (the output goes over the port "USB").

#include <Arduino.h>
#include <driver/ledc.h>

// ---------------------------------------------------------------------------
// Pins. GPIO17 is row E08 of the connection table, the same number as
// pins::kPiezo in src/firmware/components/pins/include/pins.h
// (pins_header_test.py compares them). In the device the 12 V stage is
// switched by MCP23017 GPA7 (connection table row E11); on the breadboard a
// spare ESP32 pin takes its place (GPIO3, E182, comment on #457). R35 keeps Q7
// off while GPIO3 is still an input at start.
const int PIN_PIEZO = 17;     // E08, Q5 base via R27
const int STAGE_12V_GPIO = 3; // stands in for row E11 (MCP GPA7), Q7 base via R34

// LEDC straight from ESP-IDF, not the Arduino functions: ledcChangeFrequency()
// runs ledc_timer_config(), which resets the timer at every change, so a glide
// (a new pitch every millisecond) would cut every period short. ledc_set_freq()
// changes only the divider; it takes effect at the end of the running period.
const ledc_mode_t MODE = LEDC_LOW_SPEED_MODE;
const ledc_timer_t TIMER = LEDC_TIMER_0;
const ledc_channel_t CHANNEL = LEDC_CHANNEL_0;

// 10 bits, so 1024 steps per period. Full volume is 50 % duty cycle (512): a
// symmetric square wave, the cleanest sound and the strongest fundamental
// (buzzer.md, "at full duty cycle"). Volume v % of a tone gives v % of 512,
// times the volume factor. A smaller duty cycle is quieter but thinner
// (buzzer.md, "Duty cycle").
const ledc_timer_bit_t RESOLUTION = LEDC_TIMER_10_BIT;
const uint32_t FULL_DUTY = 512;

// Pitches the sketch plays (80 MHz / 1024 / divider, the divider at most
// 1023): outside this range a tone is clamped. One tone at most 10 s.
const uint32_t HZ_MIN = 100;
const uint32_t HZ_MAX = 20000;
const uint32_t MS_MAX = 10000;
const uint32_t GLIDE_STEP_US = 1000;  // a gliding tone gets a new pitch every 1 ms

// ---------------------------------------------------------------------------
// The sounds: a copy of src/hmi_prototype/js/sounds/sets.js as of 19.12.2026.
// A tone as there: {hz, ms, volume, glide}, hz 0 = a pause, volume 0-100 %,
// glide 1 = the pitch slides to the next tone during this one. If the sets
// change in the prototype, copy them here again.
struct Tone {
  uint16_t hz;
  uint16_t ms;
  uint8_t volume;
  uint8_t glide;
};

struct Sound {
  const char *name;
  const Tone *tones;
  uint8_t count;
};

#define SOUND(name, ...)                                    \
  static const Tone name##_t[] = {__VA_ARGS__};             \
  static const Sound name = {#name, name##_t, sizeof(name##_t) / sizeof(Tone)}

namespace set_a {
SOUND(detent, {4000, 4, 50, 0});
static const Sound detent_back = {"detent_back", nullptr, 0};  // empty: plays detent
SOUND(end_stop, {2000, 14, 60, 0});
SOUND(click, {4200, 10, 70, 0});
SOUND(confirm, {0, 30, 0, 0}, {3000, 60, 60, 0}, {0, 20, 0, 0}, {4000, 90, 60, 0});
SOUND(start, {2500, 80, 60, 0}, {3000, 80, 60, 0}, {3500, 80, 60, 0}, {0, 40, 0, 0}, {4500, 160, 60, 0});
SOUND(advance_warning, {3000, 120, 40, 0}, {0, 100, 0, 0}, {3000, 120, 40, 0});
SOUND(warning, {3500, 200, 60, 0}, {0, 300, 0, 0}, {3500, 200, 60, 0});
SOUND(alarm, {2500, 250, 100, 1}, {4500, 250, 100, 1}, {2500, 250, 100, 1}, {4500, 250, 100, 0}, {0, 250, 0, 0});
const Sound *all[] = {&detent, &detent_back, &end_stop, &click, &confirm, &start, &advance_warning, &warning, &alarm};
}  // namespace set_a

namespace set_b {
SOUND(detent, {3000, 4, 50, 1}, {4500, 4, 50, 0});
SOUND(detent_back, {4500, 4, 50, 1}, {3000, 4, 50, 0});
SOUND(end_stop, {2500, 8, 60, 0}, {0, 15, 0, 0}, {2500, 8, 60, 0});
SOUND(click, {3500, 6, 70, 1}, {5000, 8, 70, 0});
SOUND(confirm, {0, 30, 0, 0}, {3500, 70, 60, 1}, {4500, 110, 60, 0});
SOUND(start, {3000, 100, 60, 1}, {4500, 200, 60, 0});
SOUND(advance_warning, {4000, 80, 40, 1}, {3000, 160, 40, 0});
SOUND(warning, {3000, 150, 60, 0}, {0, 150, 0, 0}, {3000, 150, 60, 0}, {0, 150, 0, 0}, {3000, 150, 60, 0});
SOUND(alarm, {4000, 100, 100, 0}, {0, 60, 0, 0}, {4000, 100, 100, 0}, {0, 60, 0, 0}, {4000, 100, 100, 0}, {0, 400, 0, 0});
const Sound *all[] = {&detent, &detent_back, &end_stop, &click, &confirm, &start, &advance_warning, &warning, &alarm};
}  // namespace set_b

const int SOUND_COUNT = sizeof(set_a::all) / sizeof(set_a::all[0]);

// ---------------------------------------------------------------------------
// What is playing. A sweep or a single tone is built here as a list too.
const int MAX_TONES = 128;
Tone tones[MAX_TONES];
int toneCount = 0;

bool playing = false;
bool sweeping = false;    // prints every pitch as it starts
int current = 0;
uint32_t toneStart = 0;   // micros() at the start of the current tone (a detent is 4 ms)
uint32_t lastGlide = 0;   // micros() of the last pitch change while gliding
uint32_t lastHz = 0;      // the pitch LEDC runs at now

uint8_t factor = 100;     // volume factor 0-100 %, for all tones
bool stage12 = false;     // 12 V stage on

String line;              // the command line being received

// ---------------------------------------------------------------------------
// Output

void setDuty(uint32_t duty) {
  ledc_set_duty(MODE, CHANNEL, duty);
  ledc_update_duty(MODE, CHANNEL);
}

void silence() {
  setDuty(0);  // Q5 off: R30 discharges the piezo, no current
}

void setPitch(uint32_t hz) {
  hz = constrain(hz, HZ_MIN, HZ_MAX);
  if (hz == lastHz) return;
  if (ledc_set_freq(MODE, TIMER, hz) != ESP_OK) {
    Serial.printf("ERROR: LEDC cannot run at %lu Hz\n", (unsigned long)hz);
    return;
  }
  lastHz = hz;
}

uint32_t dutyOf(uint8_t volume) {
  return (uint32_t)volume * factor * FULL_DUTY / 10000;
}

// ---------------------------------------------------------------------------
// Playing, without blocking, so that "s" stops at once.

void startTone(int i) {
  const Tone &t = tones[i];
  current = i;
  toneStart = micros();
  lastGlide = toneStart;
  if (t.hz == 0) {
    silence();
    return;
  }
  setPitch(t.hz);
  setDuty(dutyOf(t.volume));
  if (sweeping) Serial.printf("%u Hz\n", t.hz);
}

void stopPlaying() {
  silence();
  playing = false;
  sweeping = false;
}

void startPlaying(bool sweep) {
  sweeping = sweep;
  playing = true;
  startTone(0);
}

void updatePlaying() {
  if (!playing) return;
  const Tone &t = tones[current];
  uint32_t elapsed = micros() - toneStart;  // in µs
  if (elapsed >= t.ms * 1000UL) {
    if (current + 1 >= toneCount) {
      stopPlaying();
      Serial.println("done");
      return;
    }
    startTone(current + 1);
    return;
  }
  // Gliding: the pitch moves in a straight line to the next tone, as the
  // player in the browser does (sound_player.js), one step per millisecond.
  if (t.glide && t.hz > 0 && current + 1 < toneCount && tones[current + 1].hz > 0 &&
      micros() - lastGlide >= GLIDE_STEP_US) {
    lastGlide = micros();
    int32_t from = t.hz;
    int32_t to = tones[current + 1].hz;
    setPitch(from + (int32_t)((int64_t)(to - from) * elapsed / (t.ms * 1000L)));
  }
}

// ---------------------------------------------------------------------------
// Commands

void setStage(bool on) {
  stopPlaying();  // switches only while silent
  stage12 = on;
  digitalWrite(STAGE_12V_GPIO, on ? HIGH : LOW);
  Serial.println(on ? "12 V stage ON (Q7 on, Q6 feeds 12 V)" : "5 V (12 V stage off)");
}

// All whole numbers of a text, in order; anything else separates them.
// Returns how many were found, at most max are stored.
int numbersOf(const String &text, long *out, int max) {
  int n = 0;
  long value = 0;
  bool inNumber = false;
  for (unsigned int i = 0; i <= text.length(); i++) {
    char c = i < text.length() ? text[i] : ' ';
    if (c >= '0' && c <= '9') {
      value = min(value * 10 + (c - '0'), 1000000L);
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

// a <name> / b <name>: a sound of set A or B, e.g. "a alarm".
void playSound(char set, String name) {
  name.trim();
  const Sound *const *list = set == 'a' ? set_a::all : set_b::all;
  for (int i = 0; i < SOUND_COUNT; i++) {
    if (name != list[i]->name) continue;
    const Sound *s = list[i];
    // An empty "Detent back" plays "Detent", as in the prototype.
    if (s->count == 0) s = list[0];
    stopPlaying();
    toneCount = s->count;
    uint32_t total = 0;
    for (int k = 0; k < toneCount; k++) {
      tones[k] = s->tones[k];
      total += tones[k].ms;
    }
    Serial.printf("play %c %s: %d tones, %lu ms, factor %u %%, %s\n", set, s->name, toneCount,
                  (unsigned long)total, factor, stage12 ? "12 V" : "5 V");
    startPlaying(false);
    return;
  }
  Serial.println("Unknown sound \"" + name + "\", l shows the names.");
}

// t hz [ms] [volume]: one tone; hz 0 is a pause.
void oneTone(const String &args) {
  long v[3] = {4000, 1000, 100};
  if (numbersOf(args, v, 3) == 0) {
    Serial.println("t hz [ms] [volume], e.g. t 4000 1000 100");
    return;
  }
  stopPlaying();
  toneCount = 1;
  tones[0] = {(uint16_t)(v[0] == 0 ? 0 : constrain(v[0], (long)HZ_MIN, (long)HZ_MAX)),
              (uint16_t)constrain(v[1], 1L, (long)MS_MAX), (uint8_t)constrain(v[2], 0L, 100L), 0};
  Serial.printf("tone %u Hz, %u ms, volume %u %%\n", tones[0].hz, tones[0].ms, tones[0].volume);
  startPlaying(false);
}

// w [from] [to] [step] [ms] [volume]: every pitch is printed as it starts;
// the loudest one is near the resonance (4000 ± 500 Hz by the datasheet).
void sweep(const String &args) {
  long v[5] = {1000, 8000, 100, 150, 100};
  numbersOf(args, v, 5);
  long from = constrain(v[0], (long)HZ_MIN, (long)HZ_MAX);
  long to = constrain(v[1], (long)HZ_MIN, (long)HZ_MAX);
  long step = max(1L, v[2]);
  if (to < from) {
    long x = from;
    from = to;
    to = x;
  }
  int count = (to - from) / step + 1;
  if (count > MAX_TONES) {
    Serial.printf("ERROR: %d steps, at most %d: a larger step or a smaller range\n", count, MAX_TONES);
    return;
  }
  stopPlaying();
  toneCount = count;
  for (int i = 0; i < count; i++) {
    tones[i] = {(uint16_t)(from + i * step), (uint16_t)constrain(v[3], 1L, (long)MS_MAX),
                (uint8_t)constrain(v[4], 0L, 100L), 0};
  }
  Serial.printf("sweep %ld to %ld Hz in steps of %ld Hz, %u ms each\n", from, to, step, tones[0].ms);
  startPlaying(true);
}

void listSounds() {
  Serial.print("Sounds (a <name> or b <name>):");
  for (int i = 0; i < SOUND_COUNT; i++) Serial.printf(" %s", set_a::all[i]->name);
  Serial.println();
}

void help() {
  Serial.println();
  Serial.println("Piezo test (#457). One command per line:");
  Serial.println("  a <name> / b <name>  a sound of set A or B, e.g. a alarm");
  Serial.println("  l              the names of the sounds");
  Serial.println("  t hz [ms] [v]  one tone, e.g. t 4000 1000 100");
  Serial.println("  w [from] [to] [step] [ms] [v]  sweep, default w 1000 8000 100 150 100");
  Serial.println("  5v / 12v       5 V, or the 12 V stage on");
  Serial.println("  f 0-100        volume factor in % for all tones");
  Serial.println("  s              stop");
  Serial.println("  i              info");
  Serial.println("  h              this list");
  Serial.println("Volume 100 % = 50 % duty cycle; v % = v % of that, times the factor.");
  listSounds();
}

void info() {
  Serial.printf("stage %s, factor %u %%, %s\n", stage12 ? "12 V" : "5 V", factor,
                playing ? "playing" : "silent");
}

void command(String text) {
  text.trim();
  text.toLowerCase();
  if (text.length() == 0) return;
  char c = text[0];
  String args = text.substring(1);
  if (text == "5v" || text == "5") {
    setStage(false);
  } else if (text == "12v" || text == "12") {
    setStage(true);
  } else if (text == "s") {
    stopPlaying();
    Serial.println("stopped");
  } else if (text == "h" || text == "?") {
    help();
  } else if (text == "i") {
    info();
  } else if (text == "l") {
    listSounds();
  } else if ((c == 'a' || c == 'b') && text.length() > 1 && text[1] == ' ') {
    playSound(c, args);
  } else if (c == 'f') {
    long v[1];
    if (numbersOf(args, v, 1) == 1) {
      factor = constrain(v[0], 0L, 100L);
      Serial.printf("volume factor %u %%\n", factor);
    } else {
      Serial.println("f 0-100, e.g. f 35");
    }
  } else if (c == 't') {
    oneTone(args);
  } else if (c == 'w') {
    sweep(args);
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

  ledc_timer_config_t timer = {};
  timer.speed_mode = MODE;
  timer.duty_resolution = RESOLUTION;
  timer.timer_num = TIMER;
  timer.freq_hz = 4000;
  timer.clk_cfg = LEDC_USE_APB_CLK;  // 80 MHz: 100 Hz to 20 kHz at 10 bits
  ledc_channel_config_t channel = {};
  channel.gpio_num = PIN_PIEZO;
  channel.speed_mode = MODE;
  channel.channel = CHANNEL;
  channel.timer_sel = TIMER;
  channel.duty = 0;
  channel.hpoint = 0;
  bool ok = ledc_timer_config(&timer) == ESP_OK && ledc_channel_config(&channel) == ESP_OK;
  lastHz = 4000;

  delay(1500);  // time for the Serial Monitor to connect over USB
  if (!ok) Serial.println("ERROR: LEDC on GPIO17 could not be set up");
  help();
  info();
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (line.length()) command(line);
      line = "";
    } else if (line.length() < 200) {
      line += c;
    }
  }
  updatePlaying();
}
