#include <Arduino.h>

const int pirPin = 23;
const int ledPin = 2;

void setup() {
  pinMode (pirPin, INPUT);
  pinMode (ledPin, OUTPUT);
  Serial.begin (9600);
  delay (1000);
  Serial.println ("PIR Sensor started");
}

void loop() {
  int motion = digitalRead(pirPin);
  if (motion == HIGH){
    Serial.println ("Motion Detected");
    digitalWrite(ledPin, HIGH);
  }
  else {
    Serial.println ("No Motion detected");
    digitalWrite(ledPin, LOW);
  }
  delay (1000);
}

//Adjust Tx potentiometer for changing delay time, and
//adjust Sx potentiometer for changing the range