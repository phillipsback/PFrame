#include <PFrame.h>
#include "calendar.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include "Fonts/FreeSansBold80pt7b.h"

#define WAKEUP_MS 60*1000000

const char* ssid               = "chenHouse2.0";
const char* password           = "j5t2jj2p4zbr";
const char* ntpServer          = "pool.ntp.org";
const long  gmtOffset_sec      = 28800;
const int   daylightOffset_sec = 0;

RTC_DATA_ATTR int wakes = 0;          // 喚醒次數
RTC_DATA_ATTR struct tm Last;

extern struct tm gToday;                   // 取得今天日期

void printTime(){
  struct tm timeinfo;
  getLocalTime(&timeinfo);
  if(wakes==0){
    Last = timeinfo;
  }else{
    M5.Ink.setPartialWindow(10, 85, 400, 120);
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

HTTPClient http;
void getWeatherData(){
  String strLink=String("https://opendata.cwa.gov.tw/api/v1/rest/datastore/");

  strLink += "F-D0047-071";    strLink += "?";
  strLink += "Authorization="; strLink += "CWB-5676E533-A873-4FC7-8FF3-13F5C83EAF5E" ; strLink += "&";
  strLink += "format=JSON&=" ; 
  strLink += "LocationName=" ; strLink += "板橋區"                                    ; strLink += "&";
  strLink += "ElementName="  ; strLink += "Temperature"                              ; strLink += "&";
  strLink += "sort=time" ; 
  Serial.println(strLink.c_str());
  http.begin(strLink.c_str());
  int httpCode = http.GET();
  if(httpCode == HTTP_CODE_OK){
    String getData = http.getString();
    Serial.println(getData.c_str());
//      JsonDocument filter;
//      filter["records"]["locations"][0]["locationsName"] = true;                                                                // 新北市
//      filter["records"]["locations"][0]["location"][0]["locationName"] = true;                                                  // 板橋區
//      filter["records"]["locations"][0]["location"][0]["weatherElement"][0]["time"][0]["startTime"] = true;                     // 開始時間
//      filter["records"]["locations"][0]["location"][0]["weatherElement"][0]["time"][0]["elementValue"][0]["value"] = true;      // 溫度
//      deserializeJson(doc, getData, DeserializationOption::Filter(filter),  DeserializationOption::NestingLimit(12));
//      //serializeJsonPretty(doc, Serial);
//      obj = doc.as<JsonObject>();
    }
    http.end();
}

void setup() {
    M5.begin();
    M5.Ink.InitClib(GxEPD_BLACK, GxEPD_WHITE);

    onLine();
    getNTPTime();
    //getWeatherData();
    offLine();
    if (wakes==0){    
      POS_t Pos      = {430, 20};
      PAD_t CellSize = {50, 60}; 

      M5.Ink.firstPage();
      do{
        ShowCal(Pos, CellSize, gToday);
      }while(M5.Ink.nextPage());
      
    }
    wakes++;
    if(gToday.tm_hour==23 && gToday.tm_min==59){
      wakes=0;
    }
    
    M5.Ink.setFont(&FreeSansBold80pt7b);
    printTime();
    esp_sleep_enable_timer_wakeup(WAKEUP_MS);     // 啟用定時喚醒
    esp_deep_sleep_start();                       // 啟用深度睡眠
}

void loop() {

  delay(500);
}
