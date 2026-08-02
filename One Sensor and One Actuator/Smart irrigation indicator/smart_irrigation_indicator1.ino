#include <Servo.h>

Servo valve;

int soilPin = A0;
int soilValue = 0;

void setup() {
  valve.attach(9);
  valve.write(0);        // Valve initially closed
  Serial.begin(9600);
}

void loop() {
  soilValue = analogRead(soilPin);

  Serial.print("Soil Moisture Value: ");
  Serial.println(soilValue);

  // Dry soil
  if (soilValue < 500) {
    valve.write(90);     // Open valve
  }
  // Wet soil
  else {
    valve.write(0);      // Close valve
  }

  delay(200);
}
