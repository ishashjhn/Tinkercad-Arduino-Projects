int tiltPin = 2;
int buzzerPin = 8;

void setup() {
  pinMode(tiltPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int tiltState = digitalRead(tiltPin);

  Serial.print("Tilt State: ");
  Serial.println(tiltState);

  if (tiltState == HIGH) {
    digitalWrite(buzzerPin, HIGH);   // Buzzer ON
  } else {
    digitalWrite(buzzerPin, LOW);    // Buzzer OFF
  }

  delay(100);
}