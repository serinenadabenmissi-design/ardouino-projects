int led1=3;
int led2=4;
int buzz=5;
int echo=7;
int trig=8;
float distance;
float duration;
void setup() {
  Serial.begin(9600);
  pinMode(3,OUTPUT);
  pinMode(4,OUTPUT);
  pinMode(8,OUTPUT);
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
 if(distance>50){
  digitalWrite(3,HIGH);
  digitalWrite(4,LOW); 
  digitalWrite(5,LOW); 
 }else{
  digitalWrite(3,LOW);
  digitalWrite(4,HIGH); 
  digitalWrite(5,HIGH); 
 }

}
