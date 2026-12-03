#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN);
Servo myServo;

int servoPin = 6;

byte authorizedUID[] = {
  0xD0, 0x95, 0x8D, 0x5C
};

void setup() {
  Serial.begin(9600);

  SPI.begin();
  rfid.PCD_Init();

  myServo.attach(servoPin);
  myServo.write(0);

  Serial.println("RFID System Ready!");
}

void loop() {

  // Wait for a card
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  // Read card
  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  bool authorized = true;

  // Compare card UID
  if (rfid.uid.size != sizeof(authorizedUID)) {
    authorized = false;
  }
  else {
    for (byte i = 0; i < rfid.uid.size; i++) {
      if (rfid.uid.uidByte[i] != authorizedUID[i]) {
        authorized = false;
        break;
      }
    }
  }

  if (authorized) {
    Serial.println("Access Granted!");

    myServo.write(180);
    delay(1000);
    myServo.write(0);

    delay(1000);
  }
  else {
    Serial.println("Access Denied!");
  }

  // Stop reading this card
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  // Wait until card is removed
  while (rfid.PICC_IsNewCardPresent()) {
    delay(50);
  }
}