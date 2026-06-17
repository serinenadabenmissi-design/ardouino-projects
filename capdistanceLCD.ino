#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
int led1=3;
int led2=4;
int buzz=5;
int echo=7;
int trig=6;
float distance;
float duration;
void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.init();
  lcd.backlight();
  pinMode(3,OUTPUT);
  pinMode(4,OUTPUT);
  pinMode(6,OUTPUT);
  pinMode(7,INPUT);
  pinMode(5,OUTPUT);
  
}

void loop() {
 
  digitalWrite(trig,HIGH);
  delay(500);
  digitalWrite(trig,LOW);
 duration=pulseIn(echo,HIGH);
 distance=(duration*0.034)/2;
 Serial.println(distance);
  lcd.clear();
  lcd.setCursor(1,0);
  lcd.print("dis is");
  lcd.setCursor(8,0);
  lcd.print(distance);
  lcd.setCursor(12,0);
  lcd.print(" cm");
 if(distance>45){
  digitalWrite(3,HIGH);
  digitalWrite(4,LOW); 
  digitalWrite(5,LOW); 
  lcd.setCursor(2,1);
  lcd.print("you are safe");
 }else{
  digitalWrite(3,LOW);
  digitalWrite(4,HIGH); 
  digitalWrite(5,HIGH); 
  lcd.setCursor(0,1);
  lcd.print("attention thief");
 }
  delay(500);
}
