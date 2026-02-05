#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>

// -------- Pins --------
#define SS_PIN     5
#define RST_PIN    22
#define SERVO_PIN  13
#define GREEN_LED  26
#define RED_LED    27
#define BUZZER     25

// -------- Objects --------
MFRC522 mfrc522(SS_PIN, RST_PIN);
Servo doorServo;

// -------- UIDs --------
byte CARD_UID[4] = {0x83, 0x4E, 0xF1, 0xE3};   // ALLOWED
byte TAG_UID[4]  = {0x34, 0x0A, 0x17, 0xA7};   // BLOCKED

void setup() {
  Serial.begin(115200);
  SPI.begin();
  mfrc522.PCD_Init();

  doorServo.attach(SERVO_PIN);
  doorServo.write(0); // Locked

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Serial.println("RFID Door Lock (CARD ONLY)");
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  Serial.print("UID: ");
  printUID();

  if (isCard()) {
    grantAccess();
  } else {
    denyAccess();
  }

  mfrc522.PICC_HaltA();
  delay(1000);
}

// -------- Functions --------
bool isCard() {
  for (byte i = 0; i < 4; i++) {
    if (mfrc522.uid.uidByte[i] != CARD_UID[i]) {
      return false;
    }
  }
  return true;
}

void grantAccess() {
  Serial.println(" → ACCESS GRANTED (CARD)");

  digitalWrite(GREEN_LED, HIGH);
  tone(BUZZER, 2000, 150);

  doorServo.write(90);   // Unlock
  delay(3000);
  doorServo.write(0);    // Lock

  digitalWrite(GREEN_LED, LOW);
}

void denyAccess() {
  Serial.println(" → ACCESS DENIED");

  digitalWrite(RED_LED, HIGH);
  tone(BUZZER, 1000, 600);
  delay(600);
  digitalWrite(RED_LED, LOW);
}

void printUID() {
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) Serial.print("0");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();
}
