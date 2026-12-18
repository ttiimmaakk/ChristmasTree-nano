#include <Arduino.h>
#include <FastLED.h>
#include <IRremote.hpp>

#define PULT_TIPE 2
#define IR_DATA_PIN 3       // Пин для ИК-приемника
#define LEDS_NUMS 27        // Количество светодиодов в ленте
#define LEDS_DATA_PIN 9     // пин для ленты
#define DECODE_RC5          // протокол ИК-пульта, от него зависят номера команд на кнопках


CRGB leds[LEDS_NUMS];       // Массив светодиодов
int leds11[LEDS_NUMS] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26};


byte counter;
int mode = 0;
int setupmod;
int work = 0;
int yark = 255;
int start = 1;
int delay1 = 100;
int ost = LEDS_NUMS;
int ran;
unsigned long lastRun;
unsigned long lastRun1;      // последнее включение диода в режиме runner 
int j = 0;                  // счетчик для лампочек в режиме runner
int prevMode = -1;
int w;


void setup() {
  IrReceiver.begin(IR_DATA_PIN, USE_DEFAULT_FEEDBACK_LED_PIN, ENABLE_LED_FEEDBACK); 

  FastLED.addLeds<WS2812, LEDS_DATA_PIN, GRB>(leds, LEDS_NUMS).setCorrection( TypicalLEDStrip );
  FastLED.setBrightness(yark);
}

