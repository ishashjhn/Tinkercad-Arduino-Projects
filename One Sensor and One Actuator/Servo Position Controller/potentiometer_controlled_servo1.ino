#include <Servo.h>

Servo myServo;

int potPin = A0;
int potValue = 0;
int angle = 0;

void setup() {
  myServo.attach(9);
  Serial.begin(9600);
}

void loop() {
  potValue = analogRead(potPin);      // Read potentiometer (0–1023)

  angle = map(potValue, 0, 1023, 0, 180); // Convert to 0–180°

  myServo.write(angle);               // Move servo

  Serial.print("Potentiometer: ");
  Serial.print(potValue);
  Serial.print("  Servo Angle: ");
  Serial.println(angle);

  delay(15);
}