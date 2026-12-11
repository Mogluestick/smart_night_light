// RGB LED test
// Goal: check the wiring, learn how PWM mixes colours, and find a dim, warm colour

// Pin numbers (PWM pins) for each colour
const int PIN_RED = 9;
const int PIN_GREEN = 10;
const int PIN_BLUE = 11;

void setup() {
  // The Arduino sends signals to the LED, so the pins are outputs
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_BLUE, OUTPUT);
}

// Sets the LED colour.  0 (off) to 255 (full brightness)
// analogWrite() uses PWM: the pin switches on and off very fast, and the share of time it is on decides how bright the colour looks.
// For a common anode LED, use 255 - red (and so on), because the signal is reversed
void setColor(int red, int green, int blue) {
  analogWrite(PIN_RED, red);
  analogWrite(PIN_GREEN, green);
  analogWrite(PIN_BLUE, blue);
}

void loop() {
  // Step 1: test each colour alone, to check the pins and wiring.
  setColor(255, 0, 0);   // red only
  delay(1000);
  setColor(0, 255, 0);   // green only
  delay(1000);
  setColor(0, 0, 255);   // blue only
  delay(1000);

  // Step 2: fade red from off to full, to see PWM brightness at work.
  for (int brightness = 0; brightness <= 255; brightness++) {
    setColor(brightness, 0, 0);
    delay(10);           // small pause so the fade is visible
  }

  // Step 3: a warm, dim night-light colour (starting guess, adjust by eye).
  setColor(40, 12, 0);
  delay(3000);
}
