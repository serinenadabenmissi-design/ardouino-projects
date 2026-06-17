#include "DHT.h"
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
#define DHTPIN A0 //  pin_sensor 
#define DHTTYPE DHT11 // DHT 11
DHT dht(DHTPIN, DHTTYPE);
 int hum; 
 int temp;
void setup() {
   lcd.init();
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
 dht.begin();

}

void loop() {
  
 hum = dht.readHumidity();
 temp = dht.readTemperature();
  lcd.clear() ;
   lcd.setCursor(1,0);
   lcd.print("hum val ");
   lcd.setCursor(9,0);
   lcd.print(hum);
   lcd.setCursor(11,0);
   lcd.print("%");
   lcd.setCursor(1,1);
   lcd.print("temp val ");
   lcd.setCursor(10,1);
   lcd.print(temp);
   lcd.setCursor(12,1);
   lcd.print("C");
   delay(1000);


}
