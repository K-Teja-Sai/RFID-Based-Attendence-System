#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN);

String card1 = "BB6D3403";   
String card2 = "550DE100";   
String card3 = "61550004";  
String keychain = "81284703"; 

void setup() 
{
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  Serial.println();
  Serial.println("Place your RFID card or keychain...");
}

void loop() 
{
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) 
  {
    return;
  }

  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) 
  {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    {
      uid += String(rfid.uid.uidByte[i], HEX);
    }
  }
  uid.toUpperCase();

  if (uid == card1) 
  {
    Serial.println("Adithya: Attendance marked.");
  } 
  else if (uid == card2) 
  {
    Serial.println("Uday Kiran: Attendance marked.");
  } 
  else if (uid == card3) 
  {
    Serial.println("Pavan: Attendance marked.");
  }
  else if (uid == keychain) 
  {
    Serial.println("Asmeed: Attendance marked.");
  }
  else 
  {
    Serial.println("Unknown card/keychain. Access denied.");
  }
  delay(1500);
  rfid.PICC_HaltA();
}
