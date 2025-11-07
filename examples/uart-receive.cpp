#include <Arduino.h>
#include <SoftwareSerial.h>

SoftwareSerial canSerial(2, 3);

void setup() {
  Serial.begin(9600);
  canSerial.begin(9600);
  Serial.println("UART CAN receiver example");
}

void loop() {
  if (canSerial.available()) {
    String s = canSerial.readStringUntil('\n');
    Serial.print("Received: ");
    Serial.println(s);
  }
}
