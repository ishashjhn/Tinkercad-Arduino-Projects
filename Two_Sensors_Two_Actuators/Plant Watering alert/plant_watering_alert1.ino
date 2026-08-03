const int soilPin = A0;
const int ldrPin = A1;

const int motorPin = 8;
const int buzzerPin = 7;

void setup() {
  pinMode(motorPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  int soilValue = analogRead(soilPin);
  int lightValue = analogRead(ldrPin);

  Serial.print("Soil: ");
  Serial.print(soilValue);

  Serial.print("   Light: ");
  Serial.println(lightValue);

  // Soil is dry (adjust threshold if needed)
  if (soilValue < 500) {

    digitalWrite(motorPin, HIGH);

    // Dark condition
    if (lightValue < 500) {
      digitalWrite(buzzerPin, HIGH);
    }
    else {
      digitalWrite(buzzerPin, LOW);
    }

  }
  else {

    digitalWrite(motorPin, LOW);
    digitalWrite(buzzerPin, LOW);

  }

  delay(500);
}