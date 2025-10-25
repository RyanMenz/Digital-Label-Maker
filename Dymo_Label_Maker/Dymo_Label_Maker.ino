

#include <Servo.h>

//servo setup
Servo rightServo;
Servo leftServo;
int pos = 0;
int limit = 60;

//stepper setup
const int stepPin = 3;
const int dirPin = 2;
const int speed = 1000;
const float fullcircle = 2625.00; //number of steps for big wheel to complete a full revolution

void setup() {
  //Servo setup
  Serial.begin(9600);
  rightServo.attach(11);
  leftServo.attach(19);
  rightServo.write(0);
  leftServo.write(126);

  //Stepper setup
  pinMode(3, OUTPUT);
  pinMode(2, OUTPUT);
  //setting microstepping
  pinMode(8, OUTPUT); //ms1
  digitalWrite(8, LOW);
  pinMode(7, OUTPUT); //m2
  digitalWrite(7, HIGH);
  pinMode(6, OUTPUT); //m3
  digitalWrite(6, LOW);
}

int arraylength = 48; // set to the total number of characters in the char array below, characters[]
char characters[] = {'*','A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z','\'','"','!','#','$','1','2','3','4','5','6','7','8','9','0','.',',','-','/','@',' '}; // list of all possible entries, in order
float angles[48] = {17.27, 6.63, 6.61, 6.52, 6.64, 6.60, 6.64, 6.51, 6.58, 6.59, 6.52, 6.60, 6.66, 6.58, 6.65, 6.48, 6.70, 6.66, 6.73, 6.66, 6.68, 6.69, 6.61, 6.90, 6.75, 6.78, 7.29, 9.37, 9.62, 8.98, 8.85, 6.83, 7.19, 7.07, 7.00, 7.18, 7.08, 7.12, 7.12, 7.05, 7.20, 7.23, 7.48, 6.76, 7.51, 8.93, 6.67, 17.23};  // list of all the angles starting from cut (*) to A

