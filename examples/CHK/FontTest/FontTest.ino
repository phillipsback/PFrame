#include <PFrame.h>
#include "Fonts/FreeMono9pt7b.h"
#include "Fonts/FreeMonoBold9pt7b.h"
#include "Fonts/FreeMonoBoldOblique9pt7b.h"
#include "Fonts/FreeMonoOblique9pt7b.h"
#include "Fonts/FreeSans9pt7b.h"
#include "Fonts/FreeSansBold9pt7b.h"

#include "Fonts/FreeSansBoldOblique9pt7b.h"
#include "Fonts/FreeSansOblique9pt7b.h"
#include "Fonts/FreeSerif9pt7b.h"
#include "Fonts/FreeSerifBold9pt7b.h"
#include "Fonts/FreeSerifBoldItalic9pt7b.h"
#include "Fonts/FreeSerifItalic9pt7b.h"

#include "Fonts/Org_01.h"
#include "Fonts/Picopixel.h"
#include "Fonts/Tiny3x3a2pt7b.h"
#include "Fonts/TomThumb.h"

void setup() {
  M5.begin();
  M5.Ink.firstPage();
  do{    
    M5.Ink.setFont(&FreeMono9pt7b);
    M5.Ink.setCursor(10,20);
    M5.Ink.print("FreeMono9pt7b");
    
    M5.Ink.setFont(&FreeMonoBold9pt7b);
    M5.Ink.setCursor(10,40);
    M5.Ink.print("FreeMonoBold9pt7b");
    
    M5.Ink.setFont(&FreeMonoBoldOblique9pt7b);
    M5.Ink.setCursor(10,60);
    M5.Ink.print("FreeMonoBold9pt7b");
  
    M5.Ink.setFont(&FreeMonoOblique9pt7b);
    M5.Ink.setCursor(10,80);
    M5.Ink.print("FreeMonoOblique9pt7b");
    
    M5.Ink.setFont(&FreeSans9pt7b);
    M5.Ink.setCursor(10,100);
    M5.Ink.print("FreeSans9pt7b");
    
    M5.Ink.setFont(&FreeSansBold9pt7b);
    M5.Ink.setCursor(10,120);
    M5.Ink.print("FreeSansBold9pt7b");
  
    M5.Ink.setFont(&FreeSansBoldOblique9pt7b);
    M5.Ink.setCursor(10,140);
    M5.Ink.print("FreeSansBoldOblique9pt7b");
    
    M5.Ink.setFont(&FreeSansOblique9pt7b);
    M5.Ink.setCursor(10,160);
    M5.Ink.print("FreeSansOblique9pt7b");
    
    M5.Ink.setFont(&FreeSerif9pt7b);
    M5.Ink.setCursor(10,180);
    M5.Ink.print("FreeSerif9pt7b");
  
    M5.Ink.setFont(&FreeSerifBold9pt7b);
    M5.Ink.setCursor(10,200);
    M5.Ink.print("FreeSerifBold9pt7b");
    
    M5.Ink.setFont(&FreeSerifBoldItalic9pt7b);
    M5.Ink.setCursor(10,220);
    M5.Ink.print("FreeSerifBoldItalic9pt7b");
    
    M5.Ink.setFont(&FreeSerifItalic9pt7b);
    M5.Ink.setCursor(10,240);
    M5.Ink.print("FreeSerifItalic9pt7b");

    M5.Ink.setFont(&Org_01);
    M5.Ink.setCursor(10,260);
    M5.Ink.print("Org_01");
    
    M5.Ink.setFont(&Picopixel);
    M5.Ink.setCursor(10,280);
    M5.Ink.print("Picopixel");
    
    M5.Ink.setFont(&Tiny3x3a2pt7b);
    M5.Ink.setCursor(10,300);
    M5.Ink.print("Tiny3x3a2pt7b");
  
    M5.Ink.setFont(&TomThumb);
    M5.Ink.setCursor(10,320);
    M5.Ink.print("TomThumb");
  }while(M5.Ink.nextPage());
}

void loop() {

}
