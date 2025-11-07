#include <Arduino.h>
#include <SoftwareSerial.h>

SoftwareSerial canSerial(2, 3);

void setup() {
  Serial.begin(9600);
  canSerial.begin(9600);
  Serial.println("UART CAN sender example");
}

void loop() {
  canSerial.println("1 2 3 4 5 6 7 8");
  Serial.println("Sent CAN data");
  delay(1000);
}
