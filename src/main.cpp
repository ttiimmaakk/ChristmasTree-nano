#include <Arduino.h>
#include <FastLED.h>
#include <IRremote.hpp>


#define IR_DATA_PIN 9       // Пин для ИК-приемника
#define LEDS_NUMS 27        // Количество светодиодов в ленте
#define LEDS_DATA_PIN 3     // пин для ленты
#define DECODE_RC5          // протокол ИК-пульта, от него зависят номера команд на кнопках


CRGB leds[LEDS_NUMS];       // Массив светодиодов

byte counter;
int mode = 0;
int setupmod;
int work = 0;
int yark = 255;
int start = 1;

unsigned long lastRun;      // последнее включение диода в режиме runner 
int j = 0;                  // счетчик для лампочек в режиме runner
int prevMode = -1;



void setup() {

  IrReceiver.begin(IR_DATA_PIN, USE_DEFAULT_FEEDBACK_LED_PIN, ENABLE_LED_FEEDBACK); 

  FastLED.addLeds<WS2812, LEDS_DATA_PIN, GRB>(leds, LEDS_NUMS).setCorrection( TypicalLEDStrip );
  FastLED.setBrightness(yark);
}

void loop() {
  // считывает команды с ИК - пульта и определяем режим
  
    if (IrReceiver.decode()) {
    
    if (IrReceiver.decodedIRData.command == 0x15) work = 1; // + 
    if (IrReceiver.decodedIRData.command == 0x7) work = 0; // - 
    
    if (IrReceiver.decodedIRData.command == 0x8) mode = 4; // 4 
    if (IrReceiver.decodedIRData.command == 0x1C) mode = 5; // 5 
    if (IrReceiver.decodedIRData.command == 0x5A) mode = 6; // 6 
    if (IrReceiver.decodedIRData.command == 0x45) mode = 9; // ch- rainbow
    if (IrReceiver.decodedIRData.command == 0x46) mode = 10; // ch runner
    if (IrReceiver.decodedIRData.command == 0x47) mode = 11; // ch+ random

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
    
      if (mode == 9){
        for (int t = 0; t < LEDS_NUMS; t++ ) {
            leds[t] = CHSV(counter + t * 4, 255, 255);  // HSV. Увеличивать HUE (цвет
        }
        if (IrReceiver.isIdle()) { // только если ИК-приемник свободен
          FastLED.show(); // Отправляем данные на ленту
        }
      }    
    }
  
 // runner 
    if (mode == 10) {
        if (millis() - lastRun >= 100) {  // шаг каждые 100 мс
          lastRun = millis();
          FastLED.clear();
          leds[j] = CHSV(255, 255 , 255);
          if (IrReceiver.isIdle()) { // только если ИК-приемник свободен
            FastLED.show(); // Отправляем данные на ленту
          }
          j++;
          if (j >= LEDS_NUMS) {
            j = 0;  
          }
        }      
      }
  }
}

