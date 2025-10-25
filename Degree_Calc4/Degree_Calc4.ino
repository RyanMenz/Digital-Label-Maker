void setup() {
  Serial.begin(9600);
}

int arraylength = 6; // set to the total number of characters in the char array below, characters[]
char characters[] = {'A','B','C','D','E','F'}; // list of all possible entries, in order
float angles[6] = {66.0, 64.0, 62.0, 58.0, 56.0, 54.0};  // list of all the angles starting from A to B


void loop() {

  Serial.println("Type your label: ");
    
  while (Serial.available() == 0) {
  }
  
  String text = Serial.readString();
  text.toUpperCase();

  int arrayIndex[text.length()] = {};  //check this later.  May be need to be -1?
  float cwDistance = 0.0;
  float ccwDistance = 0.0;

  for (int i = 0; i < text.length() - 1; i++) {
    for (int j = 0; j < arraylength; j++) {
       if (characters[j] == text[i]) {
        arrayIndex[i]=j;  //Correlates the character in the text to the index of that character in the characters array
     //   Serial.print("Array index: ");
     //   Serial.println(arrayIndex[i]);
      }  
    }
  }

//  Serial.println();
  
  for (int i = 0; i < text.length() - 1; i++) {
    Serial.print("Array index: ");
    Serial.println(arrayIndex[i]);
    }

  for (int i = 0; i < text.length() - 1; i++) {  //runs through input text letter by letter
    cwDistance = 0.0;
    ccwDistance = 0.0;
      Serial.print("Calculating distance from: ");
      Serial.print(arrayIndex[i]);
      Serial.print(text[i]);
      Serial.print(" to ");
      Serial.print(arrayIndex[i+1]);
      Serial.println(text[i+1]);
      //add an if for when it is the same letter
      if (arrayIndex[i+1] > arrayIndex[i]) {  //if the next letter index is higher than the current letter index, add all angles forward
        cwDistance = cwDistance + (angles[arrayIndex[i]]/2.0);  //adds half of the first angle
      Serial.print("First half distance is: ");
      Serial.println(cwDistance);
        for (int j = 1; j + arrayIndex[i] < arrayIndex[i+1] - 1; j++) {  //adds the full amount of all the intermediate angles
          cwDistance = cwDistance + angles[arrayIndex[i]+j];
          Serial.print("First half distance plus intermediate is: ");
          Serial.println(cwDistance);
        }
        cwDistance = cwDistance + (angles[arrayIndex[i+1]]/2.0);  // adds half of the last angle
        Serial.print("First final distance is: ");
        Serial.println(cwDistance);
        ccwDistance = 360.0 - cwDistance;   //calculates the distance going the other direction
          Serial.println(cwDistance);
          Serial.println(ccwDistance);
          Serial.print("The smaller distance is: ");
          Serial.println(min(cwDistance,ccwDistance));
      }

  }

    Serial.println();
    Serial.println(text);
  }



// add a character to beginning and end of String  (space and cut symbol)
//https://forum.arduino.cc/t/how-to-add-elements-at-the-beginning-of-a-string-similar-to-js-unshift/632241
