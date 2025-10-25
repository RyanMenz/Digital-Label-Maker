void setup() {
  Serial.begin(9600);
}

int arraylength = 48; // set to the total number of characters in the char array below, characters[]
char characters[] = {'*','A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z','\'','"','!','#','$','1','2','3','4','5','6','7','8','9','0','.',',','-','/','@',' '}; // list of all possible entries, in order
float angles[48] = {17.27, 6.63, 6.61, 6.52, 6.64, 6.60, 6.64, 6.51, 6.58, 6.59, 6.52, 6.60, 6.66, 6.58, 6.65, 6.48, 6.70, 6.66, 6.73, 6.66, 6.68, 6.69, 6.61, 6.90, 6.75, 6.78, 7.29, 9.37, 9.62, 8.98, 8.85, 6.83, 7.19, 7.07, 7.00, 7.18, 7.08, 7.12, 7.12, 7.05, 7.20, 7.23, 7.48, 6.76, 7.51, 8.93, 6.67, 17.23};  // list of all the angles starting from A to B


void loop() {
invalid:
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

  Serial.print("Spin  ");
  Serial.print(-angles[arraylength-1]);
  Serial.println(" degrees.");
  Serial.println("Clamp");

  for (int i = 0; i < text.length() - 2; i++) {  //runs through input text letter by letter
    cwDistance = 0.0;
    ccwDistance = 0.0;

      if (arrayIndex[i+1] == arrayIndex[i]) {
        Serial.println("Spin 0 degrees");
        Serial.println("Clamp");
      }
      
      else if (arrayIndex[i+1] > arrayIndex[i]) {  //if the next letter index is higher than the current letter index, add all angles forward
        for (int j = 0; j + arrayIndex[i] < arrayIndex[i+1]; j++) {
          cwDistance = cwDistance + angles[arrayIndex[i]+j];
          ccwDistance = 360.0 - cwDistance;
        }
          if (min(cwDistance,ccwDistance) == cwDistance) {
            Serial.print("Spin ");
            Serial.print(cwDistance);
            Serial.println(" degrees.");
            Serial.println("Clamp");
          }
          else {
            Serial.print("Spin ");
            Serial.print(ccwDistance*(-1));
            Serial.println(" degrees.");
            Serial.println("Clamp");
          }
      }
      
      else if (arrayIndex[i+1] < arrayIndex[i]) {  //if the next letter index is lower than the current letter index, add all angles backward
        for (int j = 0; arrayIndex[i] > arrayIndex[i+1] + j; j++) {
          ccwDistance = ccwDistance + angles[arrayIndex[i]-1-j];
          cwDistance = 360.0 - ccwDistance;
        }
          if (min(cwDistance,ccwDistance) == cwDistance) {
            Serial.print("Spin ");
            Serial.print(cwDistance);
            Serial.println(" degrees.");
            Serial.println("Clamp");
          }
          else {
            Serial.print("Spin ");
            Serial.print(ccwDistance*(-1));
            Serial.println(" degrees.");
            Serial.println("Clamp");
          }
      }
    }
    Serial.println();
  }
