#include <Servo.h>

Servo rightServo;
Servo leftServo;

void setup() {
  rightServo.attach(11);
  leftServo.attach(19);
  Serial.begin(9600);
}

int pos = 0;

void loop() {
  for (pos = 0; pos <= 72; pos += 4) {
  rightServo.write(pos);
  leftServo.write(126-pos);
  Serial.print("Servo position: ");
  Serial.println(rightServo.read());
}

delay(1000);  //Buck converter got pretty hot at 3000, imprints weren't very deep at 1000.

  for (pos = 72; pos >= 0; pos -= 10) {
  rightServo.write(pos);
  leftServo.write(126-pos);
  Serial.print("Servo position: ");
  Serial.println(rightServo.read());
}

delay(2000);

}
