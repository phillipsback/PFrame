#ifndef _BMPH_
#define _BMPH_

#include <arduino.h>

typedef union{
  uint8_t Buf[14];
  struct{
    uint16_t Type;
    uint32_t Size;
    uint16_t Res1;
    uint16_t Res2;
    uint32_t Offset;
  };
} BMPHEADER_t;

typedef union{
  uint8_t Buf[40];
  struct{
    uint32_t Size;
    uint32_t Width;
    uint32_t Height;
    uint16_t Plane;
    uint16_t BitCount;
    uint32_t Comp;
    uint32_t SizeImg;
    uint32_t xPPM;
    uint32_t yPPM;
    uint32_t PalNum;
    uint32_t PalImp;
  };
} BMPINFO_t;

typedef union{
  uint8_t Val[4];
  struct{
    uint8_t R;
    uint8_t G;
    uint8_t B;
    uint8_t Dummy;
  };
} COLOR24_t;

#endif
