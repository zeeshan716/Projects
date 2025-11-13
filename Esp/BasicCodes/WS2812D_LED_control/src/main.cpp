#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define ledpin 16
#define ledCount 8
#define brightness 50

Adafruit_NeoPixel strip(ledCount, ledpin, NEO_GRB + NEO_KHZ800);

// put function declarations here:
int myFunction(int, int);
void onOff(uint32_t);
void stepOnOff(uint32_t);
void randStepOnOff();
void ibNumpadControl(); // in built numpad
bool state[] = {true, true, true, true, true, true, true, true}; //use when using numpad to turn off the leds on second click of same button
void SkipOnOff(int);
void invertedStar(int);

void setup() {
  Serial.begin(9600);
  strip.begin();
  strip.show();
  strip.setBrightness (brightness); //set brightness (0-255)
  randomSeed(analogRead(0));
  //Serial.println ("press any key from 0 - 8 from numpad"); //use when using numpad to control leds
}

void loop() {
  //simple on and off
  //onOff(strip.Color(255,0,0));

  /////////////////patterns//////////////////
  //one by one on off
  //stepOnOff(strip.Color(255,0,0));

  //random color one by one on off
  //randStepOnOff();

  //using numpad to control which led to on or off
  //ibNumpadControl();
  
  //turning on and off the leds by skipping any specific number of leds 
  //SkipOnOff(1); //number of skipped leds can be changed by changing the argument

  //inverted star pattern -> one light turn off from both sides
  invertedStar(9);

  //Rainbow cycle along whole strip 
  // rainbow(20);

  //theater chase animation
  // theaterChase (strip.Color (127, 127, 127),50); // white chase

}

// put function definitions here:
// void rainbow(int wait) {
//   for (long)
// }

void onOff(uint32_t color){
  strip.fill (color);
  strip.show();
  delay (2000);
  strip.fill (strip.Color(0,0,0));
  strip.show();
  delay (1000);
}
void stepOnOff (uint32_t color){
  for(int i = 0; i<ledCount; i++){
    strip.setPixelColor(i, color);
    strip.show();
    delay(300);
  }
  for(int i = ledCount; i >= 0; i--){
    strip.setPixelColor(i,strip.Color(0,0,0));
    strip.show();
    delay(300);
  }
}
void randStepOnOff (){
  for(int i = 0; i<ledCount; i++){
    strip.setPixelColor(i, strip.Color(random(0,255),random(0,255),random(0,255)));
    strip.show();
    delay(300);
  }
  for(int i = ledCount; i >= 0; i--){
    strip.setPixelColor(i,strip.Color(0,0,0));
    strip.show();
    delay(300);
  }
}
void ibNumpadControl (){
  if (Serial.available() > 0){
    char key = Serial.read();

    if (key >= '1' && key <= '8'){
      int num = (key - '0') - 1;
      Serial.print("key pressed: ");
      Serial.println (num + 1);
      if (state[num]){
        strip.setPixelColor(num, strip.Color(random(0,255),random(0,255),random(0,255)));
        strip.show();
        state[num] = false;
      }
      else{
        strip.setPixelColor(num, strip.Color(0,0,0));
        strip.show();
        state[num] = true;
      }
    }
    else{
      Serial.println("input out of bound");
    }
  }
}
void SkipOnOff (int num){
  num++;
  for(int i = 0; i<ledCount; i += num){
    strip.setPixelColor(i, strip.Color(random(0,255),random(0,255),random(0,255)));
    strip.show();
    delay(300);
  }
  for(int i = ledCount; i >= 0; i-= num){
    strip.setPixelColor(i,strip.Color(0,0,0));
    strip.show();
    delay(300);
  }
}
void invertedStar(int Tleds){
  Adafruit_NeoPixel tempstrip(Tleds, ledpin, NEO_GRB + NEO_KHZ800);
  tempstrip.fill(strip.Color(random(0,255),random(0,255),random(0,255)));
  tempstrip.show();
  delay (1000);
  for (int i = 0,j = Tleds - 1; i < j; i++,j--){
    tempstrip.setPixelColor(i,tempstrip.Color(0,0,0));
    tempstrip.setPixelColor(j,tempstrip.Color(0,0,0));
    tempstrip.show();
    delay(1000);
  }
}

