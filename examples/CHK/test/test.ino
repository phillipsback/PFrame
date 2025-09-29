#include "PFrame.h"
#include <Fonts/FreeSerif9pt7b.h>

void setup() {
  M5.begin();
  M5.Ink.setFont(&FreeSerif9pt7b);
  M5.Ink.InitClib(GxEPD_BLACK, GxEPD_WHITE);
  M5.Ink.firstPage();
  M5.Ink.drawLine(20,20, 50,50, GxEPD_BLACK);
  M5.Ink.setTextColor(GxEPD_BLACK);
  M5.Ink.setCursor(3, 10);
  M5.Ink.print("test lines");
  M5.Ink.cSimPrint("陳進昇", 40, 40);
  M5.Ink.drawArc(350, 50, -225, 45, 40, 10, GxEPD_BLACK);
  M5.Ink.fillArc(350, 50, -225, -45, 40, 10, GxEPD_BLACK);
  M5.Ink.display();
  M5.Ink.powerOff();
}

void loop() {

}