void loop() {

int totalspin = 0;  //creating variable to track total steps taken, so I can spin the opposite way at end (for error accumulation)
  
invalid:
  Serial.println("Type your label: ");
    
  while (Serial.available() == 0) {  //wait for user input
  }
  
  String text = Serial.readString();
  text.toUpperCase(); //make user input all uppercase

  int arrayIndex[text.length()] = {};  //check this later.  May be need to be -1?
  float cwDistance = 0.0;
  float ccwDistance = 0.0;

//runs through user inputted text and makes sure first character, is a space, second to last character is a space, and final character is an asterisk
  for (int i = 0; i < text.length() - 1; i++) {
    for (int j = 0; j < arraylength; j++) {
      if (text[0] != ' ' || text[text.length()-3] != ' ' || text[text.length()-2] != '*') {
        Serial.println("You've entered the text in an invalid format.  Please start your entry with a space, and end your entry with a space and an asterisk.");
        Serial.println();
        goto invalid;
      }
       else if (characters[j] == text[i]) {
        arrayIndex[i]=j;  //Correlates the character in the text to the index of that character in the characters array
      }  
       else if (j == (arraylength - 1)  && arrayIndex[i] == 0 && text[i] != '*') {  //kludgy way of determining if there are invalid characters.  
        //If you're in the last character of the characters[] array list AND the value is 0 (which can either be an * or invalid), AND the character is not an * -> then it must be invalid
        Serial.println("You've entered an invalid character.  Please try again.");
        Serial.println();
        goto invalid;
       }
    }
  }

  Serial.println(text);
  
//  Prints spin angle for debugging.  Can add in front of all stepper moves if wanted.
//  Serial.print("Spin  ");
//  Serial.print(-angles[arraylength-1]);
//  Serial.println(" degrees.");


  // spins from cut location to space location
  digitalWrite(dirPin, LOW); //spins dymo wheel counter clockwise
  int spinlimit = round((fullcircle/360.00)*(angles[arraylength-1])); // converts angle to steps needed
  for(int x = 0; x < spinlimit; x++) {  //spins the correct angle amount
    digitalWrite(stepPin,HIGH);
    delayMicroseconds(speed);
    digitalWrite(stepPin,LOW);
    delayMicroseconds(speed);
  }
  totalspin=totalspin-spinlimit;  //keeping track of total spin
  
  Clamp();

  for (int i = 0; i < text.length() - 2; i++) {  //runs through input text letter by letter
    cwDistance = 0.0;
    ccwDistance = 0.0;
//if the next character is the same as current character, don't move, just clamp again
      if (arrayIndex[i+1] == arrayIndex[i]) {
        Serial.println("Spin 0 degrees");
        Clamp();
      }
      //if the next letter index is higher than the current letter index, add all angles forward
      else if (arrayIndex[i+1] > arrayIndex[i]) {  
        for (int j = 0; j + arrayIndex[i] < arrayIndex[i+1]; j++) {
          cwDistance = cwDistance + angles[arrayIndex[i]+j];
          ccwDistance = 360.0 - cwDistance;
        }
          if (min(cwDistance,ccwDistance) == cwDistance) {  //if cwDistance is smaller, move forward
            digitalWrite(dirPin, HIGH);
            int spinlimit = round((fullcircle/360.00)*(cwDistance));
            for(int x = 0; x < spinlimit; x++) {
              digitalWrite(stepPin,HIGH);
              delayMicroseconds(speed);
              digitalWrite(stepPin,LOW);
              delayMicroseconds(speed);
            }
            totalspin=totalspin+spinlimit;
            
            Clamp();
          }
          else {  //if ccwDistance is smaller, move backward.
            digitalWrite(dirPin, LOW);
            int spinlimit = round((fullcircle/360.00)*(ccwDistance));
            for(int x = 0; x < spinlimit; x++) {
              digitalWrite(stepPin,HIGH);
              delayMicroseconds(speed);
              digitalWrite(stepPin,LOW);
              delayMicroseconds(speed);
            }
            totalspin=totalspin-spinlimit;
            
            Clamp();
          }
      }
      
      else if (arrayIndex[i+1] < arrayIndex[i]) {  //if the next letter index is lower than the current letter index, add all angles backward
        for (int j = 0; arrayIndex[i] > arrayIndex[i+1] + j; j++) {
          ccwDistance = ccwDistance + angles[arrayIndex[i]-1-j];
          cwDistance = 360.0 - ccwDistance;
        }
          if (min(cwDistance,ccwDistance) == cwDistance) {
            digitalWrite(dirPin, HIGH);
            int spinlimit = round((fullcircle/360.00)*(cwDistance));
            for(int x = 0; x < spinlimit; x++) {
              digitalWrite(stepPin,HIGH);
              delayMicroseconds(speed);
              digitalWrite(stepPin,LOW);
              delayMicroseconds(speed);
            }
            totalspin=totalspin+spinlimit;
            
            Clamp();
          }
          else {
            digitalWrite(dirPin, LOW);
            int spinlimit = round((fullcircle/360.00)*(ccwDistance));
            for(int x = 0; x < spinlimit; x++) {
              digitalWrite(stepPin,HIGH);
              delayMicroseconds(speed);
              digitalWrite(stepPin,LOW);
              delayMicroseconds(speed);
            }
            totalspin=totalspin-spinlimit;
            
            Clamp();
          }
      }
    }
    Serial.println();
    Serial.print("Total spin ");
    Serial.println(totalspin);
  }


  void Clamp() {
  for (pos = 0; pos <= limit; pos += 4) {
  rightServo.write(pos);
  leftServo.write(126-pos);
  //Serial.print("Servo position: ");
  //Serial.println(rightServo.read());
}

delay(1000);

  for (pos = limit; pos >= 0; pos -= 10) {
  rightServo.write(pos);
  leftServo.write(126-pos);
  //Serial.print("Servo position: ");
  //Serial.println(rightServo.read());
}

delay(1000);
}
