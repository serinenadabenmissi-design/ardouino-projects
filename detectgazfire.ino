int led1=3;
int led2=4;
int capg=7;
int capf=8;
int buzz=6;
bool gaz;
bool fire;
void setup() {
   Serial.begin(9600);
  pinMode(3,OUTPUT);
  pinMode(4,OUTPUT);
  pinMode(6,OUTPUT);
  pinMode(5,INPUT);

}

void loop() {
  Serial.println(gaz);
  gaz=digitalRead(capg);
  fire=digitalRead(capf);
    digitalWrite(3,HIGH);
     digitalWrite(4,LOW);
     digitalWrite(6,LOW);
  if(gaz==true || fire==true){
    digitalWrite(3,LOW);
    digitalWrite(4,HIGH);
    digitalWrite(6,HIGH);
  }
 
 
  
}
