#include <Arduino.h>

const int irSensorPin = 34;
const int ledPin = 2;

void setup() {
  pinMode(irSensorPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);
  delay (1000);
  Serial.println("IR sensor test started");

}

void loop() {
  int irState = digitalRead(irSensorPin);

  if (irState == LOW){
    //Low means detected object
    digitalWrite(ledPin, HIGH);
    Serial.println("Object detected");
  }
  else{
    //High means object not detected
    digitalWrite(ledPin, LOW);
    Serial.println("No object detected");
  }
  delay (500);
}
