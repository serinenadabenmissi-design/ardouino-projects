#include "DHT.h"
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
#define DHTPIN A1
#define DHTTYPE DHT11 
DHT dht(DHTPIN, DHTTYPE);
 int hum; 
 int temp;
int led1=3;
int led2=4;
int cap1=9;
int buzz=5;
int gaz;
int echo=7;
int trig=6;
float distance;
float duration;
int cap2=A0;
int water;
int capt3=8;
bool flamme;
void setup() {
 lcd.init();
  lcd.init();
  lcd.backlight();
   Serial.begin(9600);
     dht.begin();
  pinMode(3,OUTPUT);
  pinMode(4,OUTPUT);
  pinMode(6,OUTPUT);
  pinMode(5,OUTPUT);
  pinMode(9,INPUT);
  pinMode(7,INPUT);
  pinMode(10,INPUT);
  pinMode(8,INPUT);
}

void loop() {
  hum = dht.readHumidity();
 temp = dht.readTemperature();
   lcd.clear();
   lcd.setCursor(1,0);
   lcd.print("temp: ");
   lcd.setCursor(7,0);
   lcd.println(temp);
   lcd.setCursor(11,0);
   lcd.print("C");
    flamme=digitalRead(capt3);
  Serial.print("flamme: ");
  Serial.println(flamme);
   water=analogRead(cap2);
  Serial.print("water: ");
  Serial.println(water);
  gaz=digitalRead(cap1);
  Serial.print("gaz: ");
  Serial.println(gaz);
  digitalWrite(trig,HIGH);
  delay(500);
  digitalWrite(trig,LOW);
 duration=pulseIn(echo,HIGH);
 distance=(duration*0.034)/2;
 Serial.print("distance: ");
 Serial.print(distance);
   
  if(gaz==1 && distance>10 && flamme==true && water<600 && temp<30 ){
    digitalWrite(3,HIGH);
    digitalWrite(4,LOW);
    digitalWrite(5,LOW);
    lcd.setCursor(1,1);
   lcd.print("you are safe");
  }
  else if(gaz==0 && distance>10 && flamme==true && water<600 && temp<30){
     digitalWrite(3,LOW);
     digitalWrite(4,HIGH);
     digitalWrite(5,HIGH);
     lcd.setCursor(4,1);
     lcd.print("gaz alerte ");
  }
   
 else if(distance<10 && gaz==1&& flamme==true && water<600 && temp<30){
  digitalWrite(3,LOW);
  digitalWrite(4,HIGH); 
  digitalWrite(5,HIGH); 
  lcd.setCursor(0,1);
  lcd.print("attention thief");
 }
else if(water>=600  && flamme==true && distance>10 && temp<30 && gaz==1){
    digitalWrite(3,LOW);
    digitalWrite(4,HIGH);
    digitalWrite(5,HIGH);
    lcd.setCursor(0,1);
  lcd.print("attention water");
 }
else if(flamme==false && distance>10 && water<600&& temp<30 && gaz==1){
    digitalWrite(3,LOW);
    digitalWrite(4,HIGH);
    digitalWrite(5,HIGH);
    lcd.setCursor(0,1);
  lcd.print("fire danger");
 }
 if(gaz==0 && distance<10 && flamme==false && water>=600){
    digitalWrite(3,HIGH);
    digitalWrite(4,LOW);
    digitalWrite(5,LOW);
    lcd.setCursor(0,1);
  lcd.print("alerte 4 danger");
 }
 delay(1000);
 }
