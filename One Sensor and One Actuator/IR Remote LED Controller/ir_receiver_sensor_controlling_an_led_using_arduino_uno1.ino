#include <IRremote.hpp>

const int RECV_PIN = 10;
const int LED_PIN = 13;

void setup() {
  Serial.begin(9600);

  IrReceiver.begin(RECV_PIN, ENABLE_LED_FEEDBACK);

  pinMode(LED_PIN, OUTPUT);

  Serial.println("IR Receiver Ready");
}

void loop() {

  if (IrReceiver.decode()) {

    unsigned long code = IrReceiver.decodedIRData.decodedRawData;

    Serial.print("Received Code: ");
    Serial.println(code);

    // Replace this value with the code from your remote
    if (code == 4194680576) {
      digitalWrite(LED_PIN, !digitalRead(LED_PIN)); // Toggle LED
    }

    IrReceiver.resume();
  }
}