#include "DHT.h"
#define DHTPIN A0 //  pin_sensor 
#define DHTTYPE DHT11 // DHT 11
DHT dht(DHTPIN, DHTTYPE);
 int hum; 
 int temp;

void setup() {
 Serial.begin(9600);
 dht.begin();


}

void loop() {
   hum = dht.readHumidity();
 temp = dht.readTemperature();
 Serial.print("hum val ");
  Serial.print(hum);
  Serial.println("%");
  Serial.print("temp val ");
  Serial.print(temp);
  Serial.println("C");
  delay(1000);


}
