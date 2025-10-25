void setup() {
  Serial.begin(9600);
}

int arraylength = 8; // set to the total number of characters in the char array below, characters[]
char characters[] = {'*',' ','A','B','C','D','E','F'}; // list of all possible entries, in order
float angles[8] = {2.0, 1.0, 65.0, 64.0, 62.0, 58.0, 56.0, 54.0};  // list of all the angles starting from A to B


void loop() {
invalid:
  Serial.println("Type your label: ");
    
  while (Serial.available() == 0) {
  }
  
  String text = Serial.readString();
  text.toUpperCase();

 // String space;
 // space = ' ';
 // String cut;
 // cut = '%';
 // text = space + text + space;
 // Serial.println(text);
  

  int arrayIndex[text.length()] = {};  //check this later.  May be need to be -1?
  float cwDistance = 0.0;
  float ccwDistance = 0.0;

  for (int i = 0; i < text.length() - 1; i++) {
    for (int j = 0; j < arraylength; j++) {
       if (characters[j] == text[i]) {
        arrayIndex[i]=j;  //Correlates the character in the text to the index of that character in the characters array
        Serial.print("Array index: ");
        Serial.println(arrayIndex[i]);
      }  
       else if (j == (arraylength - 1)  && arrayIndex[i] == 0 && text[i] != '*') {  //kludgy way of determining if there are invalid characters.  
        //If you're in the last character of the characters[] array list AND the value is 0 (which can either be an * or invalid), AND the character is not an * -> then it must be invalid
        Serial.println("You've entered an invalid character.  Please try again.");
        goto invalid;
       }
    }
  }

//  Serial.println();
  
  for (int i = 0; i < text.length() - 1; i++) {
    Serial.print("Array index: ");
    Serial.println(arrayIndex[i]);
    }

  for (int i = 0; i < text.length() - 2; i++) {  //runs through input text letter by letter
    cwDistance = 0.0;
    ccwDistance = 0.0;
      Serial.print("Calculating distance from: ");
      Serial.print(arrayIndex[i]);
      Serial.print(text[i]);
      Serial.print(" to ");
      Serial.print(arrayIndex[i+1]);
      Serial.println(text[i+1]);
      //add an if for when it is the same letter
      if (arrayIndex[i+1] == arrayIndex[i]) {
        Serial.println("0 degrees");
      }
      
      else if (arrayIndex[i+1] > arrayIndex[i]) {  //if the next letter index is higher than the current letter index, add all angles forward
        for (int j = 0; j + arrayIndex[i] < arrayIndex[i+1]; j++) {
          cwDistance = cwDistance + angles[arrayIndex[i]+j];
          ccwDistance = 360.0 - cwDistance;
        }
          Serial.println(cwDistance);
          Serial.println(ccwDistance);
          Serial.print("The smaller distance is: ");
          Serial.println(min(cwDistance,ccwDistance));
      }
      
      else if (arrayIndex[i+1] < arrayIndex[i]) {  //if the next letter index is lower than the current letter index, add all angles backward
        for (int j = 0; arrayIndex[i] > arrayIndex[i+1] + j; j++) {
          ccwDistance = ccwDistance + angles[arrayIndex[i]-1-j];
          cwDistance = 360.0 - ccwDistance;
        }
          Serial.println(cwDistance);
          Serial.println(ccwDistance);
          Serial.print("The smaller distance is: ");
          Serial.println(min(cwDistance,ccwDistance));
      }

  }

    Serial.println();
    Serial.println(text);
  }
