int led1=3;
int led2=4;
int cap=A0;
int buzz=6;
int gaz;
void setup() {
  Serial.begin(9600);
  pinMode(3,OUTPUT);
  pinMode(4,OUTPUT);
  pinMode(6,OUTPUT);
  pinMode(A0,INPUT);
}

void loop() {
  Serial.println(gaz);
  gaz=analogRead(cap);
  if(gaz<=310){
    digitalWrite(3,HIGH);
    digitalWrite(4,LOW);
    digitalWrite(6,LOW);
  }
  else{
     digitalWrite(3,LOW);
     digitalWrite(4,HIGH);
     digitalWrite(6,HIGH);
  }
 
}
