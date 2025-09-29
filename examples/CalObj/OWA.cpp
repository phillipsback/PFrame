#include "OWA.h"

APIPARAM_t OWAPI[]={
  {"F-D0047-091", "最高溫度"      , "StartTime", "MaxTemperature"            , "HTemp"},
  {"F-D0047-091", "平均溫度"      , "StartTime", "Temperature"               , "Temp"},
  {"F-D0047-089", "溫度"         , "DataTime" , "Temperature"               , "Temp"},
  {"F-D0047-091", "12小時降雨機率", "StartTime", "ProbabilityOfPrecipitation", "RainP"},
  {"F-D0047-089", "3小時降雨機率" , "StartTime", "ProbabilityOfPrecipitation", "RainP"},
  {"F-D0047-091", "平均相對濕度"  , "StartTime", "RelativeHumidity"          , "AHumd"}
};

OWATW::OWATW(const char* auth){
  URL  = String("https://opendata.cwa.gov.tw/api/v1/rest/datastore/");
  Auth = String("Authorization=") + auth + "&";
}
void   OWATW::setService (const char* svc){
    Service = String(svc) + "?";
}
void   OWATW::setLocat   (const char* loc){
    locate = String("LocationName=") + loc + "&";
}
void   OWATW::setElmt    (const char* Elmt){
    if (ele.length()>0){
      ele.concat(String(",")+Elmt);
    }else{
      ele = String("ElementName=") + Elmt;
    }
}
String OWATW::getLinkStr(){
    String str_URL = URL + Service;
    str_URL += Auth;
    str_URL += "format=JSON&";
    str_URL += locate;
    str_URL += ele; str_URL += "&";
    str_URL += "sort=time";
    return str_URL;
}
void   OWATW::getDateTime(String strData, uint8_t &Dt, uint8_t &Tm){
    uint16_t posStart = 0;
    uint16_t posEnd   = strData.indexOf('T');
//    Dt = atoi(strData.substr(posStart , posEnd).c_str());
//    posStart = posEnd;
//    posEnd = strData.indexOf('+');
//    Tm = atoi(strData.substr(posStart+1 , posEnd-6).c_str());
}
void   OWATW::DataRequest(uint8_t fid){
  APIPARAM_t param = OWAPI[fid];
  String DataStr=String();
  ele = "";
  setService(param.Service);                                    //API
  setElmt(param.Element);                                       //要求項目
  Serial.println(getLinkStr().c_str());
  http.begin(getLinkStr().c_str());
  int httpCode = http.GET();
  if(httpCode == HTTP_CODE_OK){
    String getData = http.getString();
    int   posStart = getData.indexOf("WeatherElement")+16;
    int   posEnd   = getData.length()-6;
    DataStr += getData.substring(posStart, posEnd);
    
    JsonDocument doc;
    deserializeJson(doc, DataStr);
    JsonArray obj = doc.as<JsonArray>();
    JsonArray Tarr = obj[0]["Time"];
    uint8_t DataCount = Tarr.size();
    for(int i=0; i<DataCount; i++){
      String s = Tarr[i][param.Seg];
      s=s.substring(0, 13);
      int Val = atoi(Tarr[i]["ElementValue"][0][param.keyName].as<const char*>());
      switch(fid){
        case 0:
          mapHTemp[s]=Val;
          if (Val>MaxTemp) MaxTemp=Val;
          if (Val<MinTemp) MinTemp=Val;
          break;
        case 1:
        case 2:
          mapTemp[s]=Val;
          if (Val>MaxTemp) MaxTemp=Val;
          if (Val<MinTemp) MinTemp=Val;
          break;
        case 3:
        case 4:
          mapRainP[s]=Val;
          break;
        case 5:
          mapHumid[s]=Val;
          break;
      }
      Serial.printf("%s:%2d\n",s.c_str(),Val);
    }
  }
}
void   OWATW::HighTemp(){
    DataRequest(0);
}
void   OWATW::AvgTemp(){
    DataRequest(1);
}
void   OWATW::Temp(){
    DataRequest(2);
}
void   OWATW::RainProb12(){
    DataRequest(3);
}
void   OWATW::RainProb3(){
    DataRequest(4);
}
void   OWATW::AvgHumd(){
    DataRequest(5);
}
