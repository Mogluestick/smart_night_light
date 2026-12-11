// Smart Night Light
// Combine the LDR, ultrasonic sensor, RGB LED and joystick

// LDR pin
const int PIN_LDR = A0;

// Ultrasonic sensor pins
const int PIN_TRIG = 7;
const int PIN_ECHO = 8;

// RGB LED pins
const int PIN_RED = 9;
const int PIN_GREEN = 10;
const int PIN_BLUE = 11;

// Joystick pins
const int PIN_X = A1;
const int PIN_Y = A2;
const int PIN_SW = 2;

// Thresholds that decide when the light turns on can be adjusted/ below 300 is dark
int darknessThreshold = 300;
int distanceThreshold = 30;

// Current and desired LED brightness
int currentBrightness = 0;
int targetBrightness = 0;

// Timing for fading
unsigned long previousFadeTime = 0;
int fadeInterval = 20;

// Timing for sensor readings.
unsigned long previousSensorTime = 0;
int sensorInterval = 200;

void setup() {

    Serial.begin(9600);

    //Ultrasonic sensor
    pinMode(PIN_TRIG, OUTPUT);
    pinMode(PIN_ECHO, INPUT);

    //RGB LED pins as outputs
    pinMode(PIN_RED, OUTPUT);
    pinMode(PIN_GREEN, OUTPUT);
    pinMode(PIN_BLUE, OUTPUT);

    // joystick button
    // Pressed = 0, released = 1
    pinMode(PIN_SW, INPUT_PULLUP);

    // Make sure the RGB LED starts turned off
    setColor(0, 0, 0);
}

// Read the brightness of the room; 0 and 1023.
int readLight() {
    int lightValue = analogRead(PIN_LDR);
    return lightValue;
}

// distance using the ultrasonic sensor.
float readDistance() {

    //trigger pin starts LOW.
    digitalWrite(PIN_TRIG, LOW);
    delayMicroseconds(2);

    // Send an ultrasonic pulse.
    digitalWrite(PIN_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);

    // Measure how long the echo takes to return and stop waiting after 30,000 microseconds
    unsigned long duration = pulseIn(PIN_ECHO, HIGH, 30000);

    // If no echo is received, return -1.
    if (duration == 0) {
        return -1;
    }

    // Travel time into centimetres
    // Divide by 2 because sound travels to the object and then back to the sensor
    float distance = duration * 0.0343 / 2;

    return distance;
}

// Brightness
// Each colour has a value between 0 and 255.
void setColor(int red, int green, int blue) {

    analogWrite(PIN_RED, red);
    analogWrite(PIN_GREEN, green);
    analogWrite(PIN_BLUE, blue);
}

// Gradually fade the LED in or out
void fadeLight() {

    // Check if 20 milliseconds have passed
    if (millis() - previousFadeTime >= fadeInterval) {

        previousFadeTime = millis();

        // Increase or decrease brightness
        if (currentBrightness < targetBrightness) {
            currentBrightness++;
        } else if (currentBrightness > targetBrightness) {
            currentBrightness--;
        }

        // Maintain the warm orange colour
        int greenBrightness = currentBrightness * 12 / 40;

        setColor(currentBrightness, greenBrightness, 0);
    }
}







// space so its easier to find the void loop function









void loop() {
    // Check if it is time to read the sensors.
    if (millis() - previousSensorTime >= sensorInterval) {

    previousSensorTime = millis();

    // Read both sensors
    int lightValue = readLight();
    float distance = readDistance();

    // Read the joystick positions and button
    int xValue = analogRead(PIN_X);
    int yValue = analogRead(PIN_Y);
    int buttonState = digitalRead(PIN_SW);

    // Store whether the night light is on or off
    int lightState = 0;

    // Turn on the light only when:
    // 1. The room is dark
    // 2. The distance reading is valid
    // 3. Someone is within the distance threshold
    if (lightValue < darknessThreshold &&
        distance > 0 &&
        distance < distanceThreshold) {

        // Produce a dim, warm yellow-orange colour
        // Set the desired brightness when activated
        targetBrightness = 40;
        lightState = 1;

    } else {

        // Turn off all three colours
        // Set the desired brightness to off
        targetBrightness = 0;
        lightState = 0;
    }

    // LDR reading:
    Serial.print("Light: ");
    Serial.print(lightValue);

    // Distance:
    Serial.print(" | Distance: ");
    Serial.print(distance);
    Serial.print(" cm");

    // Joystick readings:
    Serial.print(" | X: ");
    Serial.print(xValue);

    Serial.print(" | Y: ");
    Serial.print(yValue);

    Serial.print(" | Button: ");
    Serial.print(buttonState);

    // If night light is on or off:
    Serial.print(" | LED: ");
    Serial.println(lightState);

    } 
    // End of sensor timing.

    // Update the LED independently.
    fadeLight();
}