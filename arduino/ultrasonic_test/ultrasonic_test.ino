const int trigPin = 9; // created named variable for pin 9
const int echoPin = 10; // created named variable for pin 10

void setup() {
  Serial.begin(9600); 
  pinMode(trigPin, OUTPUT); // TRIG sends a signal
  pinMode(echoPin, INPUT); // ECHO recieves a signal
}

void loop() {
  // To start a measurement the sensor needs short pulse on its TRIG pin.
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2); // this gives the pin a moment to settle before the pulse
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  // Now I need to measure the response on the ECHO pin.
  unsigned long duration = pulseIn(echoPin, HIGH); // waits for echoPin to become high, measures how long it stays high, returns that time in micros which is stored as 'duration'

  float distance = (duration * (0.0343)) / 2 ; // distance = speed times time (since its an "echo"; divide by two to get the one way distance)

  if (duration == 0)
  {
    Serial.println("No echo!");
  }

  else
  {
  Serial.print("Distance = ");
  Serial.print(distance);
  Serial.println(" cm"); // sends the distance to the computer so i can see it in the serial monitor
  }

  delay(500);

}
