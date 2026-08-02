const int gasPin = A0;
const int buzzerPin = 8;

void setup()
{
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);
}

void loop()
{
  int gasValue = analogRead(gasPin);

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  if (gasValue > 200)   // Threshold
  {
    digitalWrite(buzzerPin, HIGH);
  }
  else
  {
    digitalWrite(buzzerPin, LOW);
  }

  delay(500);
}