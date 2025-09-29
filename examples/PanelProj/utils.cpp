#include "utils.h"

struct tm gToday;                  // 取得今天日期
HTTPClient http;
JsonDocument doc;
JsonObject obj;
JsonObject MAP;
bool getInfo = false;
std::map<String, int> DayTemp;
std::map<String, int> NitTemp;
std::vector<int> Humid;
std::vector<int> RainProp;
String cityInfo = "";
int Yr=0, Mh, Dy;

void getNTPTime(const char* ssid, const char* password){
    const char* ntpServer          = "pool.ntp.org";
    const long  gmtOffset_sec      = 28800;
    const int   daylightOffset_sec = 0;
  
    // Try to connect for 10 seconds
    uint32_t connect_timeout = millis() + 10000;

    Serial.printf("Connecting to %s ", ssid);
    WiFi.begin(ssid, password);
    while((WiFi.status() != WL_CONNECTED) && (millis() < connect_timeout))
    {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nConnected");

    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
    delay(1000);
    getLocalTime(&gToday);
    delay(1000);
    Serial.printf("%4d/%2d/%2d %2d:%2d %2d\n", gToday.tm_year+1900,gToday.tm_mon+1,gToday.tm_mday,gToday.tm_hour,gToday.tm_min, gToday.tm_wday);
    updateData();
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
}

void updateData(){
  Yr=0;
  DayTemp.clear();
  NitTemp.clear();
  Humid.clear();
  getWeatherData();
  getLocate();
  getList();
  //getInfo = true;
}

void parseDate(const char* dateStr, int RVal, int TVal, int HVal){
  int year, month, day, hour, minute, second;
  char Buff[16];
  sscanf(dateStr, "%d-%d-%d %d:%d:%d", &year, &month, &day, &hour, &minute, &second);
  sprintf(Buff,"%04d%02d%02d",year, month, day);
  Serial.printf("%s/降雨機率:%d /溫度:%d /濕度:%d\n", Buff, RVal, TVal, HVal);
  if(hour==18){
    NitTemp[Buff] = TVal;
  }else{
    DayTemp[Buff] = TVal;
  }
  RainProp.push_back(RVal);
  Humid.push_back(HVal);
}
void NextDay(int& Yr, int&Mh, int& Dy){
  int MDay[]={31,28,31,30,31,30,31,31,30,31,30,31};
  if(Mh==2){
    if((Yr%400)==0)  { MDay[1]=29; }
    else{
      if((Yr%100)==0){ MDay[1]=28; }
      else{
        if((Yr%4)==0){ MDay[1]=29; } 
      }
    }
  }
  if(Dy==MDay[Mh-1]){
    if(Mh==12){
      Yr++;
      Mh=1;
    }else{
      Mh++;
    }
    Dy=1;
  }else{
    Dy++;
  }
}

void getList(){
  JsonArray Rarr = obj["records"]["locations"][0]["location"][0]["weatherElement"][0]["time"];     // 降雨機率
  JsonArray Tarr = obj["records"]["locations"][0]["location"][0]["weatherElement"][1]["time"];     // 氣溫
  JsonArray Harr = obj["records"]["locations"][0]["location"][0]["weatherElement"][2]["time"];     // 濕度
  uint8_t DataCount = Tarr.size();
  for(int i=0; i<DataCount; i++){
    String s = Tarr[i]["startTime"];
    int Rp = atoi(Rarr[i]["elementValue"][0]["value"].as<const char*>());
    int Tp = atoi(Tarr[i]["elementValue"][0]["value"].as<const char*>());
    int Hp = atoi(Harr[i]["elementValue"][0]["value"].as<const char*>());
    //Serial.printf("%s\n", s.c_str());
    parseDate(s.c_str(), Rp, Tp, Hp);
  }
}

void getLocate(){
  cityInfo = "";
  //cityInfo = cityInfo + "地點: ";
  cityInfo = cityInfo + obj["records"]["locations"][0]["locationsName"].as<const char*>(); 
  cityInfo = cityInfo + " ";
  cityInfo = cityInfo + obj["records"]["locations"][0]["location"][0]["locationName"].as<const char*>();
}

void getWeatherData(){
    http.begin("https://opendata.cwa.gov.tw/api/v1/rest/datastore/F-D0047-093?Authorization=CWB-5676E533-A873-4FC7-8FF3-13F5C83EAF5E&format=JSON&locationId=F-D0047-071&locationName=%E6%9D%BF%E6%A9%8B%E5%8D%80&elementName=T,RH,PoP12h&sort=time");
    int httpCode = http.GET();
    if(httpCode == HTTP_CODE_OK){
      String getData = http.getString();
      JsonDocument filter;
      filter["records"]["locations"][0]["locationsName"] = true;                                                                // 新北市
      filter["records"]["locations"][0]["location"][0]["locationName"] = true;                                                  // 板橋區
      filter["records"]["locations"][0]["location"][0]["weatherElement"][0]["time"][0]["startTime"] = true;                     // 開始時間
      filter["records"]["locations"][0]["location"][0]["weatherElement"][0]["time"][0]["elementValue"][0]["value"] = true;      // 溫度
      deserializeJson(doc, getData, DeserializationOption::Filter(filter),  DeserializationOption::NestingLimit(12));
      //serializeJsonPretty(doc, Serial);
      obj = doc.as<JsonObject>();
    }
    http.end();
}
