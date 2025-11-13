///////////////////////////////////////////////
//                Simple LFR                 //
///////////////////////////////////////////////

#include <Arduino.h>

// --- Motor Pins (fixed) ---
#define IN1 1 // Left motor forward
#define IN2 2 // Left motor backward
#define IN3 3 // Right motor forward
#define IN4 4 // Right motor backward

// --- Sensor Pins ---
#define S1 8 // Left-most
#define S2 9 // Left
#define S3 10 // Center
#define S4 11 // Right
#define S5 5  // Right-most
// --- Line detection threshold ---
#define THRESHOLD 1500  // Adjust experimentally
int speed = 120;
bool searching = false;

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
}

// --- Motor Functions (PWM on IN pins) ---
void backward(int speedL, int speedR) {
  analogWrite(IN1, speedL);
  analogWrite(IN2, 0);
  analogWrite(IN3, speedR);
  analogWrite(IN4, 0);
}

void forward(int speedL, int speedR) {
  analogWrite(IN1, 0);
  analogWrite(IN2, speedL);
  analogWrite(IN3, 0);
  analogWrite(IN4, speedR);
}

void rightTurn(int speedL, int speedR) {
  analogWrite(IN1, 0);
  analogWrite(IN2, speedL);
  analogWrite(IN3, speedR);
  analogWrite(IN4, 0);
}

void leftTurn(int speedL, int speedR) {
  analogWrite(IN1, speedL);
  analogWrite(IN2, 0);
  analogWrite(IN3, 0);
  analogWrite(IN4, speedR);
}

void stopMotors() {
  analogWrite(IN1, 0);
  analogWrite(IN2, 0);
  analogWrite(IN3, 0);
  analogWrite(IN4, 0);
}

void loop() {
  // Read all sensors (analog)
  int s1 = analogRead(S1);
  int s2 = analogRead(S2);
  int s3 = analogRead(S3);
  int s4 = analogRead(S4);
  int s5 = analogRead(S5);

  Serial.print ("threshold: ");
  Serial.println (THRESHOLD);

  // Convert to pattern string
  String pattern = "";
  pattern += (s1 < THRESHOLD) ? "1" : "0";
  pattern += (s2 < THRESHOLD) ? "1" : "0";
  pattern += (s3 < THRESHOLD) ? "1" : "0";
  pattern += (s4 < THRESHOLD) ? "1" : "0";
  pattern += (s5 < THRESHOLD) ? "1" : "0";

  Serial.println(pattern);

  // --- LINE SEARCH LOGIC ---
  if (pattern == "00000") {
    searching = true;  // Enter search mode
    // Rotate slowly clockwise to find line
    rightTurn(150, 0);  // or leftTurn(0,150) depending on your arena
    delay(20);
    return; // skip rest of loop while searching
  }

  // If we were searching and line found again
  if (searching && pattern != "00000") {
    searching = false;
    stopMotors();
    delay(100); // small pause before resuming
  }

  // --- Line Following Logic using pattern ---
  if (pattern == "00100") {
    forward(speed, speed);  // center on line
  }
  else if (pattern == "01100" || pattern == "01000") {
    leftTurn(0, speed);  // slight left
  }
  else if (pattern == "00110" || pattern == "00010") {
    rightTurn(speed, 0); // slight right
  }
  else if (pattern == "10000" || pattern == "11000" || pattern == "11100" || pattern == "11110") {
    leftTurn(speed/2, speed);    // sharp left
  }
  else if (pattern == "00001" || pattern == "00011" || pattern == "00111" || pattern == "01111") {
    rightTurn(speed, speed/2);   // sharp right
  }
  else if (pattern == "11111") {
    stopMotors();
    delay(100);

    Serial.println("== Junction detected, checking direction ==");

    // Try small right movement
    rightTurn(180, 0);
    delay(200);
    stopMotors();
    delay(100);

    // Read sensors again
    int s1 = analogRead(S1);
    int s2 = analogRead(S2);
    int s3 = analogRead(S3);
    int s4 = analogRead(S4);
    int s5 = analogRead(S5);

    String checkPattern = "";
    checkPattern += (s1 < THRESHOLD) ? "1" : "0";
    checkPattern += (s2 < THRESHOLD) ? "1" : "0";
    checkPattern += (s3 < THRESHOLD) ? "1" : "0";
    checkPattern += (s4 < THRESHOLD) ? "1" : "0";
    checkPattern += (s5 < THRESHOLD) ? "1" : "0";

    // If line found towards right → move right
    if (checkPattern != "11111" && checkPattern != "00000") {
      Serial.println("Line found to RIGHT");
      rightTurn(200, 0);
      delay(200);
      return;
    }

    // If not found → check left side
    leftTurn(0, speed);
    delay(400);
    stopMotors();
    delay(100);

    s1 = analogRead(S1);
    s2 = analogRead(S2);
    s3 = analogRead(S3);
    s4 = analogRead(S4);
    s5 = analogRead(S5);

    checkPattern = "";
    checkPattern += (s1 < THRESHOLD) ? "1" : "0";
    checkPattern += (s2 < THRESHOLD) ? "1" : "0";
    checkPattern += (s3 < THRESHOLD) ? "1" : "0";
    checkPattern += (s4 < THRESHOLD) ? "1" : "0";
    checkPattern += (s5 < THRESHOLD) ? "1" : "0";

    if (checkPattern != "11111" && checkPattern != "00000") {
      Serial.println("Line found to LEFT");
      leftTurn(0, speed);
      delay(200);
      return;
    }

    // Still no line — stop or spin in place
    Serial.println("No line found on either side, stopping");
    stopMotors();
    delay(200);
  }
  else {
    forward(speed, speed);    // default move
  }

  delay(30);
}
