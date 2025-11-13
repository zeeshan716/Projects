//To run the webpage hosted on the esp, enter the ip address on internet

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiMulti.h>
#include <WebServer.h>
#include <EEPROM.h>

// WiFi credentials - replace with your network details
const char* ssid = "Autorobos";
const char* password = "Forwifi728928";
WiFiMulti wifiMulti;

WebServer server(80);
const int ledgreen = 25;
const int ledred = 33;
const int ledblue = 32;

//EEPROM addresses to save LED states
#define EEPROM_SIZE 3 
#define green_address 0
#define red_address 1
#define blue_address 2

void handleRoot(){
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 LED Control</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body {
      font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
      background: linear-gradient(135deg, #1a2a6c, #b21f1f, #fdbb2d);
      margin: 0;
      padding: 20px;
      min-height: 100vh;
      display: flex;
      flex-direction: column;
      align-items: center;
      color: white;
    }
    
    h1 {
      margin: 20px 0;
      text-align: center;
      text-shadow: 2px 2px 4px rgba(0,0,0,0.3);
    }
    
    .control-panel {
      background: rgba(255, 255, 255, 0.15);
      backdrop-filter: blur(10px);
      border-radius: 20px;
      padding: 30px;
      width: 90%;
      max-width: 500px;
      box-shadow: 0 8px 32px 0 rgba(31, 38, 135, 0.37);
      border: 1px solid rgba(255, 255, 255, 0.18);
    }
    
    .led-control {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin: 20px 0;
      padding: 15px;
      background: rgba(255, 255, 255, 0.1);
      border-radius: 12px;
      transition: all 0.3s ease;
    }
    
    .led-control:hover {
      background: rgba(255, 255, 255, 0.2);
    }
    
    .led-name {
      font-size: 1.2rem;
      font-weight: 500;
      display: flex;
      align-items: center;
    }
    
    .led-icon {
      width: 24px;
      height: 24px;
      border-radius: 50%;
      margin-right: 12px;
    }
    
    .switch {
      position: relative;
      display: inline-block;
      width: 60px;
      height: 34px;
    }
    
    .switch input {
      opacity: 0;
      width: 0;
      height: 0;
    }
    
    .slider {
      position: absolute;
      cursor: pointer;
      top: 0;
      left: 0;
      right: 0;
      bottom: 0;
      background-color: #ccc;
      transition: .4s;
      border-radius: 34px;
    }
    
    .slider:before {
      position: absolute;
      content: "";
      height: 26px;
      width: 26px;
      left: 4px;
      bottom: 4px;
      background-color: white;
      transition: .4s;
      border-radius: 50%;
    }
    
    input:checked + .slider {
      background-color: #2ecc71;
    }
    
    input:checked + .slider:before {
      transform: translateX(26px);
    }
    
    .status {
      margin-top: 20px;
      text-align: center;
      font-size: 0.9rem;
      opacity: 0.8;
    }
  </style>
</head>
<body>
  <h1>ESP32 LED Control Panel</h1>
  
  <div class="control-panel">
    <div class="led-control">
      <div class="led-name">
        <div class="led-icon" style="background-color: #2ecc7a;"></div>
        Green LED
      </div>
      <label class="switch">
        <input type="checkbox" id="green-led" onchange="toggleLED('green', this.checked)">
        <span class="slider"></span>
      </label>
    </div>
    
    <div class="led-control">
      <div class="led-name">
        <div class="led-icon" style="background-color: #e74c3c;"></div>
        Red LED
      </div>
      <label class="switch">
        <input type="checkbox" id="red-led" onchange="toggleLED('red', this.checked)">
        <span class="slider"></span>
      </label>
    </div>
    
    <div class="led-control">
      <div class="led-name">
        <div class="led-icon" style="background-color: #3498db;"></div>
        Blue LED
      </div>
      <label class="switch">
        <input type="checkbox" id="blue-led" onchange="toggleLED('blue', this.checked)">
        <span class="slider"></span>
      </label>
    </div>
    
    <div class="status" id="status-message">Ready</div>
  </div>

  <script>
    // Initialize switch states from server
    fetch('/states')
      .then(response => response.json())
      .then(data => {
        document.getElementById('green-led').checked = data.green;
        document.getElementById('red-led').checked = data.red;
        document.getElementById('blue-led').checked = data.blue;
      })
      .catch(err => {
        document.getElementById('status-message').textContent = 'Error loading states';
      });

    function toggleLED(color, state) {
      const endpoint = state ? `/${color}/on` : `/${color}/off`;
      document.getElementById('status-message').textContent = `Sending ${color} ${state ? 'ON' : 'OFF'}...`;
      
      fetch(endpoint)
        .then(response => {
          if (response.ok) {
            document.getElementById('status-message').textContent = `${color} LED turned ${state ? 'ON' : 'OFF'}`;
          } else {
            throw new Error('Request failed');
          }
        })
        .catch(error => {
          document.getElementById('status-message').textContent = `Failed to control ${color} LED`;
          document.getElementById(`${color}-led`).checked = !state; // Revert if failed
        });
    }
  </script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", page);
}

void handleOnBlue(){
  digitalWrite (ledblue, LOW);
  EEPROM.write (blue_address, 1);
  EEPROM.commit();
  server.send (200, "text/plain", "LED turned ON");
}

void handleOffBlue(){
  digitalWrite (ledblue, HIGH);
  EEPROM.write (blue_address, 0);
  EEPROM.commit();
  server.send (200, "text/plain", "LED turned OFF");
}

void handleOnRed(){
  digitalWrite (ledred, LOW);
  EEPROM.write (red_address, 1);
  EEPROM.commit();
  server.send (200, "text/plain", "LED turned ON");
}

void handleOffRed(){
  digitalWrite (ledred, HIGH);
  EEPROM.write (red_address,0);
  EEPROM.commit();
  server.send (200, "text/plain", "LED turned OFF");
}

void handleOnGreen(){
  digitalWrite (ledgreen, LOW);
  EEPROM.write (green_address, 1);
  EEPROM.commit();
  server.send (200, "text/plain", "LED turned ON");
}

void handleOffGreen(){
  digitalWrite (ledgreen, HIGH);
  EEPROM.write (green_address, 0);
  EEPROM.commit();
  server.send (200, "text/plain", "LED turned OFF");
}

void handleGetStates() {
  String json = "{";
  json += "\"green\":" + String(EEPROM.read(green_address)) + ",";
  json += "\"red\":" + String(EEPROM.read(red_address)) + ",";
  json += "\"blue\":" + String(EEPROM.read(blue_address));
  json += "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(9600);
  delay(10);

  EEPROM.begin (EEPROM_SIZE);

  
  //led setup
  pinMode (ledblue, OUTPUT);
  pinMode (ledgreen, OUTPUT);
  pinMode (ledred, OUTPUT);
  
  // Initialize preferences and restore saved states
  digitalWrite(ledgreen, EEPROM.read(green_address) ? LOW : HIGH);
  digitalWrite(ledred, EEPROM.read(red_address) ? LOW : HIGH);
  digitalWrite(ledblue, EEPROM.read(blue_address) ? LOW : HIGH);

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
  
  server.on("/", handleRoot);
  // GREEN
  server.on("/green/on", handleOnGreen);
  server.on("/green/off", handleOffGreen);

  // RED
  server.on("/red/on", handleOnRed);
  server.on("/red/off", handleOffRed);

  // BLUE
  server.on("/blue/on", handleOnBlue);
  server.on("/blue/off", handleOffBlue);  // Not BLue

  // STATE JSON
  server.on("/states", handleGetStates);

    server.begin();
}

void loop() {
  // Check WiFi connection status periodically
  if (wifiMulti.run() != WL_CONNECTED) {
    Serial.println("WiFi connection lost. Reconnecting...");
    delay(1000);
  }
  
  // Your main code here
  server.handleClient();
  // delay(1000);
}