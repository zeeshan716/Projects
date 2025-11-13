#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Define I2C pins (ESP32-specific default pins)
#define SDA_PIN 21
#define SCL_PIN 22

// Create an object of the LiquidCrystal_I2C class
// LCD(0x27, 16, 2) -> I2C address, number of columns, number of rows
LiquidCrystal_I2C lcd(0x27, 16, 2); 

void setup() {
  // Start Serial Monitor
  Serial.begin(115200);

  // Initialize I2C with custom SDA and SCL pins
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize LCD
  lcd.init();  // some libraries use init() instead of begin()
  
  // Turn on the backlight
  lcd.backlight();
  
  // Print a message to the LCD
  lcd.setCursor(0, 0); // Start at the first row, first column
  lcd.print("Hello, ESP32!");

  lcd.setCursor(0, 1); // Move to the second row
  lcd.print("I2C LCD test.");
}

void loop() {
  // Nothing to do here
}