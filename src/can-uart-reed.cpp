#include <Arduino.h>

#include <SoftwareSerial.h>

// Определяем пины для связи с UART CAN-модулем
// Пин 2 Arduino будет RX (подключается к TX модуля)
// Пин 3 Arduino будет TX (подключается к RX модуля)
SoftwareSerial canSerial(2, 3);

void setup() {
  // Запускаем основной Serial для вывода полученных данных
  Serial.begin(9600);
  
  // Запускаем Serial для связи с CAN-модулем
  canSerial.begin(9600);
  
  Serial.println("Приемник CAN-сообщений через UART запущен...");
  Serial.println("Ожидание данных...");
}

void loop() {
  // Если от CAN-модуля пришли какие-либо данные
  if (canSerial.available()) {
    // Читаем всю строку до символа новой строки
    String receivedMessage = canSerial.readStringUntil('\n');
    
    // Выводим полученное сообщение в монитор порта
    Serial.print("Получено: ");
    Serial.println(receivedMessage);
  }
}