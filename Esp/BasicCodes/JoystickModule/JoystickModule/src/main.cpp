//3.3 to 5V
#include <Arduino.h>

//Defining pins
const int VRx = 34; // Analog pin for X-axis (ESP32 GPIO, use A0 on Arduino)
const int VRy = 35; // Analog pin for Y-axis (ESP32 GPIO, use A1 on Arduino)
const int SW = 32; // Digital pin for button press (LOW when pressed)
const int ledPin = 2;

//variables
int xValue = 0;
int yValue = 0;
int buttonState = 1; // HIGH = not pressed, LOW = pressed

void setup() {
  Serial.begin (9600);
  pinMode(SW, INPUT_PULLUP);  //joystick button usually active LOW
  pinMode (ledPin, OUTPUT);
}

void loop() {
  xValue = analogRead (VRx);  // Read X-axis value (0–4095 on ESP32, 0–1023 on Arduino)
  yValue = analogRead (VRy);  // Read Y-axis value
  buttonState = digitalRead (SW);

  //Printing values to serial monitor for check
  Serial.print ("X: ");
  Serial.print (xValue);
  Serial.print (" | Y: ");
  Serial.print (yValue);
  Serial.print (" | Button: ");
  Serial.println (buttonState == LOW? "Pressed" : "Released");
  
  if (buttonState == 0){
    digitalWrite(ledPin, HIGH);
  }
  else{
    digitalWrite(ledPin, LOW);
  }

  //delay (500); // Delay for readability
}
