void setup() {
  Serial.begin(9600);

}

void loop() {
 int lightValue = analogRead(A0); // A0 reads the LDR divider and returns a value from 0 to 1023
 Serial.println(lightValue); //writes the value (how bright it is)

 delay(1000); // runs it again after 1s delay

}
