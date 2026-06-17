#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
int led1=3;
int led2=4;
int cap=A0;
int buzz=5;
int gaz;
void setup() {
   lcd.init();
  lcd.init();
  lcd.backlight();
   Serial.begin(9600);
  pinMode(3,OUTPUT);
  pinMode(4,OUTPUT);
  pinMode(6,OUTPUT);
  pinMode(A0,INPUT);

}

void loop() {
   Serial.println(gaz);
  gaz=analogRead(cap);
   lcd.clear() ;
   lcd.setCursor(0,0);
   lcd.print("gaz is");
   lcd.setCursor(7,0);
   lcd.print(gaz);
   lcd.setCursor(12,0);
   lcd.print(" cm");
   
  if(gaz<=210){
    digitalWrite(3,HIGH);
    digitalWrite(4,LOW);
    digitalWrite(6,LOW);
    lcd.setCursor(1,1);
   lcd.print("you are safe");
  }
  else{
     digitalWrite(3,LOW);
     digitalWrite(4,HIGH);
     digitalWrite(6,HIGH);
     lcd.setCursor(4,1);
     lcd.print("gaz alerte ");
  }
  delay(500);
}
