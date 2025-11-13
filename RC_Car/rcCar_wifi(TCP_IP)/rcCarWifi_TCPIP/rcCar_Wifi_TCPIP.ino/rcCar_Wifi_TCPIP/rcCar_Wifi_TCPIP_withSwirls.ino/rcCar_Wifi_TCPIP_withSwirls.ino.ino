#include <ESP8266WiFi.h>

// --- WiFi Config ---
const char* ssid = "ESP8266-Car";
const char* password = "car123456";

WiFiServer server(3333);   // TCP server on port 3333

// --- Motor Pins ---
#define IN1 4    //D2
#define IN2 5    //D1
#define IN3 12   //D6
#define IN4 13   //D7
#define ledr 14  //D5
#define ledl 16  //D0

int speedValue = 200;  // default PWM value (0-255)
String lastFunc = "stopmotors";

// --- Motor Control Functions ---
void stopMotors() {
  lastFunc = "stopmotors";
  analogWrite(IN1, 0); analogWrite(IN2, 0);
  analogWrite(IN3, 0); analogWrite(IN4, 0);
  digitalWrite (ledr, LOW);
  digitalWrite (ledl, LOW);
}

void backward(int speedValue) {
  lastFunc = "forward";
  analogWrite(IN1, speedValue); 
  analogWrite(IN2, 0);
  // analogWrite(IN3, speedValue); 
  // analogWrite(IN4, 0);
  digitalWrite (ledr, HIGH);
  digitalWrite (ledl, HIGH);
}

void forward(int speedValue) {
  lastFunc = "backward";
  analogWrite(IN1, 0); 
  analogWrite(IN2, speedValue);
  // analogWrite(IN3, 0); 
  // analogWrite(IN4, speedValue);
  // digitalWrite (ledr, HIGH);
  // digitalWrite (ledl, HIGH);
}

void left(int speedValue) {
  lastFunc = "left";
  if (lastFunc == "forward"){
    analogWrite(IN1, 0); 
    analogWrite(IN2, speedValue); //left side tires
  }
  else{
    analogWrite(IN1, 0); 
    analogWrite(IN2, speedValue);
    analogWrite(IN3, speedValue); 
    analogWrite(IN4, 0);
  }
}

void right(int speedValue) {
  lastFunc = "right";
  if (lastFunc == "forward"){
    analogWrite(IN3, 0); 
    analogWrite(IN4, speedValue);  
  }
  else{
    analogWrite(IN1, 0); 
    analogWrite(IN2, speedValue);
    analogWrite(IN3, 0); 
    analogWrite(IN4, speedValue);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  stopMotors();
  pinMode (ledr, OUTPUT);
  pinMode (ledl, OUTPUT);

  // Start WiFi AP
  WiFi.softAP(ssid, password);
  Serial.println("WiFi Access Point Started");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());  // usually 192.168.4.1

  // Start TCP server
  server.begin();
  // Serial.println("TCP Server started on port 3333");
}

char lastCommand = 'S';   // Store last command (default Stop)

void loop() {
  WiFiClient client = server.available();

  if (client) {
    // Serial.println("Client connected");
    client.print("Connected\n");
    String input = "";   // buffer for numbers

    while (client.connected()) {
      while (client.available()) {
        char c = client.read();
        // Serial.print("Raw c value: ");
        // Serial.println(c);

        if (isDigit(c)) {
          input += c;  // build the number string
        } 
        else if (c == '\n' || c == '\r') {
          if (input.length() > 0) {
            speedValue = input.toInt();
            // Serial.print("Speed updated: ");
            // Serial.println(speedValue);

            // Re-apply the last command at the new speed
            if (lastCommand == 'F') forward(speedValue);
            else if (lastCommand == 'B'){ 
              backward(speedValue);
            }
            else if (lastCommand == 'L'){
              left(speedValue);
            }
            else if (lastCommand == 'R'){
              right(speedValue);
            }
            else if (lastCommand == 'S') stopMotors();

            input = "";  // reset buffer
          }
        } 
        else {
          // Command chars
          // Serial.print("Command: ");
          // Serial.println(c);

          lastCommand = c;  // save last command

          if (c == 'F') forward(speedValue);
          else if (c == 'B'){ 
            backward(speedValue);
          }
          else if (c == 'L'){
            left(speedValue);
          }
          else if (c == 'R'){
            right(speedValue);
          }
          else if (c == 'S') stopMotors();
        }
      }
    }

    client.stop();
    // Serial.println("Client disconnected");
  }
}
