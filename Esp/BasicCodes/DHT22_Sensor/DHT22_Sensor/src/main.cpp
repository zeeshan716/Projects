#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht (DHTPIN, DHTTYPE);

void setup() {
  Serial.begin (9600);
  Serial.println (F("🌡️ DHT22 Sensor starting"));

  dht.begin();
}

void loop() {
  delay (2000);

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  //float temperatureF = dht.readTemperature (true;) //For fahrenheit temp.

  //Checking for failed readings
  if (isnan (humidity) || isnan (temperature)){
    Serial.println (F("❌ Failed to read from DHT sensor!"));
    return;
  }

  Serial.print(F("💧 Humidity: "));
  Serial.print(humidity);
  Serial.print(F("%  🌡️ Temperature: "));
  Serial.print(temperature);
  Serial.println(F("°C"));
}