#ifndef _PFRAME_H_
#define _PFRAME_H_

//#include <Arduino.h>
#include "utility/config.h"
#include <GxEPD2_3C.h>
#include "utility/Display.h"
#include "utility/Button.h"
#include <Fonts/FreeSans9pt7b.h>

class PFrame
{
public:
    PFrame();
    ~PFrame();

    int begin(bool InkEnable = true, bool wireEnable = false);
    void update();

	Display Ink{GxEPD2_750c_Z08(INK_SPI_SS, INK_SPI_DC, INK_SPI_RST, INK_SPI_BUSY)};

    #define DEBOUNCE_MS 10
    Button BtnA = Button( BUTTON_A_PIN, false, DEBOUNCE_MS);
    Button BtnB = Button( BUTTON_B_PIN, false, DEBOUNCE_MS);
    Button BtnC = Button( BUTTON_C_PIN, false, DEBOUNCE_MS);

};

extern PFrame M5;


#endif