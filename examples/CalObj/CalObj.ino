#include <PFrame.h>
#include "calendar.h"
#include "OWA.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include "Fonts/FreeSansBold80pt7b.h"
//#include "Fonts/TomThumb.h"
#include "Fonts/FreeSans9pt7b.h"

#define WAKEUP_MS 60*1000000

const char* ssid               = "chenHouse2.0";
const char* password           = "j5t2jj2p4zbr";
const char* ntpServer          = "pool.ntp.org";
const long  gmtOffset_sec      = 28800;
const int   daylightOffset_sec = 0;

RTC_DATA_ATTR int wakes = 0;          // 喚醒次數
RTC_DATA_ATTR struct tm Last;
OWATW owa = OWATW("CWB-5676E533-A873-4FC7-8FF3-13F5C83EAF5E");

extern struct tm gToday;                   // 取得今天日期

void printTime(){
  struct tm timeinfo;

  M5.Ink.setFont(&FreeSansBold80pt7b);
  getLocalTime(&timeinfo);
  M5.Ink.setPartialWindow(10, 65, 400, 120);
  if(wakes==0){
    Last = timeinfo;
  }else{
    M5.Ink.firstPage();
    do{
      M5.Ink.setCursor(10,180);
      M5.Ink.printf("%02d:%02d", 
                    Last.tm_hour,
                    Last.tm_min);
    }while(M5.Ink.nextPageBW()); 
  }
  M5.Ink.firstPage();
  do{
    M5.Ink.setCursor(10,180);
    M5.Ink.printf("%02d:%02d", 
                  timeinfo.tm_hour,
                  timeinfo.tm_min);
  }while(M5.Ink.nextPageBW()); 
  Last = timeinfo;
}

