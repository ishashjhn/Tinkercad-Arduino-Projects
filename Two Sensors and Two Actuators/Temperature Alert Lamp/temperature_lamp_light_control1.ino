const int tempPin = A0;
const int ldrPin = A1;

const int ledPin = 7;
const int motorPin = 8;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(motorPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {

  // Read temperature
  int tempValue = analogRead(tempPin);
  float voltage = tempValue * (5.0 / 1023.0);
  float temperature = (voltage - 0.5) * 100;

  // Read light level
  int lightValue = analogRead(ldrPin);

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C  ");

  Serial.print("Light: ");
  Serial.println(lightValue);

  // Turn motor on if temperature is above 30°C
  if (temperature > 30) {
    digitalWrite(motorPin, HIGH);
  } else {
    digitalWrite(motorPin, LOW);
  }

  // Turn LED on if it is dark
  if (lightValue < 500) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }

  delay(500);
}