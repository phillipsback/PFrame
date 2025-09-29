#ifndef __OWATWH__
#define __OWATWH__

#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Arduino.h>
#include <stdio.h>
#include <WiFi.h>
#include <map>
#include "time.h"

typedef struct APIPARAM_t{
  char* Service;
  char* Element;
  char* Seg;
  char* keyName;
  char* tgrEle;
} APIPARAM_t;

class OWATW{
  private:
    String URL;
    String Auth;
    String Service;
    String ele;
    String locate;
    HTTPClient http;
  public:
    OWATW(const char* auth);
    void   setService(const char* svc);
    void   setLocat(const char* loc);
    void   setElmt(const char* Elmt);
    void   getDateTime(String strData, uint8_t &Dt, uint8_t &Tm);
    String getLinkStr();
    void   DataRequest(uint8_t fid);
    //void   TempBound(struct tm today);
    void   HighTemp();
    void   AvgTemp();
    void   Temp();
    void   RainProb12();
    void   RainProb3();
    void   AvgHumd();
    std::map<String, int> mapHTemp;
    std::map<String, int> mapTemp;
    std::map<String, int> mapHumid;
    std::map<String, int> mapRainP;
    uint8_t MaxTemp;
    uint8_t MinTemp;
};

#endif
