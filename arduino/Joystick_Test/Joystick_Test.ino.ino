// Joystick Test
// Purpose: Read the horizontal position, vertical position
// and button state of the joystick.

const int PIN_X = A1; // Horizontal movement
const int PIN_Y = A2; // Vertical movement
const int PIN_SW = 2; // Joystick push button


void setup() {

    //allows the Arduino to send data to the computer.
    Serial.begin(9600);

    // Configure the button as a digital input.
    // INPUT_PULLUP uses the Arduino's internal resistor.
    pinMode(PIN_SW, INPUT_PULLUP);
}

void loop() {

    // Read the horizontal position of the joystick.
    // analogRead() returns a value between 0 and 1023.
    int xValue = analogRead(PIN_X);

    // Read the vertical position of the joystick.
    // The centre position is approximately 512.
    int yValue = analogRead(PIN_Y);

    // Read whether the joystick button is pressed.
    // 0 = pressed, 1 = released.
    int buttonState = digitalRead(PIN_SW);

    // Display the horizontal position in the Serial Monitor.
    Serial.print("X: ");
    Serial.print(xValue);

    // Display the vertical position on the same line.
    Serial.print(" | Y: ");
    Serial.print(yValue);

    // Display the button state.
    // println() starts a new line after printing the value.
    Serial.print(" | Button: ");
    Serial.println(buttonState);

    delay(200);
}