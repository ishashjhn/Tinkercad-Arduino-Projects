#include <Servo.h>

Servo ventServo;

const int tempPin = A0;
const int soilPin = A1;

const int servoPin = 6;

const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

void setup() {

  ventServo.attach(servoPin);
  ventServo.write(0);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  // Read temperature
  int tempReading = analogRead(tempPin);

  float voltage = tempReading * (5.0 / 1023.0);
  float temperature = (voltage - 0.5) * 100.0;

  // Read soil moisture
  int soilValue = analogRead(soilPin);

  Serial.print("Temperature = ");
  Serial.print(temperature);
  Serial.print(" C   Soil = ");
  Serial.println(soilValue);

  // High temperature and dry soil
  if (temperature > 30 && soilValue < 500) {

    ventServo.write(90);

    // RED
    digitalWrite(redPin, HIGH);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, LOW);

    Serial.println("VENT OPEN");

  }
  else {

    ventServo.write(0);

    // GREEN
    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, HIGH);
    digitalWrite(bluePin, LOW);

    Serial.println("VENT CLOSED");

  }

  delay(500);
}