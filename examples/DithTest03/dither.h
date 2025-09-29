#ifndef __DITHERH__
#define __DITHERH__

#include <arduino.h>
#include <PFrame.h>

extern uint8_t Buf_Scr[2][100];

#define scrW 800
#define scrH 480

//typedef union{
//  uint16_t Val;
//  struct{
//    uint16_t B:5;
//    uint16_t G:6;
//    uint16_t R:5;
//  };
//} COLOR16_t;
//typedef union{
//  uint8_t Val;
//  struct{
//    uint8_t d7:1;
//    uint8_t d6:1;
//    uint8_t d5:1;
//    uint8_t d4:1;
//    uint8_t d3:1;
//    uint8_t d2:1;
//    uint8_t d1:1;
//    uint8_t d0:1;
//  };
//} COLOR8_t;
//typedef struct{
//  const uint16_t* Img;
//  const uint16_t  Width;
//  const uint16_t  Height;
//} IMG_t;

void     procImg(int x, int y, IMG_t Image, bool isLv);

#endif
