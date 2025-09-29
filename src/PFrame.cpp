#include "PFrame.h"

PFrame::PFrame()
{
	
}

PFrame::~PFrame()
{
}

int PFrame::begin(bool InkEnable, bool wireEnable)
{

    Serial.begin(115200);
    Serial.printf("initializing.....OK\n");

    if (wireEnable)
    {
        Wire.begin(21, 22, 100000UL);
    }

    if (InkEnable)
    {
		//Ink = GxEPD2_750c_Z08(INK_SPI_SS, INK_SPI_DC, INK_SPI_RST, INK_SPI_BUSY);
		Ink.begin();
		Ink.init(115200, true, 2, false); // USE THIS for Waveshare boards with "clever" reset circuit, 2ms reset pulse
		Ink.setRotation(0);
		Ink.setTextColor(GxEPD_BLACK);
		Ink.fillScreen(GxEPD_WHITE);
		Ink.setFont(&FreeSans9pt7b);
		Ink.setCursor(0, 20);
    }

    return 0;
}

void PFrame::update()
{
    BtnA.read();
    BtnB.read();
    BtnC.read();
}

PFrame M5;