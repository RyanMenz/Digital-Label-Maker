  int arraylength = 5;
  char characters[6] = "ABCDEF";
  float angles[6] = {66.0, 64.0, 62.0, 58.0, 56.0, 54.0};


void setup() {
  Serial.begin(9600);
}

void loop() {
  float cwDistance = 0.0;
  int arrayIndex[] = {};
  Serial.println("Type your label: ");

  while (Serial.available() == 0) {
  }

  String text = Serial.readString();
  text.toUpperCase();
  
  byte buffer[text.length() + 1];
  text.toCharArray(buffer, text.length() + 1);
  Serial.println(text);

  for (int i = 0; i < text.length(); i++) {
    delay(50);
    for (int j = 0; j < arraylength; j++) {
     // Serial.print(characters[j]);
     // Serial.println(text[i]);
      if (characters[j] == text[i]) {
        arrayIndex[i]=j;
        Serial.print("Array index: ");
        Serial.println(arrayIndex[i]);
        }
      }
      if (i == 0) {
        Serial.println("If");
        Serial.print("Cut to first letter: ");
        Serial.println(text[i]);
      }
      else if (i == text.length() - 1) {
        Serial.println("Else If");
        Serial.print("Last letter to cut: ");
        Serial.println(text[i]);
      }
      else {
        Serial.println("Else");
        cwDistance = angles[arrayIndex[i]+1];
        Serial.println(cwDistance);
      }
   }
 // Serial.println("Cut to first letter");
//  Serial.println(text.length());

 // float cwDistance = 0.0;
//  float ccwDistance = 0.0;
//  for (int i = 0; i < text.length()-1; i++) {
  //  Serial.println(i);
  //  Serial.println(arrayIndex[i]);
  //  Serial.println(text.length());
  //  if (arrayIndex[i] == arrayIndex[i+1]) {
   //   Serial.println("if command");
   //   Serial.println(arrayIndex[i]);
   //   Serial.println(arrayIndex[i+1]);
   //   Serial.println("Cut Command");
  //  }
  //  else {
  //    Serial.println("else command");
  //    Serial.println(i);
  //    Serial.println(arrayIndex[i]);
    //  cwDistance = cwDistance + angles[arrayIndex[i]];
    //  cwDistance = cwDistance + (angles[arrayIndex[i]]/2);
    //  Serial.println(cwDistance);
 //   }
 // }

//  Serial.println("Last letter to Cut");
  }

//  Serial.println(characters[0]);
//  Serial.println(angles[0]/2.0);


//edge case of repeated character.
//edge case of / being last character?
