#include <PFrame.h>
#include "dither.h"
#include "Img.h"

bool mode = false;
bool update;
IMG_t INC_Image = {.Img    = (uint16_t*)img, 
               .Width  = imgWidth,
               .Height = imgHeight};

void updateScreen(){
  procImg(0, 0, INC_Image, mode);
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
