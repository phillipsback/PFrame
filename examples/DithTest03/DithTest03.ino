#include <PFrame.h>
#include "dither.h"
#include "Img.h"

bool mode = false;
bool update;
IMG_t Koike = {.Img    = koike, 
               .Width  = koikeWidth,
               .Height = koikeHeight};

void updateScreen(){
  procImg(30, 30, Koike, mode);
  M5.Ink.refresh();
}

void setup() {
    M5.begin();
    update=true;   
}

void loop() {
  M5.update();
  if(update){
    updateScreen();
    update=false;
    mode=!mode;
  }
  if(M5.BtnA.wasPressed()){
    Serial.println("pressed");
    update=true;    
  }
}
