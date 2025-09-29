#include <PFrame.h>
#include "srvr.h" 

void setup() {
    M5.begin();
    Srvr__setup();
}

void loop() {
    Srvr__loop();
}
