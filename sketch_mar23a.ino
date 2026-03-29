#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN 10
#define RST_PIN 9
#define BUZZER 8
#define GREEN_LED 5
#define RED_LED 6

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void adminSound() {
  tone(BUZZER, 1200);
  delay(120);
  noTone(BUZZER);
  delay(80);

  tone(BUZZER, 1500);
  delay(120);
  noTone(BUZZER);
  delay(80);

  tone(BUZZER, 1800);
  delay(150);
  noTone(BUZZER);
}

void userSound() {
  tone(BUZZER, 1000);
  delay(150);
  noTone(BUZZER);
  delay(100);

  tone(BUZZER, 1200);
  delay(150);
  noTone(BUZZER);
}

void errorSound() {
  tone(BUZZER, 300);
  delay(300);
  noTone(BUZZER);
  delay(100);

  tone(BUZZER, 300);
  delay(300);
  noTone(BUZZER);
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Scan Card...");
}

void loop() {

  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    uid += String(rfid.uid.uidByte[i], HEX);
  }

  uid.toUpperCase();

  Serial.println(uid);

  while (!Serial.available())
    ;

  String response = Serial.readStringUntil('\n');
  response.trim();

  lcd.clear();

  if (response == "ADMIN") {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);

    lcd.setCursor(0, 0);
    lcd.print("Admin Access");
    lcd.setCursor(0, 1);
    lcd.print("Welcome Boss");

    adminSound();
  }

  else if (response == "ALLOW") {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);

    lcd.setCursor(0, 0);
    lcd.print("Access Allowed");
    lcd.setCursor(0, 1);
    lcd.print("Welcome!");

    userSound();
  }


  else {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);

    lcd.setCursor(0, 0);
    lcd.print("Access Denied");
    lcd.setCursor(0, 1);
    lcd.print("Try Again");

    errorSound();
  }

  delay(1500);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scan Card...");
}