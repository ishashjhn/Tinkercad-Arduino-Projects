int temt6000Pin = A0;
float light;
int light_value;
void setup()
{
  Serial.begin(112500);
  pinMode(temt6000Pin, INPUT);
  pinMode(13, OUTPUT);
}

void loop()
{
  int light_value=analogRead(temt6000Pin);
  light = light_value * 0.0976;
  Serial.println(light);
  delay(100);
  if(light_value>30){
  	digitalWrite(13, HIGH);
  }
  else {digitalWrite(13, LOW);}
}