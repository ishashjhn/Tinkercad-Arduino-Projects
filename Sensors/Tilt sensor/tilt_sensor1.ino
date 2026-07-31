void setup() {
pinMode(2, INPUT_PULLUP);
Serial.begin(9600);
}
void loop() {
  if (digitalRead(2) == LOW) {
Serial.println("Tilt Detected");
} else {
Serial.println("Normal Position");
}
delay(500);
}