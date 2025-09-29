#include <PFrame.h>

const char HelloWorld[] = "Hello! ";

void setup() {
    M5.begin();

    M5.Ink.setTextColor(GxEPD_RED);
    M5.Ink.setCursor(10, 20);
    M5.Ink.print(HelloWorld);
    while (M5.Ink.nextPage());
}

void loop() {

}
