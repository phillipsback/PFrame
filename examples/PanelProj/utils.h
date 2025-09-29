#ifndef __UTILS__
#define __UTILS__

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <vector>
#include <map>
#include <math.h>

typedef struct{
  uint16_t x;
  uint16_t y;
} POS_t;
typedef struct{
  uint16_t w;
  uint16_t h;
} PAD_t;

typedef struct{
  uint16_t x;
  uint16_t y;
  uint16_t w;
  uint16_t h;
} AREA_t;

extern int Yr;
extern int Mh;
extern int Dy;
extern std::map<String, int> DayTemp;
extern std::map<String, int> NitTemp;
extern std::vector<int> Humid;
extern std::vector<int> RainProp;
extern struct tm gToday;
extern String cityInfo;

void getNTPTime(const char* ssid, const char* password);
void updateData();
void parseDate(const char* dateStr, int RVal, int TVal, int HVal);
void NextDay(int& Yr, int&Mh, int& Dy);
void getList();
void getLocate();
void getWeatherData();

#endif
