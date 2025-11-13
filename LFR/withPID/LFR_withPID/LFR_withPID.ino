///////////////////////////////////////////////
//        Simple LFR with PID (ESP32)        //
///////////////////////////////////////////////

#include <Arduino.h>
#include <WiFi.h>

// --- WiFi Config ---
const char* ssid = "slickCar";
const char* password = "shedaTeli";

WiFiServer server(3333);   // TCP server on port 3333

// --- Motor Pins ---
#define IN1 1  // Left motor forward
#define IN2 2  // Left motor backward
#define IN3 3  // Right motor forward
#define IN4 4  // Right motor backward

// --- Sensor Pins ---
#define S1 8  // Left-most
#define S2 9  // Left
#define S3 10 // Center
#define S4 11 // Right
#define S5 5  // Right-most

// --- Constants ---
#define THRESHOLD 1500
//#define BASE_SPEED 70   // Base motor speed
#define MAX_SPEED 255    // PWM max limit

// --- PID constants (tune these) ---
float Kp = 35;  // proportional
float Ki = 0.0; // integral
float Kd = 25;  // derivative

float lastError = 0;
float integral = 0;

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);
  pinMode(S5, INPUT);

  WiFi.softAP(ssid, password);
  server.begin();
}

void setMotor(int in1, int in2, int in3, int in4) {
  analogWrite(IN1, in1);
  analogWrite(IN2, in2);
  analogWrite(IN3, in3);
  analogWrite(IN4, in4);
}

void stopMotors() {
  setMotor(0, 0, 0, 0);
}

void loop() {
  WiFiClient client = server.available();
  // --- Read sensors ---
  int s[5];
  s[0] = analogRead(S1);
  s[1] = analogRead(S2);
  s[2] = analogRead(S3);
  s[3] = analogRead(S4);
  s[4] = analogRead(S5);

  // --- Convert to binary pattern and weighted position ---
  int weights[5] = { -4, -2, 0, 2, 4 };
  int activeCount = 0;
  int position = 0;

  String pattern = "";

  for (int i = 0; i < 5; i++) {
    if (s[i] < THRESHOLD) {
      pattern += "1";
      position += weights[i];
      activeCount++;
    } else {
      pattern += "0";
    }
  }

  Serial.print("Pattern: ");
  Serial.println(pattern);

  // --- If no line detected (00000), stop or spin ---
  if (activeCount == 0) {
    stopMotors();
    Serial.println("Lost line → stopping or searching");
    delay(100);
    return;
  }

  // --- Compute PID error ---
  float error = (float)position / activeCount;
  integral += error;
  float derivative = error - lastError;
  // float correction = (Kp * error) + (Ki * integral) + (Kd * derivative);
  float correction = -((Kp * error) + (Ki * integral) + (Kd * derivative));
  lastError = error;

  // --- Compute motor speeds ---
  int leftSpeed = BASE_SPEED - correction;
  int rightSpeed = BASE_SPEED + correction;

  // Constrain speeds
  leftSpeed = constrain(leftSpeed, 0, MAX_SPEED);
  rightSpeed = constrain(rightSpeed, 0, MAX_SPEED);

  // --- Apply motor control (forward) ---
  analogWrite(IN1, 0);
  analogWrite(IN2, leftSpeed);
  analogWrite(IN3, 0);
  analogWrite(IN4, rightSpeed);

  delay(10);
}
