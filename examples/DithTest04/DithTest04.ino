#include <PFrame.h>
#include "Img.h"

bool mode = false;
bool update;
IMG_t Koike1 = {.Img   = koike, 
               .Width  = koikeWidth,
               .Height = koikeHeight};
// IMG_t Koike2 = {.Img   = img, 
//                .Width  = imgWidth,
//                .Height = imgHeight};

void updateScreen(){
  // if(mode){
     M5.Ink.procImg(30, 30, Koike1, false);
  // }else{
  //  M5.Ink.procImg( 0,  0, Koike2, false);
  // }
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
