#include <PFrame.h>

void setup() {
    M5.begin();
    
    M5.Ink.InitClib(GxEPD_BLACK, GxEPD_WHITE);
    do{
      M5.Ink.SetFx(FX_HOLLOW);
      M5.Ink.cSimPrint("姓名：",  2, 20, GxEPD_BLACK);
      M5.Ink.cSimPrint("陳進昇", 50, 20, GxEPD_RED);
    } while (M5.Ink.nextPage());
}

void loop() {

}
