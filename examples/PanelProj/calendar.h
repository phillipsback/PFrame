#ifndef __CALH__
#define __CALH__

#include <arduino.h>
#include "time.h"
#include "utils.h"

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

extern uint8_t MonthDays[];
extern const char* monthName[];
extern const char* nStr1[];
extern const char* nStr2[];

uint8_t  Remark   (struct tm Date, char* name);
uint16_t lYearDays(uint16_t y);                         // 傳回農曆 y年的總天數
uint16_t leapDays (uint16_t y);                         // 傳回農曆 y年閏月的天數
uint8_t  leapMonth(uint16_t y);                         // 傳回農曆 y年閏哪個月 1-12 , 沒閏傳回 0
uint8_t  monthDays(uint16_t y, uint8_t m);              // 傳回農曆 y年m月的總天數
uint8_t  solarDays(uint16_t y, uint8_t m);              // 傳回國曆 y年某m+1月的天數
String   cyclical (uint16_t num);                       // 傳入 offset 傳回干支, 0=甲子
String   lYear    (uint16_t y, uint8_t m);              // 傳入國曆y年m月 傳回農曆年
uint8_t  sTerm    (uint16_t y, uint8_t n);
LDATE_t  toLunar  (struct tm Date);
bool     isLeap   (uint16_t Year);

#endif
