#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// SCL -> GPIO 22
// SDA -> GPIO 21

// Use Bitmap for drawing
//https://javl.github.io/image2cpp/ -> use this link to get byte code etc for the provided pic

const unsigned char smiley_face [] PROGMEM = {
  0b00111100,
  0b01000010,
  0b10100101,
  0b10000001,
  0b10100101,
  0b10011001,
  0b01000010,
  0b00111100
};

//Making Pages for multiple texts and views:
void page1();
void page2();
void page3();

int counter = 1;
// U8G2 Constructor for 128x64 I2C OLED (Most Common I2C Displays)
U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

void setup() {
  //Serial.begin(9600); // use if necessary of want to

  display.begin(); // Initialize the display
  //display.setFont(u8g2_font_ncenB08_tr); // Set font, ncen is the font name, B for bold, 08 for font size, and tr for transparency (no background fill)
  // page1();
  // delay(2000);
  // page2();
  // delay(2000);
  page3();
}

void loop() {
  // // use if necessary or if you want to
  // if (counter <= 2){
  //   if (counter == 1){
  //     page1();
  //     delay (2500);
  //     counter++;
  //   }
  //   if (counter == 2){
  //     page2();
  //     delay (2500);
  //     counter++;
  //   }
  // }
}

void page1 (){
  display.clearBuffer(); //clears internal buffer, cleaning the RAM hence the OLED screen
  display.setFont(u8g2_font_ncenB18_tr); // Set font, change the number after B to change font size
  display.drawStr(16, 48, "HELLO!");
  display.sendBuffer(); // Send buffer to screen (like display.display())
}
void page2 (){
  display.clearBuffer(); //clears internal buffer, cleaning the RAM hence the OLED screen
  display.setFont(u8g2_font_ncenB08_tr); // Set font, ncen is the font name, B for bold, 08 for font size, and tr for transparency (no background fill)
  display.drawStr(5, 40, "How are you");
  display.sendBuffer();
}

void page3(){
  display.clearBuffer(); //clears internal buffer, cleaning the RAM hence the OLED screen
  display.drawXBMP(2, 20, 8, 8, smiley_face); // (x, y, width, height, data)
  display.sendBuffer();
}