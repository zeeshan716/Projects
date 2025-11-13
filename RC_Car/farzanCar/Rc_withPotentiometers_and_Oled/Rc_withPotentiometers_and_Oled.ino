#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- OLED Config ---
#define OLED_ADDR   0x3C
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// --- WiFi Config ---
const char* ssid = "ESP32-CarF";
const char* password = "dhancha1";

WiFiServer server(3333);   // TCP server on port 3333

// --- Motor Pins ---
#define IN1 14
#define IN2 27
#define IN3 26
#define IN4 25

int speedValue = 128;      // default PWM value (0-255)
char lastCommand = 'S';    // Store last command (default Stop)

// --- PID Potentiometer Pins ---
#define KP_PIN 34
#define KI_PIN 35
#define KD_PIN 32

float kp = 0.0, ki = 0.0, kd = 0.0;

// --- OLED Helper Function ---
void showOLED(String line1, String line2 = "", String line3 = "") {
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(line1);
  if (line2 != "") {
    display.setCursor(0, 16);
    display.println(line2);
  }
  if (line3 != "") {
    display.setCursor(0, 32);
    display.println(line3);
  }
  display.display();
}

// --- Read PID Potentiometers ---
void readPIDpots() {
  int rawKp = analogRead(KP_PIN);
  int rawKi = analogRead(KI_PIN);
  int rawKd = analogRead(KD_PIN);

  kp = map(rawKp, 0, 4095, 0, 1000) / 100.0;
  ki = map(rawKi, 0, 4095, 0, 1000) / 100.0;
  kd = map(rawKd, 0, 4095, 0, 1000) / 100.0;
}

// --- Motor Control Functions ---
void stopMotors() {
  readPIDpots();
  analogWrite(IN1, 0); analogWrite(IN2, 0);
  analogWrite(IN3, 0); analogWrite(IN4, 0);
  showOLED("Motors: STOP",
           "Speed: 0",
           "Kp:" + String(kp, 2) + " Ki:" + String(ki, 2) + " Kd:" + String(kd, 2));
}

void forward(int speedValue) {
  readPIDpots();
  analogWrite(IN1, speedValue); analogWrite(IN2, 0);
  analogWrite(IN3, speedValue); analogWrite(IN4, 0);
  showOLED("Motors: FORWARD",
           "Speed: " + String(speedValue),
           "Kp:" + String(kp, 2) + " Ki:" + String(ki, 2) + " Kd:" + String(kd, 2));
}

void backward(int speedValue) {
  readPIDpots();
  analogWrite(IN1, 0); analogWrite(IN2, speedValue);
  analogWrite(IN3, 0); analogWrite(IN4, speedValue);
  showOLED("Motors: BACKWARD",
           "Speed: " + String(speedValue),
           "Kp:" + String(kp, 2) + " Ki:" + String(ki, 2) + " Kd:" + String(kd, 2));
}

void right(int speedValue) {
  readPIDpots();
  analogWrite(IN1, 0); analogWrite(IN2, speedValue);
  analogWrite(IN3, speedValue); analogWrite(IN4, 0);
  showOLED("Motors: LEFT",
           "Speed: " + String(speedValue),
           "Kp:" + String(kp, 2) + " Ki:" + String(ki, 2) + " Kd:" + String(kd, 2));
}

void left(int speedValue) {
  readPIDpots();
  analogWrite(IN1, speedValue); analogWrite(IN2, 0);
  analogWrite(IN3, 0); analogWrite(IN4, speedValue);
  showOLED("Motors: RIGHT",
           "Speed: " + String(speedValue),
           "Kp:" + String(kp, 2) + " Ki:" + String(ki, 2) + " Kd:" + String(kd, 2));
}

void setup() {
  Serial.begin(115200);

  // OLED setup
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("SSD1306 allocation failed");
    for (;;);
  }
  display.clearDisplay();
  showOLED("Initializing...");

  // Motor pins
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  stopMotors();

  // Start WiFi AP
  WiFi.softAP(ssid, password);
  Serial.println("WiFi Access Point Started");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());
  showOLED("WiFi Started", WiFi.softAPIP().toString());

  // Start TCP server
  server.begin();

  // ADC setup
  analogReadResolution(12); // ESP32 default: 12-bit
}

void loop() {
  // Read PID potentiometers
  readPIDpots();

  // Handle WiFi commands
  WiFiClient client = server.available();

  if (client) {
    client.print("Connected\n");
    String input = "";

    while (client.connected()) {
      while (client.available()) {
        char c = client.read();

        if (isDigit(c)) {
          input += c;  // build the number string
        }
        else if (c == '\n' || c == '\r') {
          if (input.length() > 0) {
            speedValue = input.toInt();
            // Re-apply the last command at the new speed
            if (lastCommand == 'F') forward(speedValue);
            else if (lastCommand == 'B') backward(speedValue);
            else if (lastCommand == 'L') left(speedValue);
            else if (lastCommand == 'R') right(speedValue);
            else if (lastCommand == 'S') stopMotors();
            input = "";
          }
        }
        else {
          lastCommand = c;  // save last command

          if (c == 'F') forward(speedValue);
          else if (c == 'B') backward(speedValue);
          else if (c == 'L') left(speedValue);
          else if (c == 'R') right(speedValue);
          else if (c == 'S') stopMotors();
        }
      }

      // Continuously update PID values live on display even while connected
      showOLED("Command: " + String(lastCommand),
               "Speed: " + String(speedValue),
               "Kp:" + String(kp, 2) + " Ki:" + String(ki, 2) + " Kd:" + String(kd, 2));

      delay(100);
      readPIDpots();
    }
    client.stop();
  }

  // Update OLED even when idle
  showOLED("Idle",
           "Speed: " + String(speedValue),
           "Kp:" + String(kp, 2) + " Ki:" + String(ki, 2) + " Kd:" + String(kd, 2));

  delay(200);
}