void loop() {
  // считывает команды с ИК - пульта и определяем режим
  
    if (IrReceiver.decode()) {
    if (PULT_TIPE == 1){
    if (IrReceiver.decodedIRData.command == 0x15) work = 1; // + 
    if (IrReceiver.decodedIRData.command == 0x7) work = 0; // - 
    
    if (IrReceiver.decodedIRData.command == 0x8) mode = 4; // 4 
    if (IrReceiver.decodedIRData.command == 0x1C) mode = 5; // 5 
    if (IrReceiver.decodedIRData.command == 0x5A) mode = 6; // 6 
    if (IrReceiver.decodedIRData.command == 0x45) mode = 9; // ch- rainbow
    if (IrReceiver.decodedIRData.command == 0x46) mode = 10; // ch runner
    if (IrReceiver.decodedIRData.command == 0x47) {mode = 11; fill_solid(leds, LEDS_NUMS, CRGB::Black);} // ch+ random
    if (IrReceiver.decodedIRData.command == 0x42) delay1 += 10; // 7
    if (IrReceiver.decodedIRData.command == 0x52) delay1 -= 10; // 8
    if (delay1 > 1000) delay1 = 1000; 
    if (delay1 < 0) delay1 = 0; 


     if (IrReceiver.decodedIRData.command == 0x40) { // >>
      yark += 50;
      if (yark > 255) yark = 255;
      FastLED.setBrightness(yark);
      if (IrReceiver.isIdle()) {
        FastLED.show();
      }
    }                                    // ← одна скобка, закрывает 0x40

    if (IrReceiver.decodedIRData.command == 0x44) { // <<
      yark -= 50;
      if (yark < 0) yark = 0;
      FastLED.setBrightness(yark);
      if (IrReceiver.isIdle()) {
        FastLED.show();
      }
    }                                    // ← закрывает 0x44

    IrReceiver.resume();                 // ← ВНУТРИ decode()
  }
    if (PULT_TIPE == 2){
    if (IrReceiver.decodedIRData.command == 0xD) work = 1; // + 
    if (IrReceiver.decodedIRData.command == 0x16) work = 0; // - 
    
    if (IrReceiver.decodedIRData.command == 0x45) mode = 4; // 4 
    if (IrReceiver.decodedIRData.command == 0x46) mode = 5; // 5 
    if (IrReceiver.decodedIRData.command == 0x47) mode = 6; // 6 
    if (IrReceiver.decodedIRData.command == 0x44) mode = 9; // ch- rainbow
    if (IrReceiver.decodedIRData.command == 0x40) mode = 10; // ch runner
    if (IrReceiver.decodedIRData.command == 0x43) {mode = 11; fill_solid(leds, LEDS_NUMS, CRGB::Black);} // ch+ random
    if (IrReceiver.decodedIRData.command == 0x18) delay1 += 10; // 7
    if (IrReceiver.decodedIRData.command == 0x52) delay1 -= 10; // 8
    if (delay1 > 1000) delay1 = 1000; 
    if (delay1 < 0) delay1 = 0; 


     if (IrReceiver.decodedIRData.command == 0x5A) { // >>
      yark += 50;
      if (yark > 255) yark = 255;
      FastLED.setBrightness(yark);
      if (IrReceiver.isIdle()) {
        FastLED.show();
      }
    }                                    // ← одна скобка, закрывает 0x40

    if (IrReceiver.decodedIRData.command == 0x8) { // <<
      yark -= 50;
      if (yark < 0) yark = 0;
      FastLED.setBrightness(yark);
      if (IrReceiver.isIdle()) {
        FastLED.show();
      }
    }                                    // ← закрывает 0x44

    IrReceiver.resume();                 // ← ВНУТРИ decode()
  }
  }                                      // ← закрывает if (decode())

  /*
  Пока FastLED.show() держит прерывания выключенными, приёмник не может зафиксировать фронты ИК-сигнала. 
  Если show() вызывается каждые несколько миллисекунд, а ИК-кадр длится ~67 мс с паузами между импульсами
  ~1–2 мс, то часть импульсов теряется, и decode() не может собрать полный кадр → команда не декодируется.

  Вызывайте show() только при смене режима
  */
  
  if (work == 0){
    FastLED.setBrightness(0);
    start = 1;
    if (IrReceiver.isIdle()) { // только если ИК-приемник свободен
      FastLED.show(); // Отправляем данные на ленту
    }
  }
 
  if (work == 1){
    if (start == 1){
      FastLED.setBrightness(255);
      start = 0;
    }
    if (mode != prevMode) {
      prevMode = mode;
      if (yark > 255) {
        yark = 255;
        FastLED.setBrightness(yark);
        if (IrReceiver.isIdle()) { // только если ИК-приемник свободен
          FastLED.show(); // Отправляем данные на ленту
        }
      }

      if (yark < 0) {
        yark = 0;
        FastLED.setBrightness(yark);
        if (IrReceiver.isIdle()) { // только если ИК-приемник свободен
          FastLED.show(); // Отправляем данные на ленту
        }
      }
      
      if (mode == 4){
        fill_solid(leds, LEDS_NUMS, CRGB::Red); // Заполняем весь массив красным цветом
        // Вызываем show() только если приёмник свободен
        if (IrReceiver.isIdle()) { // только если ИК-приемник свободен
          FastLED.show(); // Отправляем данные на ленту
        }
      }

      if (mode == 5){
        fill_solid(leds, LEDS_NUMS, CRGB::Green); // Заполняем весь массив красным цветом
        if (IrReceiver.isIdle()) { // только если ИК-приемник свободен
          FastLED.show(); // Отправляем данные на ленту
        }
      }

      if (mode == 6){
        fill_solid(leds, LEDS_NUMS, CRGB::Blue); // Заполняем весь массив красным цветом
        if (IrReceiver.isIdle()) { // только если ИК-приемник свободен
          FastLED.show(); // Отправляем данные на ленту
        }
      }    
    }
    if (mode == 9){
      for (int t = 0; t < LEDS_NUMS; t++ ) {
        leds[t] = CHSV(counter + t * 4, 255, 255);  // HSV. Увеличивать HUE (цвет
      }
      if (IrReceiver.isIdle()) { // только если ИК-приемник свободен
          FastLED.show(); // Отправляем данные на ленту
      }
      ++counter;
      delay(delay1);
    }   
  
 // runner 
      if (mode == 10) {
        if (millis() - lastRun >= delay1) {  // шаг каждые 100 мс
          lastRun = millis();
          FastLED.clear();
          leds[j] = CHSV(255, 255, 255);
          if (IrReceiver.isIdle()) { // только если ИК-приемник свободен
            FastLED.show(); // Отправляем данные на ленту
          }
          j++;
          if (j >= LEDS_NUMS) {
            j = 0;  
          }
        }      
      }
      if (mode == 11){
        if (ost > 0){
          
          ran = random(0, ost);
          leds[leds11[ran]] = CRGB::SkyBlue;
          leds11[ran] = leds11[ost-1];
          --ost;
          if (IrReceiver.isIdle()) { // только если ИК-приемник свободен
            FastLED.show(); // Отправляем данные на ленту
          }
          delay(500);
        }
        else{
          delay(3000);
          fill_solid(leds, LEDS_NUMS, CRGB::Black);
          ost = LEDS_NUMS;
          for (int y = 0; y < LEDS_NUMS; y++) leds11[y] = y;
          if (IrReceiver.isIdle()) { // только если ИК-приемник свободен
            FastLED.show(); // Отправляем данные на ленту
          }
        }
      }
  }
}

