int led1=3;
int led2=4;
int led3=5;
int cap=A0;
int water;
void setup() {
  Serial.begin(9600);
 pinMode(3,OUTPUT);
 pinMode(4,OUTPUT);
 pinMode(5,OUTPUT);
 pinMode(A0,INPUT);
}

void loop() {
  water=analogRead(cap);
  Serial.println(water);
  if(water>0 && water<600){
    digitalWrite(3,HIGH);
    digitalWrite(4,LOW);
    digitalWrite(5,LOW);
  }
  if(water>600 && water<650){
    digitalWrite(3,LOW);
    digitalWrite(4,HIGH);
    digitalWrite(5,LOW);
  }
  if(water>650 && water<850){
    digitalWrite(3,LOW);
    digitalWrite(4,LOW);
    digitalWrite(5,HIGH);
  }

}
