#include <PFrame.h>
#include "Img.h"

void setup() {
    M5.begin();
    
  IMG_t Image = {.Img    = img, 
                 .Width  = imgWidth,
                 .Height = imgHeight};
    M5.Ink.procImg(0, 0, Image, false);
    M5.Ink.refresh();
}

void loop() {
  delay(3000);
}