void getNTPTime(){
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
    delay(1000);
    getLocalTime(&gToday);
    delay(1000);
    Serial.printf("%4d/%2d/%2d %2d:%2d %2d\n", 
                  gToday.tm_year+1900,
                  gToday.tm_mon+1,
                  gToday.tm_mday,
                  gToday.tm_hour,
                  gToday.tm_min, 
                  gToday.tm_wday);
}
void onLine(){
    uint32_t connect_timeout = millis() + 10000;
    WiFi.begin(ssid, password);
    while((WiFi.status() != WL_CONNECTED) && (millis() < connect_timeout))
    {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nConnected");
}
void offLine(){
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
}

void drawDashLine(POINT Start, POINT End, uint8_t width){
  double s = (End.y-Start.y) / (End.x-Start.x);
  double l = sqrt((End.y-Start.y)*(End.y-Start.y) + (End.x-Start.x)*(End.x-Start.x));
  double dx= width*(End.x-Start.x)/l;
  int x1=Start.x, y1=Start.y, x2, y2;
  bool draw=true;

  do{
    x2=x1+dx;
    y2=y1+dx*s;
    if(draw){
      M5.Ink.drawLine(x1, y1, x2, y2, 0);
    }
    x1=x2;
    y1=y2;
    draw=!draw;
  }while(x1<End.x);
}

void drawChart(OWATW &owa, uint16_t x, uint16_t y, uint16_t W, uint16_t H){
  struct tm timeinfo;
  char key[32];
  int valHTemp[2][2];
  int valTemp[2][2];
  int valHumid[2][2];
  int valRainP[2][2];
  uint8_t numHTemp=0;
  uint8_t numTemp=0;
  uint8_t numHumid=0;
  uint8_t numRainP=0;

  uint16_t Seg=3;
  getLocalTime(&timeinfo);

  uint16_t Year  = timeinfo.tm_year+1900;
  uint8_t  Month = timeinfo.tm_mon+1;
  uint8_t  Day   = timeinfo.tm_mday;

  float Scale = H/(owa.MaxTemp+1 - owa.MinTemp+1);
  float PScale= H/100.0;
  //Serial.printf("Min:%d, Max:%d\n", owa.MaxTemp, owa.MinTemp);
  //M5.Ink.drawRect(x, y, W, H,   GxEPD_BLACK);
  M5.Ink.drawLine(x  ,y    ,x   ,y+H  , GxEPD_BLACK);
  M5.Ink.drawLine(x-1,y    ,x-1 ,y+H  , GxEPD_BLACK);
  M5.Ink.drawLine(x  ,y+H  ,x+W ,y+H  , GxEPD_BLACK);
  M5.Ink.drawLine(x-1,y+H+1,x+W ,y+H+1, GxEPD_BLACK);

  uint8_t Step = ((owa.MaxTemp-owa.MinTemp)>5)? 2: 1;

  //M5.Ink.setFont(&TomThumb);
  M5.Ink.setFont(&FreeSans9pt7b);
  for (int seg=owa.MinTemp; seg<owa.MaxTemp+1; seg+=Step){
    drawDashLine((POINT){x  , int(y+H-Scale*(seg-owa.MinTemp+1))}, (POINT){W+x-1  , int(y+H-Scale*(seg-owa.MinTemp+1))}, 5);
    //M5.Ink.drawLine(x  , int(y+H-Scale*(seg-owa.MinTemp+1))  , W+x-1  , int(y+H-Scale*(seg-owa.MinTemp+1))  , GxEPD_BLACK);
    M5.Ink.setCursor(x-23, int(y+H-Scale*(seg-owa.MinTemp+1))+4);
    M5.Ink.printf("%d", seg);
  }
  for(int d=0;d<7;d++){
    M5.Ink.setCursor(Seg+10+x,y+H+13);
    //M5.Ink.printf("%d/%d", Month, Day);
    M5.Ink.printf("%2d", Day);
    for(int t=0;t<23;t+=3){
      sprintf(key,"%04d-%02d-%02dT%02d",Year, Month, Day, t);
      auto h = owa.mapHumid.find(key);
      if(h != owa.mapHumid.end()){
        valHumid[numHumid  ][1]=h->second;
        valHumid[numHumid++][0]=Seg;
        Serial.printf("Humidty.%s : %02d ％\n", key, h->second);
        if(numHumid>1){
          M5.Ink.drawLine(valHumid[0][0]+x, y+H-valHumid[0][1]*PScale-1, valHumid[1][0]+x, y+H-valHumid[1][1]*PScale, GxEPD_RED);
          valHumid[0][0]=valHumid[1][0];
          valHumid[0][1]=valHumid[1][1];
          numHumid--;
        }
      }  
      auto RP = owa.mapRainP.find(key);
      if(RP != owa.mapRainP.end()){
        valRainP[numRainP][1]=RP->second;
        valRainP[numRainP][0]=Seg;
        Serial.printf("Rain per. %s : %02d ％\n", key, RP->second);
        M5.Ink.fillRect(Seg+x-2, (y+H-valRainP[0][1]*PScale-1), 4, valRainP[0][1]*PScale, GxEPD_RED);
      }
      auto at = owa.mapTemp.find(key);
      if(at != owa.mapTemp.end()){
        valTemp[numTemp  ][1]=at->second;
        valTemp[numTemp++][0]=Seg;
        Serial.printf("Avg Temp.%s : %02d ℃\n", key, at->second);
        if(numTemp>1){
          M5.Ink.drawLine(valTemp[0][0]+x  , int(y+H-Scale*(valTemp[0][1]-owa.MinTemp+1))  , valTemp[1][0]+x  , int(y+H-Scale*(valTemp[1][1]-owa.MinTemp+1))  , GxEPD_BLACK);
          M5.Ink.drawLine(valTemp[0][0]+x-1, int(y+H-Scale*(valTemp[0][1]-owa.MinTemp+1))  , valTemp[1][0]+x-1, int(y+H-Scale*(valTemp[1][1]-owa.MinTemp+1))  , GxEPD_BLACK);
          M5.Ink.drawLine(valTemp[0][0]+x  , int(y+H-Scale*(valTemp[0][1]-owa.MinTemp+1))-1, valTemp[1][0]+x  , int(y+H-Scale*(valTemp[1][1]-owa.MinTemp+1))-1, GxEPD_BLACK);
          valTemp[0][0]=valTemp[1][0];
          valTemp[0][1]=valTemp[1][1];
          numTemp--;
        }
      }
      Seg+=6;
    }
    NextDay(Year, Month, Day);
  }
}

void getWeatherData(){
  owa.setLocat("新北市");
  owa.MaxTemp=0;
  owa.MinTemp=99;
  owa.AvgTemp();
  owa.Temp();
  owa.RainProb12();
  owa.RainProb3();
  owa.AvgHumd();
}

void setup() {
  struct tm timeinfo;
  M5.begin();
  M5.Ink.InitClib(GxEPD_BLACK, GxEPD_WHITE);
  
  onLine();
  getNTPTime();
 
  if (((gToday.tm_min==0)&&(gToday.tm_hour%6)==0) || (wakes==0)){
    getWeatherData();
  }
  if (wakes==0){ 
    POS_t Pos      = {430, 20};
    PAD_t CellSize = {50, 60}; 
    getLocalTime(&timeinfo);     
    M5.Ink.firstPage();
    do{
      ShowCal(Pos, CellSize, gToday);
      M5.Ink.setTextColor(GxEPD_BLACK);
      drawChart(owa, 40, 250, 360, 200);
      M5.Ink.setFont(&FreeSansBold80pt7b);
      M5.Ink.setCursor(10,180);
      M5.Ink.printf("%02d:%02d", 
                timeinfo.tm_hour,
                timeinfo.tm_min);  
      Serial.printf("%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min);      
    }while(M5.Ink.nextPage());
    Last = timeinfo;
  }else{
    printTime();
  }
  wakes++;
  if(gToday.tm_hour==23 && gToday.tm_min==59){
    wakes=0;
  }
  
  offLine();
  esp_sleep_enable_timer_wakeup(WAKEUP_MS);     // 啟用定時喚醒
  esp_deep_sleep_start();                       // 啟用深度睡眠
}

void loop() {
  delay(500);
}
