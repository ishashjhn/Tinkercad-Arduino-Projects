const int flexPin = A0;
const int tiltPin = 2;

const int buzzerPin = 8;
const int motorPin = 6;

void setup() {

  pinMode(tiltPin, INPUT_PULLUP);

  pinMode(buzzerPin, OUTPUT);
  pinMode(motorPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  int flexValue = analogRead(flexPin);
  int tiltValue = digitalRead(tiltPin);

  Serial.print("Flex = ");
  Serial.print(flexValue);
  Serial.print("   Tilt = ");
  Serial.println(tiltValue);

  // Bag opened (flex bent) and lifted (tilt triggered)
  if (flexValue < 180 && tiltValue == LOW) {

    digitalWrite(buzzerPin, HIGH);
    digitalWrite(motorPin, HIGH);

    Serial.println("ANTI-THEFT ALARM ON");

  }
  else {

    digitalWrite(buzzerPin, LOW);
    digitalWrite(motorPin, LOW);

    Serial.println("SYSTEM SAFE");

  }

  delay(300);
}