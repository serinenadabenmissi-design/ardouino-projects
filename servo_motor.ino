#include <Servo.h>

Servo myservo;  // create servo object to control a servo
// twelve servo objects can be created on most boards

int pos = 0;    // variable to store the servo position
int co=0;
void setup() {
  myservo.attach(8);  // attaches the servo on pin 9 to the servo object
}

void loop() {
 

  
  
  myservo.write(180);
  delay(1000);
  
 
  
  
}
