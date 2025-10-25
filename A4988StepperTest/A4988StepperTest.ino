

const int stepPin = 3;
const int dirPin = 2;
const int speed = 1000;//300
const int fullcircle =2625; //was 2580

void setup() {
  pinMode(3, OUTPUT);
  pinMode(2, OUTPUT);
  pinMode(8, OUTPUT); //ms1
  digitalWrite(8, LOW);
  pinMode(7, OUTPUT); //m2
  digitalWrite(7, HIGH);
  pinMode(6, OUTPUT); //m3
  digitalWrite(6, LOW);
}
void loop() {
  digitalWrite(dirPin, HIGH);

  for(int x = 0; x < fullcircle; x++) {
    digitalWrite(stepPin,HIGH);
    delayMicroseconds(speed);
    digitalWrite(stepPin,LOW);
    delayMicroseconds(speed);
  }
  delay(2000);

//  digitalWrite(dirPin,LOW);
//
//    for(int x = 0; x < fullcircle; x++) {
//    digitalWrite(stepPin,HIGH);
//    delayMicroseconds(speed);
//    digitalWrite(stepPin,LOW);
//    delayMicroseconds(speed);
//  }
//    delay(2000);
}
