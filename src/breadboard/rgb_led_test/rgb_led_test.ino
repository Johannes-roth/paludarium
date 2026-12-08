// RGB LED test (issue #139, connection table group C, check (2)).
// Finds out which GPIO drives the RGB LED of the board: GPIO38 or GPIO48.
// Not the firmware. Run it on the board alone, plugged in only over USB,
// nothing else connected (GPIO48 is matrix B on the breadboard, E182).
//
// It sends the LED a color on one pin after the other, low brightness:
//   GPIO38 -> red   for 3 s
//   GPIO48 -> blue  for 3 s
// with 1 s dark in between. The Serial Monitor (115200 baud) names the pin.

const uint8_t kPins[] = {38, 48};
const char *kColors[] = {"red", "blue"};
const uint8_t kLevel = 32;  // of 255, enough to see, not glaring

void setColor(uint8_t pin, uint8_t idx, bool on) {
  uint8_t v = on ? kLevel : 0;
  if (idx == 0) {
    rgbLedWrite(pin, v, 0, 0);  // red
  } else {
    rgbLedWrite(pin, 0, 0, v);  // blue
  }
}

void setup() {
  Serial.begin(115200);
  delay(1500);  // time for the USB port to appear
  Serial.println("RGB LED test: GPIO38 = red, GPIO48 = blue");
  for (uint8_t i = 0; i < 2; i++) {
    setColor(kPins[i], i, false);
  }
}

void loop() {
  for (uint8_t i = 0; i < 2; i++) {
    Serial.printf("GPIO%u: %s now\n", kPins[i], kColors[i]);
    setColor(kPins[i], i, true);
    delay(3000);
    setColor(kPins[i], i, false);
    delay(1000);
  }
}
