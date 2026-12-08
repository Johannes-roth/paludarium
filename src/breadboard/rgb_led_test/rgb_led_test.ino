// RGB LED test (issue #139, connection table group C, check (2)).
// Finds out which GPIO drives the RGB LED of the board: GPIO38 or GPIO48.
// Not the firmware. Run it on the board alone, plugged in only over USB,
// nothing else connected (GPIO48 is matrix B on the breadboard, E182).
//
// The pins are told apart by the number of blinks, not by the color:
// the color order of WS2812 clones varies (GRB or RGB), white is white in
// every order.
//   GPIO38 -> 1 blink
//   GPIO48 -> 2 blinks
// with a long dark pause after each pin. The Serial Monitor (115200 baud)
// names the pin.

const uint8_t kPins[] = {38, 48};
const uint8_t kLevel = 32;  // of 255, enough to see, not glaring

void blink(uint8_t pin, uint8_t count) {
  for (uint8_t n = 0; n < count; n++) {
    rgbLedWrite(pin, kLevel, kLevel, kLevel);
    delay(400);
    rgbLedWrite(pin, 0, 0, 0);
    delay(400);
  }
}

void setup() {
  Serial.begin(115200);
  delay(1500);  // time for the USB port to appear
  Serial.println("RGB LED test: GPIO38 = 1 blink, GPIO48 = 2 blinks");
  for (uint8_t i = 0; i < 2; i++) {
    rgbLedWrite(kPins[i], 0, 0, 0);
  }
}

void loop() {
  for (uint8_t i = 0; i < 2; i++) {
    Serial.printf("GPIO%u: %u blink(s) now\n", kPins[i], i + 1);
    blink(kPins[i], i + 1);
    delay(2500);
  }
}
