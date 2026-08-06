#include <Servo.h>

Servo gateServo;

const int ldrPin = A0;
const int pirPin = 2;
const int ledPin = 8;
const int servoPin = 9;

int ldrValue;
int pirValue;

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);

  gateServo.attach(servoPin);
  gateServo.write(0);

  Serial.begin(9600);
}

void loop() {

  ldrValue = analogRead(ldrPin);
  pirValue = digitalRead(pirPin);

  Serial.print("LDR = ");
  Serial.print(ldrValue);
  Serial.print("   PIR = ");
  Serial.println(pirValue);

  // Night condition
  if (ldrValue < 500) {

    digitalWrite(ledPin, HIGH);

    // Motion detected
    if (pirValue == HIGH) {
      gateServo.write(90);
    } else {
      gateServo.write(0);
    }

  } else {

    digitalWrite(ledPin, LOW);
    gateServo.write(0);

  }

  delay(200);
}