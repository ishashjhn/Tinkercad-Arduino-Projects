const int forcePin = A0;
const int gasPin = A1;

const int buzzerPin = 8;

const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

void setup() {

  pinMode(buzzerPin, OUTPUT);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  int forceValue = analogRead(forcePin);
  int gasValue = analogRead(gasPin);

  Serial.print("Force = ");
  Serial.print(forceValue);
  Serial.print("   Gas = ");
  Serial.println(gasValue);

  // Gas detected and emergency button pressed
  if (gasValue > 400 && forceValue > 500) {

    digitalWrite(buzzerPin, HIGH);

    // RGB LED RED
    digitalWrite(redPin, HIGH);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, LOW);

    Serial.println("HAZARD DETECTED");

  } else {

    digitalWrite(buzzerPin, LOW);

    // RGB LED GREEN
    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, HIGH);
    digitalWrite(bluePin, LOW);

    Serial.println("SAFE");

  }

  delay(300);
}