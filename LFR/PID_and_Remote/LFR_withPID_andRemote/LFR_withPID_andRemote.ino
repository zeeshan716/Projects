///////////////////////////////////////////////
//   Simple LFR with PID + Remote Tuning     //
///////////////////////////////////////////////

#include <Arduino.h>
#include <WiFi.h>

// --- WiFi Config ---
const char* ssid = "slickCar";
const char* password = "shedaTeli1";
WiFiServer server(3333);
WiFiClient client;

// --- Motor Pins ---
#define IN1 1  // Left motor forward
#define IN2 2  // Left motor backward
#define IN3 3  // Right motor forward
#define IN4 4  // Right motor backward

// --- Sensor Pins ---
#define S1 8
#define S2 9
#define S3 10
#define S4 11
#define S5 5

// --- Constants ---
#define THRESHOLD 1500
#define MAX_SPEED 255

String mode = "M";
char lastDirection = 'S';

// --- PID constants (initial values) ---
float Kp = 25;
float Ki = 0.0;
float Kd = 15;
float lastError = 0;
float integral = 0;

// --- Control variables ---
int BASE_SPEED = 70;  // Will be updated via WiFi
String last_pattern = "00000";
String pattern = "";
bool isStopped = false;

// --- Function prototypes ---
void setMotor(int in1, int in2, int in3, int in4);
void stopMotors();
void handleClientInput(String input);

void setup() {
  Serial.begin(115200);

  // --- WiFi Setup ---
  WiFi.softAP(ssid, password);
  server.begin();
  //Serial.println("WiFi started, waiting for client...");

  // --- Pin setup ---
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);
  pinMode(S5, INPUT);
  stopMotors();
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

void applyLastDirection() {
  if (lastDirection == 'F') {
    analogWrite(IN1, 0);
    analogWrite(IN2, BASE_SPEED);
    analogWrite(IN3, 0);
    analogWrite(IN4, BASE_SPEED);
  } else if (lastDirection == 'B') {
    analogWrite(IN1, BASE_SPEED);
    analogWrite(IN2, 0);
    analogWrite(IN3, BASE_SPEED);
    analogWrite(IN4, 0);
  } else if (lastDirection == 'L') {
    analogWrite(IN1, BASE_SPEED);
    analogWrite(IN2, 0);
    analogWrite(IN3, 0);
    analogWrite(IN4, BASE_SPEED);
  } else if (lastDirection == 'R') {
    analogWrite(IN1, 0);
    analogWrite(IN2, BASE_SPEED);
    analogWrite(IN3, BASE_SPEED);
    analogWrite(IN4, 0);
  } else {
    stopMotors();
  }
}


void handleClientInput(String input) {
  input.trim(); // remove spaces and newlines

  // --- For debugging ---
  // Serial.print("Received: ");
  // Serial.println(input);
  if (input == "A" || input == "M"){ 
    mode = input;
    // Serial.print ("mode = ");
    // Serial.println(mode);
  }
  // --- Command parsing ---
  if (mode == "A"){
    if (input.startsWith("speed:")) {
      BASE_SPEED = input.substring(6).toInt();
      // Serial.print("BASE_SPEED updated: ");
      // Serial.println(BASE_SPEED);
    } 
    else if (input.startsWith("kp:")) {
      Kp = input.substring(3).toFloat();
      // Serial.print("Kp updated: ");
      // Serial.println(Kp);
    } 
    else if (input.startsWith("ki:")) {
      Ki = input.substring(3).toFloat();
      // Serial.print("Ki updated: ");
      // Serial.println(Ki);
    } 
    else if (input.startsWith("kd:")) {
      Kd = input.substring(3).toFloat();
      // Serial.print("Kd updated: ");
      // Serial.println(Kd);
    }
    else if (input == "S"){ 
      stopMotors(); 
      isStopped = true;
    }
    else{
      isStopped = false;
    }
  }
  else if (mode == "M"){
    if (input == "F" || input == "B" || input == "L" || input == "R" || input == "S") {
      lastDirection = input.charAt(0);
    }

    if (input == "F"){
      analogWrite(IN1, 0);
      analogWrite(IN2, BASE_SPEED);
      analogWrite(IN3, 0);
      analogWrite(IN4, BASE_SPEED);
    }
    else if (input == "B"){
      analogWrite(IN1, BASE_SPEED);
      analogWrite(IN2, 0);
      analogWrite(IN3, BASE_SPEED);
      analogWrite(IN4, 0);
    }
    else if (input == "R"){
      analogWrite(IN1, 0);
      analogWrite(IN2, BASE_SPEED);
      analogWrite(IN3, BASE_SPEED);
      analogWrite(IN4, 0);
    }
    else if (input == "L"){
      analogWrite(IN1, BASE_SPEED);
      analogWrite(IN2, 0);
      analogWrite(IN3, 0);
      analogWrite(IN4, BASE_SPEED);
    }
    else if (input == "S"){
      stopMotors();
    }
    else if (input.startsWith("speed:")) {
      BASE_SPEED = input.substring(6).toInt();
      applyLastDirection();
    }
  }
}

