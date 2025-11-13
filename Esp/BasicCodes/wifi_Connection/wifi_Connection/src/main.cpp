#include <Arduino.h>
#include <WiFi.h>
#include <WiFiMulti.h>

// WiFi credentials - replace with your network details
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

WiFiMulti wifiMulti;

void setup() {
  Serial.begin(9600);
  delay(10);

  // Add WiFi networks (you can add multiple as fallbacks)
  wifiMulti.addAP(ssid, password);
  // wifiMulti.addAP("SECOND_SSID", "SECOND_PASSWORD");

  Serial.println("\nConnecting to WiFi...");

  // Wait for connection
  while (wifiMulti.run() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  // Print connection details
  Serial.println("\nConnected to WiFi");
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.print("Signal Strength (RSSI): ");
  Serial.print(WiFi.RSSI());
  Serial.println(" dBm");
}

void loop() {
  // Check WiFi connection status periodically
  if (wifiMulti.run() != WL_CONNECTED) {
    Serial.println("WiFi connection lost. Reconnecting...");
    delay(1000);
  }
  
  // Your main code here
  delay(1000);
}

///////////////////////// code without wifimulti: /////////////////////////////////
// #include <Arduino.h>
// #include <WiFi.h>

// // WiFi credentials - replace with your network details
// const char* ssid = "YOUR_SSID";
// const char* password = "YOUR_PASSWORD";

// void setup() {
//   Serial.begin(9600);
//   delay(10);

//   Serial.println("\nConnecting to WiFi...");
//   WiFi.begin(ssid, password);

//   // Wait for connection
//   while (WiFi.status() != WL_CONNECTED) {
//     delay(500);
//     Serial.print(".");
//   }

//   // Print connection details
//   Serial.println("\nConnected to WiFi");
//   Serial.print("SSID: ");
//   Serial.println(WiFi.SSID());
//   Serial.print("IP Address: ");
//   Serial.println(WiFi.localIP());
//   Serial.print("Signal Strength (RSSI): ");
//   Serial.print(WiFi.RSSI());
//   Serial.println(" dBm");
// }

// void loop() {
//   // Check WiFi connection status periodically
//   if (WiFi.status() != WL_CONNECTED) {
//     Serial.println("WiFi connection lost. Reconnecting...");
//     WiFi.reconnect();
//     while (WiFi.status() != WL_CONNECTED) {
//       delay(500);
//       Serial.print(".");
//     }
//     Serial.println("\nReconnected to WiFi");
//   }
  
//   // Your main code here
//   delay(1000);
// }