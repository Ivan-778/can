#include <Arduino.h>

#include <SoftwareSerial.h>

// Определяем пины для связи с UART CAN-модулем
// Пин 2 Arduino будет RX (подключается к TX модуля)
// Пин 3 Arduino будет TX (подключается к RX модуля)
SoftwareSerial canSerial(2, 3);

void setup() {
  // Запускаем основной Serial для отладки в мониторе порта
  Serial.begin(9600);
  
  // Запускаем Serial для связи с CAN-модулем
  // Стандартная скорость для многих таких модулей - 9600
  canSerial.begin(9600);
  
  Serial.println("Передатчик CAN-сообщений через UART запущен...");
}

void loop() {
  // Формируем команду для отправки. Формат может отличаться для вашего модуля,
  // но этот вид (ID DLC DATA) очень распространен.
  String canID = "123";
  String canDLC = "8"; // Длина данных - 8 байт
  String canData = "1 2 3 4 5 6 7 8";
  
  // Собираем все в одну строку
  String command = canID + " " + canDLC + " " + canData;
  
  // Отправляем команду на CAN-модуль
//  canSerial.println(command);
  canSerial.println(canData);
  
  // Выводим в монитор порта то, что отправили
  Serial.print("Отправлено: ");
  Serial.println(command);
  
  delay(1000); // Ждем 1 секунду
}