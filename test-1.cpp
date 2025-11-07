#include <Arduino.h>

#include <mcp_can.h>
#include <SPI.h>
#include <LiquidCrystal.h>


// the cs pin of the version after v1.1 is default to D9
// v0.9b and v1.0 is default D10
const int SPI_CS_PIN = 10;

MCP_CAN CAN(SPI_CS_PIN);  // определяем вывод CS для spi протокола

LiquidCrystal lcd(8, 7, 6, 5, 4, 3);

unsigned long next_time; //время завершения цикла принудительно
int timeout = 1000; //максимальный период работы цикла

   
void setup()
{
    Serial.begin(115200);

    lcd.begin(16, 2);

    while (CAN_OK != CAN.begin(CAN_500KBPS))              // инициируем подключение по CAN
    {
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Shild no connekt");
        delay(100);
    }
    lcd.clear();
    lcd.setCursor(6,0);
    lcd.print("Shild OK!");
    Serial.print("Shild OK!");
    
}
unsigned char stmp[8] = {0xcc, 0x6e, 0xa5, 0x0c, 0x01, 0x00, 0x00, 0x00};
unsigned long id = 0xffffe;
int y = 1;
void loop()
{
    //отправляем запрос CEMу на получение данных
   CAN.sendMsgBuf(id, 1, 8, stmp);
    
   //lcd.setCursor(0,1);
  // lcd.print(y);
  // Serial.print(y); 
    //объявляем переменные для приёма данных                      
    unsigned char len = 0;
    unsigned char buf[8];
    
    //определяем время следующего принудительного завершения цикла
    next_time = timeout + millis(); 
    int now_time = 0;
    //объявляем переменную для определения ID принимаемого пакета      
    unsigned long canId = 0;  
   
    if(CAN_MSGAVAIL == CAN.checkReceive())            // если есть пакет на входе
    {
       
        while (canId != 0x1200005)       
        {
          CAN.readMsgBuf(&len, buf);    // читаем пакет
          canId = CAN.getCanId();       // запоминаем с каким ID пришёл пакет
          now_time = millis();      //фиксируем текущее время работы цикла
        
         
          //0x01, 0x20, 0x00, 0x05,        0xcf, 0x6e, 0xe5, 0x0c, 0x02, 0x59, 0x00, 0x16       
          if (now_time >= next_time)  break;
               
        } 
      
        if (canId == 0x1200004) 
       {
          
          lcd.clear();
          lcd.setCursor(0,1);
          lcd.print(buf[7],DEC);
          lcd.setCursor(4,1);
          lcd.print("C temp ATF");
       }
        delay(50);
    }
    
}
/*********************************************************************************************************
  END FILE
*********************************************************************************************************/
