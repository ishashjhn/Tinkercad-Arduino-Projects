const int forcePin = A0;
const int tiltPin = 2;

const int motorPin = 6;

const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

void setup() {

  pinMode(tiltPin, INPUT_PULLUP);

  pinMode(motorPin, OUTPUT);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  int forceValue = analogRead(forcePin);
  int tiltValue = digitalRead(tiltPin);

  Serial.print("Force = ");
  Serial.print(forceValue);
  Serial.print("   Tilt = ");
  Serial.println(tiltValue);

  // Package is being pressed and tilted
  if (forceValue > 500 && tiltValue == LOW) {

    digitalWrite(motorPin, HIGH);

    // RGB LED = RED
    digitalWrite(redPin, HIGH);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, LOW);

    Serial.println("VIBRATION MOTOR ON");

  } else {

    digitalWrite(motorPin, LOW);

    // RGB LED = GREEN
    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, HIGH);
    digitalWrite(bluePin, LOW);

    Serial.println("VIBRATION MOTOR OFF");

  }

  delay(300);
}