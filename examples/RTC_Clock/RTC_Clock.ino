#include <PFrame.h>
#include <WiFi.h>
#include "time.h"
#include "Fonts/FreeSansBold80pt7b.h"

#define WAKEUP_MS 60*1000000

RTC_DATA_ATTR int wakes = 0;          // 喚醒次數
RTC_DATA_ATTR struct tm Last;

const char* ssid               = "chenHouse2.0";
const char* password           = "j5t2jj2p4zbr";
const char* ntpServer          = "pool.ntp.org";
const long  gmtOffset_sec      = 28800;
const int   daylightOffset_sec = 0;

uint32_t LastTime=0;
uint32_t ThisTime=0;

// every hour at minute 45 do a full ink display refresh
#define FULL_REFRESH_MINUTE (45)

void printTime(){
  struct tm timeinfo;
  getLocalTime(&timeinfo);
  if(wakes==0){
    Last = timeinfo;
  }else{
    M5.Ink.setPartialWindow(10, 85, 420, 120);
    M5.Ink.firstPage();
    do{
      M5.Ink.setCursor(10,200);
      M5.Ink.printf("%02d:%02d", 
                    Last.tm_hour,
                    Last.tm_min);
    }while(M5.Ink.nextPageBW()); 
  }
  M5.Ink.firstPage();
  do{
    M5.Ink.setCursor(10,200);
    M5.Ink.printf("%02d:%02d", 
                  timeinfo.tm_hour,
                  timeinfo.tm_min);
//    M5.Ink.printf("%4d/%2d/%2d %02d:%02d", 
//                  timeinfo.tm_year+1900,
//                  timeinfo.tm_mon+1,
//                  timeinfo.tm_mday,
//                  timeinfo.tm_hour,
//                  timeinfo.tm_min);
  }while(M5.Ink.nextPageBW()); 
  Last = timeinfo;
}

void getNTPTime()
{
    // Try to connect for 10 seconds
    uint32_t connect_timeout = millis() + 10000;

    Serial.printf("Connecting to %s ", ssid);
    WiFi.begin(ssid, password);
    while((WiFi.status() != WL_CONNECTED) && (millis() < connect_timeout))
    {
        delay(500);
        Serial.print(".");
    }
    Serial.println("Connected");

    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
    delay(1000);
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
}

void setup(){
  M5.begin();
  M5.Ink.setFont(&FreeSansBold80pt7b);
  getNTPTime();
  printTime();
  //LastTime = millis();
  Serial.printf("喚醒次數:%d\n", wakes);
  wakes++;
  delay(1000);
  Serial.println("進入睡眠 zzz");
  delay(1000);
  esp_sleep_enable_timer_wakeup(WAKEUP_MS);     // 啟用定時喚醒
  esp_deep_sleep_start();                       // 啟用深度睡眠
}

void loop()
{
  // ThisTime = millis();
  // if (ThisTime - LastTime> 60000){
  //   printTime();
  //   LastTime = ThisTime;
  // }
}
