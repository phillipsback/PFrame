#include <PFrame.h>
#include <Fonts/TomThumb.h>

void setup() {
  M5.begin();
  M5.Ink.setFont(&TomThumb);
  M5.Ink.InitClib(GxEPD_BLACK, GxEPD_WHITE);
  M5.Ink.drawLine(20,20,50,50,0);
  M5.Ink.setTextColor(GxEPD_BLACK);
  M5.Ink.setCursor(3, 10);
  M5.Ink.print("test lines");
  M5.Ink.cSimPrint("陳進昇", 40, 40);
  M5.Ink.fillArc(200, 100, -225, 45, 80, 20, GxEPD_BLACK);
  M5.Ink.fillArc(200, 100, -223, 0 , 80, 16, GxEPD_RED);
  M5.Ink.fillArc(100, 100, 0, 120, 80, 5, GxEPD_BLACK);
  //M5.Ink.fillArc(100, 100, 0, 16, 50, 50, 4, 0);
  M5.Ink.update();
}

void loop() {

}
