#include <Arduino.h>
#include <HX711.h>

const int Dout = 18;
const int sck_pin = 4;

HX711 scale;

void setup(){
  Serial.begin (9600);
  Serial.println("Initializing Load Cell...");

  scale.begin (Dout, sck_pin);

  //Calibration
  //for calibration put a known weight on the sensor without calibration (1.f)
  //and note that value (raw reading), and then apply the following formula:
  //      calibration factor = (Raw reading)/(known weight)
  scale.set_scale (1.f);
  scale.tare();
}

void loop(){
  if (scale.is_ready()){
    float weight = scale.get_units(5); //Takes average of 5 readings
    Serial.print ("Weight: ");
    Serial.print (weight, 2); //value till 2 decimal places
    Serial.println (" kg");
  }
  else {
    Serial.println ("HX711 not found.");
  }
  delay (500);
}