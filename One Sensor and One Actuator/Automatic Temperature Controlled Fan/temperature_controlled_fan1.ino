const int tempPin = A0;      // TMP36 output pin
const int motorPin = 9;      // Transistor base connected to D9

void setup()
{
  Serial.begin(9600);
  pinMode(motorPin, OUTPUT);
}

void loop()
{
  int sensorValue = analogRead(tempPin);

  // Convert analog reading to voltage
  float voltage = sensorValue * (5.0 / 1023.0);

  // Convert voltage to temperature (TMP36)
  float temperature = (voltage - 0.5) * 100.0;

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  if (temperature >= 30)
  {
    digitalWrite(motorPin, HIGH);   // Turn fan ON
  }
  else
  {
    digitalWrite(motorPin, LOW);    // Turn fan OFF
  }

  delay(500);
}