#include <Servo.h>

Servo gateServo;

// Pins
const int flexPin = A0;
const int tiltPin = 2;

const int servoPin = 6;

const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

void setup() {

  pinMode(tiltPin, INPUT_PULLUP);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  gateServo.attach(servoPin);
  gateServo.write(0);      // Gate Closed

  Serial.begin(9600);
}

void loop() {

  int flexValue = analogRead(flexPin);
  int tiltValue = digitalRead(tiltPin);

  Serial.print("Flex = ");
  Serial.print(flexValue);
  Serial.print("   Tilt = ");
  Serial.println(tiltValue);

  // Gate opens only when flex is bent and tilt is upright
  if (flexValue < 180 && tiltValue == HIGH) {

    gateServo.write(90);

    // GREEN
    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, HIGH);
    digitalWrite(bluePin, LOW);

  } else {

    gateServo.write(0);

    // RED
    digitalWrite(redPin, HIGH);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, LOW);

  }

  delay(200);
}