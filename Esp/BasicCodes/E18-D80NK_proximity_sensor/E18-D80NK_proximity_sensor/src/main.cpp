// 5V
// Brown -> VCC
// Blue -> gnd
// Black -> GPIO
#include <Arduino.h>

const int sensorPin = 14;
const int ledPin = 2;

void setup() {
  pinMode (sensorPin, INPUT);
  pinMode (ledPin, OUTPUT);
  Serial.begin (9600);
}

void loop() {
  int sensorState = digitalRead(sensorPin);

  if (sensorState == LOW){ // Object detected (low = activate) //Normally these sensors are like this, but sometimes they work inversely
    Serial.println ("Object detected");
    digitalWrite (ledPin, HIGH);
  }
  else {
    Serial.println ("No object");
    digitalWrite (ledPin, LOW);
  }
  delay (100); //delay for stability
}