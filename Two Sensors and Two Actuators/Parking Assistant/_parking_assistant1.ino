#include <Servo.h>

Servo gate;

const int trigPin = 9;
const int echoPin = 10;
const int ldrPin = A1;
const int buzzerPin = 8;
const int servoPin = 6;

long duration;
int distance;
int lightValue;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  gate.attach(servoPin);
  gate.write(0);   // Gate closed

  Serial.begin(9600);
}

void loop() {

  // Read LDR
  lightValue = analogRead(ldrPin);

  // Ultrasonic distance measurement
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    distance = 400;   // No object detected
  } else {
    distance = duration * 0.034 / 2;
  }

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm  ");

  Serial.print("Light: ");
  Serial.println(lightValue);

  // Open gate if vehicle is within 20 cm
  if (distance <= 20) {
    gate.write(90);
  } else {
    gate.write(0);
  }

  // Sound buzzer only if it is dark and vehicle is very close
  if (distance <= 10 && lightValue < 500) {
    digitalWrite(buzzerPin, HIGH);
  } else {
    digitalWrite(buzzerPin, LOW);
  }

  delay(300);
}