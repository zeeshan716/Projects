//NFC is subset of RFID, NFC has short range in some cms and is used for short range communication, whereas
//RFID has long range in meters and is used for long range communication
//PN532 module -> only 3.3V

//SDA -> 21
//ScL -> 22

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PN532.h>


//FOR I2C communication
#define SDA_PIN 21
#define SCL_PIN 22

Adafruit_PN532 nfc (SDA_PIN, SCL_PIN);

void setup() {
  Serial.begin (9600);
  Serial.println (" Initializing NFC");

  nfc.begin();

  uint32_t versiondata = nfc.getFirmwareVersion();
  if (!versiondata){
    Serial.println ("Didn't find PN532. Check wiring!");
    while(1); //Halt
  }

  //Printing firmware info
  Serial.print ("Found chip PN5");
  Serial.println ((versiondata>>24) & 0xFF, HEX);
  Serial.print ("Firmware Version: ");
  Serial.print ((versiondata>>16) & 0xFF, DEC);
  Serial.print ('.');
  Serial.println ((versiondata >> 8) & 0xFF, DEC);

  // Set as reader 
  nfc.SAMConfig();
  Serial.println ("Waiting ofr an NFC tag...");
}

void loop() {
  uint8_t success;
  uint8_t uid[] = {0,0,0,0,0,0,0};
  uint8_t uidLength;

  //wait of NFC tag
  success = nfc.readPassiveTargetID (PN532_MIFARE_ISO14443A, uid, &uidLength);

  if (success){
    Serial.print ("Found NFC tag UID: ");
    for (uint8_t i = 0;i < uidLength; i++){
      Serial.print (uid[i], HEX);
      Serial.print (" ");
    }
    Serial.println ();
    delay (1000);
  }
}
