#include <PFrame.h>
#include "Fonts/FreeSansBold24pt7b.h"
void setup(){
  int i=0;
  M5.begin();

  M5.Ink.firstPage();
  do
  {
    M5.Ink.fillScreen(GxEPD_WHITE);
    M5.Ink.setCursor(20, 20);
    M5.Ink.print("READY");
  }while (M5.Ink.nextPage());

  delay(1000);
  
  for(int i=0; i<10; i++){
    double Val = 123.9;
    Val += (double)i;
    helloValue(Val, 1);
    delay(3000);
  }
  M5.Ink.powerOff();
}

void loop()
{
}

void helloValue(double v, int digits)
{
  char Str[16];
  int16_t tbx, tby;
  uint16_t tbw, tbh;
  uint16_t x=20, y=80;

  sprintf(Str,"%3.3f\n", v);
  M5.Ink.setFont(&FreeSansBold24pt7b);
  M5.Ink.setTextColor(GxEPD_BLACK);
  M5.Ink.getTextBounds(Str, 0, 0, &tbx, &tby, &tbw, &tbh);
  M5.Ink.setPartialWindow(tbx+x, tby+y, tbw, tbh);
  M5.Ink.firstPage();
  do
  {
    delay(100);
    M5.Ink.setCursor(x, y);
    M5.Ink.print(Str);
  }while(M5.Ink.nextPageBW());
  
}
