#include <PFrame.h>
#include <Fonts/FreeMonoBold9pt7b.h>

void setup(){
  M5.begin();

  helloWorld();                     delay(1000);
  M5.Ink.end();
}

void loop()
{
}

const char HelloWorld[] = "Hello World!";

void helloWorld(){
  int16_t  tbx, tby; 
  uint16_t tbw, tbh;
  
  M5.Ink.setFont(&FreeMonoBold9pt7b);
  M5.Ink.setTextColor(GxEPD_BLACK);
  
  M5.Ink.getTextBounds(HelloWorld, 0, 0, &tbx, &tby, &tbw, &tbh);
  // center bounding box by transposition of origin:
  uint16_t x = ((M5.Ink.width()  - tbw) / 2) - tbx;
  uint16_t y = ((M5.Ink.height() - tbh) / 2) - tby;

  M5.Ink.firstPage();
  do{
    M5.Ink.fillScreen(GxEPD_WHITE);
    M5.Ink.setCursor(x, y);
    M5.Ink.print("test");
  }while (M5.Ink.nextPage());

  delay(2000);

  M5.Ink.setPartialWindow(x-tbw, y-tbh, tbw*2, tbh*2);
  M5.Ink.firstPage();
  do{
    M5.Ink.setCursor(x, y);
    M5.Ink.print(HelloWorld);
  }while (M5.Ink.nextPageBW());
  
}
