int led1=3;
int led2=4;
int buzz=5;
int capt=6;
bool flamme;
void setup() {
  pinMode(3,OUTPUT);
  pinMode(4,OUTPUT);
  pinMode(5,OUTPUT);
  pinMode(6,INPUT);
}

void loop() {
  flamme=digitalRead(capt);
  if(flamme==true){
  digitalWrite(3,HIGH);
  digitalWrite(5,LOW);
  digitalWrite(4,LOW);
 }
 else
 {
  digitalWrite(3,LOW);
  digitalWrite(5,HIGH);
  digitalWrite(4,HIGH);
 }
  
}
