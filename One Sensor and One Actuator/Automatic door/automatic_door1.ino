#include <Servo.h>

Servo door;

const int trigPin = 7;
const int echoPin = 6;

long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  door.attach(9);
  door.write(0);   // Door starts closed

  Serial.begin(9600);
}

void loop() {
  // Send ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // Read echo
  duration = pulseIn(echoPin, HIGH);

  // Calculate distance
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Open or close door
  if (distance > 0 && distance <= 20) {
    door.write(90);   // Open door
  } else {
    door.write(0);    // Close door
  }

  delay(200);
}