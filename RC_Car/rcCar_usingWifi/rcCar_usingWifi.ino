/*
  ESP8266 Remote Control Car (Wi-Fi, Web Server)
  - ESP8266 acts as Wi-Fi Access Point
  - Hosts a simple webpage with control buttons
  - Commands via HTTP requests
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// --- WiFi Config ---
const char* ssid = "ESP8266-Car";       // WiFi name (SSID)
const char* password = "car123456";     // WiFi password (min 8 chars)

// Create web server on port 80
ESP8266WebServer server(80);

#define IN1 4  // D2
#define IN2 5  // D1
#define IN3 12 // D6
#define IN4 13 // D7

// --- Motor Control Functions ---
void stopMotors() {
  digitalWrite(IN1, LOW); 
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); 
  digitalWrite(IN4, LOW);
}
void forward() {
  digitalWrite(IN1, HIGH); 
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); 
  digitalWrite(IN4, LOW);
}
void backward() {
  digitalWrite(IN1, LOW); 
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); 
  digitalWrite(IN4, HIGH);
}
void left() {
  digitalWrite(IN1, LOW); 
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); 
  digitalWrite(IN4, LOW);
}
void right() {
  digitalWrite(IN1, HIGH); 
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); 
  digitalWrite(IN4, HIGH);
}

// --- Web Page Content ---
String htmlPage() {
  String page = "<html><head><title>ESP8266 Car</title></head><body style='text-align:center;'>";
  page += "<h1>🚗 ESP8266 Car Control</h1>";
  page += "<a href=\"/F\"><button style='font-size:30px;'>Forward</button></a><br><br>";
  page += "<a href=\"/L\"><button style='font-size:30px;'>Left</button></a>";
  page += "<a href=\"/S\"><button style='font-size:30px;'>Stop</button></a>";
  page += "<a href=\"/R\"><button style='font-size:30px;'>Right</button></a><br><br>";
  page += "<a href=\"/B\"><button style='font-size:30px;'>Backward</button></a>";
  page += "</body></html>";
  return page;
}

// --- Setup ---
void setup() {
  Serial.begin(115200);

  // Motor pins setup
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopMotors();

  // Start Wi-Fi Access Point
  WiFi.softAP(ssid, password);
  Serial.println("WiFi Access Point Started");
  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());   // usually 192.168.4.1

  // Define routes
  server.on("/", []() {
    server.send(200, "text/html", htmlPage());
  });

  server.on("/F", []() {
    forward(); server.send(200, "text/html", htmlPage());
  });
  server.on("/B", []() {
    backward(); server.send(200, "text/html", htmlPage());
  });
  server.on("/L", []() {
    left(); server.send(200, "text/html", htmlPage());
  });
  server.on("/R", []() {
    right(); server.send(200, "text/html", htmlPage());
  });
  server.on("/S", []() {
    stopMotors(); server.send(200, "text/html", htmlPage());
  });

  // Start server
  server.begin();
  Serial.println("Web Server started");
}

void loop() {
  server.handleClient();
}
