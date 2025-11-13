// #include <Wire.h>
// #include <U8g2lib.h>

// // For a 128x64 I2C SSD1306 OLED:
// U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

// void setup(void) {
//   u8g2.begin();
// }

// void loop(void) {
//   u8g2.clearBuffer();                  
//   u8g2.setFont(u8g2_font_ncenB08_tr);  
//   u8g2.drawStr(0,10,"Hello ESP32");    
//   u8g2.drawStr(0,30,"U8g2 OLED Test");
//   u8g2.sendBuffer();                   
//   delay(1000);
// }


#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_ADDR   0x3C
Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(2);
  display.setCursor(20, 20);
  display.println("SriTu Hobby");
  display.display();
}

void loop() {}