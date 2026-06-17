#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
#include <SPI.h>
#include <MFRC522.h>

#include <Servo.h>
int led1=3;
int led2=4;
int buzz=5;
int echo=7;
int trig=6;
float distance;
float duration;
#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN);
Servo motor;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.init();
  lcd.backlight();
  pinMode(led1,OUTPUT);
  pinMode(led2,OUTPUT);
  pinMode(6,OUTPUT);
  pinMode(7,INPUT);
  pinMode(buzz,OUTPUT);
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  

  Serial.println("Place your RFID tag on the reader to write data to it.");
   Serial.println();
   motor.attach(8);

}

void loop() {
  motor.write(180);
  delay(1000);
 
  lcd.clear();
  

  lcd.setCursor(0,0);
  lcd.print("hello approxite ");
   
  lcd.setCursor(0,1);
  lcd.print("your card ");
   if ( ! mfrc522.PICC_IsNewCardPresent()) {
    return; // Select one of the cards
    Serial.println("someone is trying to get into the house");
   }
  if ( ! mfrc522.PICC_ReadCardSerial()) 
  {
    return;
  }
  //Show UID on serial monitor
 
  String content= "";
  byte letter;
  for (byte i = 0; i < mfrc522.uid.size; i++) 
  {
    
     content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
     content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }

  content.toUpperCase();
  if (content.substring(1) == "B3 A9 A8 0D") //change here the UID of the card/cards that you want to give access
  {
   lcd.clear();
  lcd.setCursor(2,0);
  lcd.print("Authorized access");
  Serial.println(" Authorized access");
    digitalWrite(3,HIGH);
    digitalWrite(4,LOW); 
    digitalWrite(5,LOW); 
    delay(3000);
    motor.write(60);
    delay(1000);
  }
 
 else   {
    lcd.clear();
  lcd.setCursor(1,0);
  lcd.print("access denied");
   Serial.println("access denied ");
   digitalWrite(3,LOW);
    digitalWrite(4,HIGH); 
    digitalWrite(5,HIGH); 
    delay(3000);
  }





 
  delay(500);
 
}
