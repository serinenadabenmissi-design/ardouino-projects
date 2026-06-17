int moteurLF = 9;        
int moteurLR = 10;       
int moteurRF = 11;       
int moteurRR = 12;      
int vitesse;

void setup() {
pinMode(moteurLF,OUTPUT);   //left motors forward
pinMode(moteurLR,OUTPUT);   //left motors reverse
pinMode(moteurRF,OUTPUT);   //right motors forward
pinMode(moteurRR,OUTPUT);   //right motors reverse
pinMode(5,OUTPUT);
pinMode(6,OUTPUT); 
Serial.begin(9600);
vitesse=255;


}

void loop() {
 volatile char t;
if(Serial.available()){
t = Serial.read();
  Serial.println(t);
}

 switch(t) {
  case 'S' :  // STOP
  digitalWrite(moteurLF,LOW);
  digitalWrite(moteurLR,LOW);
  digitalWrite(moteurRF,LOW);
  digitalWrite(moteurRR,LOW);
  analogWrite(5,vitesse);
  analogWrite(6,vitesse); 
  break;
  case 'F' :  // FORWARD
  digitalWrite(moteurLF,HIGH);
  digitalWrite(moteurLR,LOW);
  digitalWrite(moteurRF,HIGH);
  digitalWrite(moteurRR,LOW);
  analogWrite(5,vitesse);
  analogWrite(6,vitesse);
  break;
  
  case 'B' :  // BACK
  digitalWrite(moteurLF,LOW);
  digitalWrite(moteurLR,HIGH);
  digitalWrite(moteurRF,LOW);
  digitalWrite(moteurRR,HIGH);
  analogWrite(5,vitesse);
  analogWrite(6,vitesse);
  break;
  
  case 'L' : // LEFT
  digitalWrite(moteurLF,LOW);
  digitalWrite(moteurLR,HIGH);
  digitalWrite(moteurRF,HIGH);
  digitalWrite(moteurRR,LOW);
  analogWrite(5,vitesse);
  analogWrite(6,vitesse); 
  break;
  
  case 'R' :  // RIGHT 
  digitalWrite(moteurLF,HIGH);
  digitalWrite(moteurLR,LOW);
  digitalWrite(moteurRF,LOW);
  digitalWrite(moteurRR,HIGH);
  analogWrite(5,vitesse);
  analogWrite(6,vitesse); 
  break;
  
  case 'G' :  // FORWARD LEFT
  digitalWrite(moteurLF,HIGH);
  digitalWrite(moteurLR,HIGH);
  digitalWrite(moteurRF,HIGH);
  digitalWrite(moteurRR,LOW);
  analogWrite(5,vitesse/3);
  analogWrite(6,vitesse);
  break;
  
  case 'I' :  // FORWARD RIGHT
  digitalWrite(moteurLF,HIGH);
  digitalWrite(moteurLR,HIGH);
  digitalWrite(moteurRF,HIGH);
  digitalWrite(moteurRR,LOW);
  analogWrite(5,vitesse);
  analogWrite(6,vitesse/3); 
  break;
 }

}
