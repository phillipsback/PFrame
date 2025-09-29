#include <PFrame.h>

void setup() {
  M5.begin();

  String testOne = String(13);
  String testTwo;
  String testThree = String("This is a test.");

  testTwo = "13";

  Serial.print(testThree.charAt(7));
  Serial.print(testOne.c_str());
  Serial.print(testOne.compareTo(testTwo));
}

void loop() {
  // put your main code here, to run repeatedly:

}
