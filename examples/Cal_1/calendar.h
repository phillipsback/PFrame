#ifndef __CALENDARH__
#define __CALENDARH__

#include <PFrame.h>
#include "time.h"
#include <stdio.h>
#include <math.h>
#include <Fonts/TomThumb.h>
#include "Fonts/FreeSansBold9pt7b.h"
#include "Fonts/FreeSansBold18pt7b.h"
#include "Fonts/FreeSansBold24pt7b.h"

typedef struct{
  uint16_t x;
  uint16_t y;
} POS_t;
typedef struct{
  uint8_t w;
  uint8_t h;
} PAD_t;
typedef struct{
  uint16_t Year;
  uint8_t  Month;
  uint8_t  Day;
  bool     isLeap;    // 為閏月
} LDATE_t;

typedef struct{
  char*  date;
  bool   holiday;
  String name;
} HOLIDAY_t;

void drawDashLine(POINT Start, POINT End, uint8_t width);
uint8_t  Remark(struct tm Date, char* name);
uint16_t lYearDays(uint16_t y);
uint16_t leapDays(uint16_t y);
uint8_t  leapMonth(uint16_t y);
uint8_t  monthDays(uint16_t y, uint8_t m);
uint8_t  solarDays(uint16_t y, uint8_t m);
String cyclical(uint16_t num);
String lYear(uint16_t y, uint8_t m);
uint8_t sTerm(uint16_t y, uint8_t n);
LDATE_t toLunar(struct tm Date);
bool isLeap(uint16_t Year);
void ShowCal(POS_t Pos, PAD_t Sz, struct tm tgr);
void NextDay();

#endif
