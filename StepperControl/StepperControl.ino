// Adafruit Motor shield library
// copyright Adafruit Industries LLC, 2009
// this code is public domain, enjoy!

#include <AFMotor.h>

// to motor port #1 (M1 and M2)
AF_Stepper motorright(200, 1);//200 steps per revolution, port 2

// to motor port #2 (M3 and M4)
AF_Stepper motorleft(200, 2);//200 steps per revolution, port 2

void setup() {
  Serial.begin(9600);           // set up Serial library at 9600 bps
  Serial.println("Stepper test!");

  motorright.setSpeed(60);// 60 rpm 
  motorleft.setSpeed(60);// 60 rpm   
}

void loop() {
  for(int s = 0; s < 610; s++) {
  Serial.println("Single coil steps");
  motorright.step(1, FORWARD, SINGLE); 
  motorleft.step(1, BACKWARD, SINGLE);
  }
  delay(1000);
  for(int s = 0; s < 610; s++) {
  motorright.step(1, BACKWARD, SINGLE);
  motorleft.step(1, FORWARD, SINGLE);
  }
  delay(3000);
}
