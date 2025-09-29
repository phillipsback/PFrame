#include <PFrame.h>

void ButtonTest(char* str) {
    M5.Ink.clear();
    M5.Ink.setCursor(15, 59);
    M5.Ink.print(str);
    delay(2000);
}

void setup() {
    M5.begin();
    M5.Ink.clear();
    delay(1000);
    M5.Ink.firstPage();
    do{
      M5.Ink.setCursor(30, 20);
      M5.Ink.print("Hello World");
      M5.Ink.drawLine(5,32,195,32,0);
    }while (M5.Ink.nextPage());
    //M5.Ink.powerDown();

}
void loop() {
    M5.update();

    if (M5.BtnA.wasPressed()){
        Serial.print("A");
    }
    if (M5.BtnB.wasPressed()){
        Serial.print("B");
    }
    if (M5.BtnC.wasPressed()){
        Serial.print("C");
    }

}
