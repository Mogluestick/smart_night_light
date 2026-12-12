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

// Brightness chosen by the user
int selectedBrightness = 40;

// Chosen colour
int selectedColor = 0;

// Check if the joystick is ready to change colour
bool joystickReady = true;

// Keep the light on when nobody is nearby
bool keepLightOn = false;

// Remember the last button state
int previousButtonState = HIGH;

// Timing for fading
unsigned long previousFadeTime = 0;
int fadeInterval = 20;

// Timing for sensor readings.
unsigned long previousSensorTime = 0;
int sensorInterval = 200;

// Store incoming commands
String command = "";

// Ignore commands that are too long
bool commandTooLong = false;


void setup() {

    Serial.begin(19200);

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

        // Warm orange
        if (selectedColor == 0) {
            int greenBrightness = currentBrightness * 12 / 40;
            setColor(currentBrightness, greenBrightness, 0);
        }

        // Red
        else if (selectedColor == 1) {
            setColor(currentBrightness, 0, 0);
        }

        // Blue
        else if (selectedColor == 2) {
            setColor(0, 0, currentBrightness);
        }

        // White
        else if (selectedColor == 3) {
            setColor(currentBrightness, currentBrightness, currentBrightness);
        }
    }
}

// Check if the text only contains numbers
bool isValidNumber(String text) {

    // Check the length
    if (text.length() == 0 || text.length() > 4) {
        return false;
    }

    // Check each character
    for (int i = 0; i < text.length(); i++) {

        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }

    return true;
}

// Read commands from Node-RED
void receiveCommands() {

    while (Serial.available() > 0) {

        char received = Serial.read();

        // Check if the command is complete
        if (received == '\n') {

            // Get the number after the command letter
            String number = command.substring(2);

            // Check if the command is valid
            if (commandTooLong == false && isValidNumber(number)) {

                int value = number.toInt();

                // Change brightness
                if (command.startsWith("B:") &&
                    value >= 0 && value <= 255) {

                    selectedBrightness = value;
                }

                // Change colour
                else if (command.startsWith("C:") &&
                         value >= 0 && value <= 3) {

                    selectedColor = value;
                }

                // Change darkness threshold
                else if (command.startsWith("T:") &&
                         value >= 0 && value <= 1023) {

                    darknessThreshold = value;
                }
            }

            // Reset for the next command
            command = "";
            commandTooLong = false;

        } else if (received != '\r') {

            // Limit the command length
            if (command.length() < 6) {
                command += received;
            } else {
                commandTooLong = true;
            }
        }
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

    // Switch Keep Light On when pressed
    if (buttonState == LOW && previousButtonState == HIGH) {
        if (keepLightOn == false) {
            keepLightOn = true;
        } else {
            keepLightOn = false;
        }
    }

    // Remember the last button state
    previousButtonState = buttonState;

    // Increase or decrease brightness
    if (yValue > 800) {
    selectedBrightness += 5;
    } else if (yValue < 300) {
    selectedBrightness -= 5;
    }

    // Keep brightness between 0 and 255
    if (selectedBrightness > 255) {
    selectedBrightness = 255;
    }

    if (selectedBrightness < 0) {
    selectedBrightness = 0;
    }

    // Choose the next or previous colour
    if (xValue > 800 && joystickReady == true) {
        selectedColor--;
        joystickReady = false;
    } else if (xValue < 300 && joystickReady == true) {
        selectedColor++;
        joystickReady = false;
    }

    // Reset when the joystick is centred
    if (xValue >= 300 && xValue <= 800) {
        joystickReady = true;
    }

    // Loop through the colours
    if (selectedColor > 3) {
        selectedColor = 0;
    }

    if (selectedColor < 0) {
        selectedColor = 3;
    }

    // Store whether the night light is on or off
    int lightState = 0;

    // Turn on the light only when:
    // 1. The room is dark
    // 2. The distance reading is valid
    // 3. Someone is within the distance threshold
    // Turn on if dark and someone is nearby or KeepOn is enabled
    // Turn on if dark and someone is nearby
    if (lightValue < darknessThreshold &&
    ((distance >= 2 && distance < distanceThreshold) ||
    keepLightOn == true)) {

        // Turn on the light with the chosen brightness
        targetBrightness = selectedBrightness;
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

    // Light status
    Serial.print(" | LED: ");
    Serial.print(lightState);

    // Brightness chosen using the joystick
    Serial.print(" | Chosen.Brightness: ");
    Serial.print(selectedBrightness);

    // Current LED brightness
    Serial.print(" | Current.Brightness: ");
    Serial.print(currentBrightness);

    // Chosen colour
    Serial.print(" | Colour: ");
    Serial.print(selectedColor);

    // Keep light on setting
    Serial.print(" | KeepOn: ");
    Serial.print(keepLightOn);

    // Current darkness threshold
    Serial.print(" | Threshold: ");
    Serial.print(darknessThreshold);

    // Time of the sensor reading
    Serial.print(" | Time: ");
    Serial.println(previousSensorTime);

    } 
    // End of sensor timing.

    // Read incoming commands
    receiveCommands();

    // Update the LED independently
    fadeLight();
}