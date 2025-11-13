#include <Arduino.h>

const int trigPin = 22;
const int echoPin = 21;

//is some esp32 it is possible that pins 22 and 21 are by default reserved for I2C
//due to which it will not be able to read and write for GPIO (general purpose input output)
//
//Also pins 34,35, 36 (VP), 39(VN) are only INPUT GPIOs, they can't be configured for output in esp32 WROOM 32

void setup() {
  Serial.begin (9600);
  pinMode (trigPin, OUTPUT);
  pinMode (echoPin, INPUT);
  delay (1000);
  Serial.println("Ultrasonic started");
}

void loop() {
  long duration;
  float distance;
  digitalWrite (trigPin, LOW);
  delayMicroseconds (2);
  digitalWrite (trigPin, HIGH);
  delayMicroseconds (10);
  digitalWrite (trigPin, LOW);

  duration = pulseIn (echoPin, HIGH);
  distance = duration * (0.034 / 2); // 0.034 is the speed of sound in cms,and
  // it is divided by 2 since the sound traveled to the location and then came back
  // making the calculation double if not  divided by 2

  Serial.print("Distance: ");
  Serial.print (distance);
  Serial.println (" cm");
}

//////////////// Use the following code if you want to send data to things board
// #include <Arduino.h>
// #include <WiFi.h>
// #include <PubSubClient.h> // For MQTT communication
// #include <ArduinoJson.h>  // For creating JSON payloads

// // Function prototypes (declarations)
// void setupWiFi();
// void reconnect();
// float readDistance();
// void sendDataToThingsBoard(float distance);
// float waterlevel(float distance);

// // Ultrasonic sensor pins
// const int trigPin = 26;
// const int echoPin = 27;

// // WiFi credentials
// const char* ssid = "Autorobos";
// const char* password = "Forwifi728928";

// // ThingsBoard settings
// const char* thingsboardServer = "demo.thingsboard.io"; // e.g., "demo.thingsboard.io"
// const char* token = "EEDoSlVwd7w9dMTn4inM";
// const int port = 1883; // Default MQTT port

// // Variables for timing
// unsigned long lastSend = 0;
// const unsigned long sendInterval = 2000; // Send data every 5 seconds

// WiFiClient wifiClient;
// PubSubClient client(wifiClient);

// void setup() {
//   Serial.begin(9600);
  
//   // Initialize ultrasonic sensor pins
//   pinMode(trigPin, OUTPUT);
//   pinMode(echoPin, INPUT);
  
//   // Connect to WiFi
//   setupWiFi();
  
//   // Initialize MQTT connection
//   client.setServer(thingsboardServer, port);
  
//   delay(1000);
//   Serial.println("Ultrasonic sensor and ThingsBoard setup complete");
// }

// void loop() {
//   // Reconnect if connection lost
//   if (!client.connected()) {
//     reconnect();
//   }
//   client.loop();

//   // Read sensor data
//   float distance = readDistance();
//   Serial.print("distance: ");
//   Serial.println(distance);  // Send data at intervals
//   unsigned long currentTime = millis();
//   if (currentTime - lastSend > sendInterval) {
//     sendDataToThingsBoard(distance);
//     lastSend = currentTime;
//   }
// }

// void setupWiFi() {
//   Serial.println();
//   Serial.print("Connecting to ");
//   Serial.println(ssid);

//   WiFi.begin(ssid, password);

//   while (WiFi.status() != WL_CONNECTED) {
//     delay(500);
//     Serial.print(".");
//   }

//   Serial.println("");
//   Serial.println("WiFi connected");
//   Serial.println("IP address: ");
//   Serial.println(WiFi.localIP());
// }

// void reconnect() {
//   // Loop until we're reconnected
//   while (!client.connected()) {
//     Serial.print("Attempting MQTT connection...");
    
//     // Attempt to connect
//     if (client.connect("ESP32Client", token, NULL)) {
//       Serial.println("connected");
//     } else {
//       Serial.print("failed, rc=");
//       Serial.print(client.state());
//       Serial.println(" try again in 5 seconds");
//       delay(5000);
//     }
//   }
// }

// float readDistance() {
//   long duration;
//   digitalWrite(trigPin, LOW);
//   delayMicroseconds(2);
//   digitalWrite(trigPin, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(trigPin, LOW);

//   duration = pulseIn(echoPin, HIGH);
  
//   return duration * (0.034 / 2); // Return distance in cm
// }

// void sendDataToThingsBoard(float distance) {
//   // Create a JSON payload
//   StaticJsonDocument<200> jsonBuffer;
//   JsonObject data = jsonBuffer.to<JsonObject>();
  
//   data["distance"] = distance;
//   data["Water_level"] = waterlevel(distance);
  
//   // Serialize JSON to string
//   char payload[200];
//   serializeJson(data, payload);
  
//   // Send to ThingsBoard
//   client.publish("v1/devices/me/telemetry", payload);
  
//   Serial.print("Sent: ");
//   Serial.println(payload);
// } 

// float waterlevel (float distance){
//   const float totaldepth = 0.765;
//   float wpercent = ((totaldepth-distance)/totaldepth)*100;
//   return wpercent; //percentage of water in container
// }
