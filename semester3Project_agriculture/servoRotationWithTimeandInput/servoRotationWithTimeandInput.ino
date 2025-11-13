#include <Servo.h>

// Create Servo object
Servo sunServo;

// Set pin for the servo
const int servoPin = 9;
int check = 0;

void setup() {
  // Attach servo to the specified pin
  sunServo.attach(servoPin);

  // Initialize serial communication for getting laptop time
  Serial.begin(9600);
  Serial.println("Waiting for laptop time...");
}

void loop() {
  // Get current time from your laptop via serial
  String currentTime;
  //currentTime = getTimeFromLaptop();
  currentTime = inputTime();
  bool state = false;

  // Process time only if valid
  if (currentTime != "" && currentTime.substring(0, 2).toInt() >= 6 && currentTime.substring(0, 2).toInt() <= 18) {
    state = true;
  }

  if (state) {
    int hour = currentTime.substring(0, 2).toInt();
    int minute = currentTime.substring(3, 5).toInt();

    // Calculate sun position based on time (6 AM to 6 PM mapped to 0 to 180 degrees)
    int sunAngle = calculateSunPosition(hour, minute);

    // Rotate the servo based on sun position
    sunServo.write(sunAngle);

    Serial.print("Current Time: ");
    Serial.println(currentTime);
    Serial.print("Servo Angle: ");
    Serial.println(sunAngle);
  } else {
    Serial.println("Time is outside 6 AM to 6 PM range. Servo not moving.");
  }

  // Check for a condition to send the EXIT signal
  check ++;
  if (check == 5) {
    Serial.println("EXIT");  // Send termination signal to Python script
    delay(100);              // Ensure the message is transmitted
  }

  // Wait before updating the servo again
  delay(1000); // Update every second
}

// Function to get current time as a string from the laptop (via serial input)
String getTimeFromLaptop() {
  String receivedTime = "";
  if (Serial.available() > 0) {
    receivedTime = Serial.readStringUntil('\n'); // Read until newline character
    receivedTime.trim(); // Remove any leading/trailing whitespace
  }
  return receivedTime;
}

String inputTime() {
  String inputtime;
  if (Serial.available() > 0){
    inputtime = Serial.readStringUntil('\n');
    if (inputtime.toInt() < 10){
      inputtime = "0" + inputtime;
    }
    inputtime = inputtime + ":00:00";
    Serial.println(inputtime);
  }
  return inputtime;
}

// Function to calculate sun position
int calculateSunPosition(int hour, int minute) {
  // We map time (6 AM to 6 PM) to servo angles (0° to 180°)
  // Assuming the sun is at 0° at 6 AM and 180° at 6 PM

  if (hour < 6 || hour > 18) {
    return -1; // Invalid time (outside the 6 AM to 6 PM window)
  }

  // Calculate the total minutes from 6:00 AM
  int totalMinutes = (hour - 6) * 60 + minute;

  // Map this time to the range of 0 to 180 degrees
  int sunPosition = map(totalMinutes, 0, 720, 0, 180);

  return sunPosition;
}
