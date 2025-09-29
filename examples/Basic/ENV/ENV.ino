#include <PFrame.h>
#include "SHT3X.h"

SHT3X sht30;

float tmp      = 0.0;
float hum      = 0.0;

void setup() {
    M5.begin(true, true); 
    M5.Ink.InitClib(GxEPD_BLACK, GxEPD_WHITE);
    M5.Ink.clear();
    sht30.get();
    tmp = sht30.cTemp; 
    hum = sht30.humidity;
    M5.Ink.setCursor(0, 20);
    M5.Ink.printf("Temp: %2.1f  \r\nHumi: %2.0f%%",  tmp, hum);
    while (M5.Ink.nextPage());
}

void loop() {

}