void loop() {
  static bool timeoutSet = false;
  if (client && client.connected() && !timeoutSet) {
    client.setTimeout(1);
    timeoutSet = true;
  }
  // --- Handle WiFi client ---
  if (!client || !client.connected()) {
    WiFiClient newClient = server.available();
    if (newClient) {
      client = newClient;
      //Serial.println("Client connected!");
      client.println("CONNECTED");   // 👈 important handshake
    }
    return; // wait for next loop
  }

  // --- Check for incoming data ---
  if (client.available()) {
    String input = client.readStringUntil('\n');
    //client.setTimeout (1);
    handleClientInput(input);
  }

  // --- Keep connection alive ---
  if (!client.connected()) {
    //Serial.println("Client disconnected!");
    client.stop();
  }
  if (mode == "A" && isStopped) {
    stopMotors();
    return; // skip line following
  }
  if (mode == "M"){
    return;
  }

  // --- Read sensors ---
  int s[5];
  s[0] = analogRead(S1);
  s[1] = analogRead(S2);
  s[2] = analogRead(S3);
  s[3] = analogRead(S4);
  s[4] = analogRead(S5);

  //For debugging
  // for (int i = 0; i <= 4; i++){
  //   Serial.print ("Sensor " + String (i) + " : ");
  //   Serial.println (s[i]);
  //   delay (500);
  // }

  // --- Convert to weighted position ---
  int weights[5] = { -4, -2, 0, 2, 4 };
  int activeCount = 0;
  int position = 0;

  for (int i = 0; i < 5; i++) {
    if (s[i] < THRESHOLD) {
      position += weights[i];
      activeCount++;
    }
  }
  //handling extreme cases
  pattern = "";
  for (int i = 0; i < 5; i++) {
    pattern += (s[i] < THRESHOLD) ? "1" : "0";
  }

  if (pattern == "00000" || activeCount == 0) {
    // Serial.println("Line lost! Using last pattern to recover...");
    if (last_pattern == "00100"){
      while (true) {
        analogWrite(IN1, BASE_SPEED);
        analogWrite(IN2, 0);
        analogWrite(IN3, 0);
        analogWrite(IN4, BASE_SPEED);

        // Continuously check sensors until line found
        bool found = false;
        for (int i = 0; i < 5; i++) {
          if (analogRead((i == 0) ? S1 : (i == 1) ? S2 : (i == 2) ? S3 : (i == 3) ? S4 : S5) < THRESHOLD) {
            found = true;
            break;
          }
        }
        if (found) return;
      }
    }
    else if (last_pattern == "11110" || last_pattern == "11100" || last_pattern == "11000" || last_pattern == "10000" || last_pattern == "01100") {
      // Line was on left side before loss → turn left until found again
      //Serial.println("Recovering: Turning Left");
       while (true) {
        analogWrite(IN1, BASE_SPEED);
        analogWrite(IN2, 0);
        analogWrite(IN3, 0);
        analogWrite(IN4, BASE_SPEED);

        // Continuously check sensors until line found
        bool found = false;
        for (int i = 0; i < 5; i++) {
          if (analogRead((i == 0) ? S1 : (i == 1) ? S2 : (i == 2) ? S3 : (i == 3) ? S4 : S5) < THRESHOLD) {
            found = true;
            break;
          }
        }
        if (found) return;
      }
    }
    else if (last_pattern == "01111" || last_pattern == "00111" || last_pattern == "00011" || last_pattern == "00001" || last_pattern == "00110") {
      // Line was on right side before loss → turn right until found again
      //Serial.println("Recovering: Turning Right");
      while (true) {
        analogWrite(IN1, 0);
        analogWrite(IN2, BASE_SPEED);
        analogWrite(IN3, BASE_SPEED);
        analogWrite(IN4, 0);

        // Continuously check sensors until line found
        bool found = false;
        for (int i = 0; i < 5; i++) {
          if (analogRead((i == 0) ? S1 : (i == 1) ? S2 : (i == 2) ? S3 : (i == 3) ? S4 : S5) < THRESHOLD) {
            found = true;
            break;
          }
        }
        if (found) return;
      }
    }
  }
  // --- PID Calculation ---
  if (activeCount == 0) activeCount = 1; // avoid division by zero

  float error = (float)position / activeCount;
  integral += error;
  float derivative = error - lastError;
  float correction = -((Kp * error) + (Ki * integral) + (Kd * derivative));
  lastError = error;

  int leftSpeed = BASE_SPEED - correction;
  int rightSpeed = BASE_SPEED + correction;

  leftSpeed = constrain(leftSpeed, 0, MAX_SPEED);
  rightSpeed = constrain(rightSpeed, 0, MAX_SPEED);

  // --- Motor drive ---
  analogWrite(IN1, 0);
  analogWrite(IN2, leftSpeed);
  analogWrite(IN3, 0);
  analogWrite(IN4, rightSpeed);

  last_pattern = pattern;
  //delay(10);
}

