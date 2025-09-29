#include <PFrame.h>

#include "calendar.h"
#include "utils.h"
#include <Fonts/TomThumb.h>
#include "Fonts/FreeSansBold9pt7b.h"
#include "Fonts/FreeSansBold18pt7b.h"
#include "Fonts/FreeSansBold24pt7b.h"

void ShowCal(POS_t Pos, PAD_t Sz, struct tm tgr){
    uint8_t Col= tgr.tm_wday;
    uint8_t Row=0;
    uint8_t Offset= (7-Col+tgr.tm_mday)%7; 
    uint16_t Color;
    uint16_t RMColor;
    struct tm Today;
    struct tm tmpDay = tgr;
//    LDATE_t LD; 
    bool Mark=false;
    char MarkStr[16];
    
    getLocalTime(&Today);
    MarkStr[0]=0;
    if((Today.tm_year==tgr.tm_year)&&(Today.tm_mon==tgr.tm_mon)){             // 指定月曆是本月份的話
      Mark=true;
    }
    
    if(tgr.tm_mon==1){                                                 // 處理二月天數
      MonthDays[1]=isLeap(tgr.tm_year+1900)?29:28;
    }
    
    M5.Ink.fillRect(Pos.x, Pos.y, 7*Sz.w, 45, GxEPD_RED);
    M5.Ink.setCursor(Pos.x+10, Pos.y+37);
    M5.Ink.setTextColor(GxEPD_WHITE);
    M5.Ink.setFont(&FreeSansBold24pt7b);
    M5.Ink.print(monthName[tgr.tm_mon]);
    M5.Ink.setFont(&FreeSansBold18pt7b);
    M5.Ink.setCursor(Pos.x+130, Pos.y+40);
    M5.Ink.printf("%2d", tgr.tm_mday);
    
    Pos.y+=45;
    M5.Ink.setFont(&FreeSansBold9pt7b);
    M5.Ink.setTextColor(GxEPD_BLACK);
    M5.Ink.fillRect(Pos.x, Pos.y, 7*Sz.w, 20, GxEPD_BLACK);
    int wo = (Sz.w-12)/2;
    for(int i=0;i<7;i++){                                             // 標題列
      M5.Ink.cSimPrint((char*)nStr1[i], Pos.x+i*Sz.w+wo, Pos.y+3, GxEPD_WHITE);
      if(i!=0){
        M5.Ink.drawLine(Pos.x+i*Sz.w, Pos.y+24, Pos.x+i*Sz.w, Pos.y+6*Sz.h+24, GxEPD_BLACK);
      }
    }

    Pos.y+=24;
    RMColor = GxEPD_BLACK;
    for(int i=1;i<=5;i++){
        M5.Ink.drawLine(Pos.x, Pos.y+i*Sz.h, Pos.x+7*Sz.w, Pos.y+i*Sz.h, GxEPD_BLACK);
    }    
    for(int i=0;i<MonthDays[tgr.tm_mon];i++){ 
      Col=(Offset+i)%7;
      Row=(Offset+i)/7;
      tmpDay.tm_mday=(i+1);

      Remark(tmpDay, MarkStr);
      
      if(Mark&&(tgr.tm_mday==(i+1))){
        M5.Ink.fillRect(Pos.x+Col*Sz.w+1, Pos.y+Row*Sz.h+1, Sz.w-1, Sz.h-1, GxEPD_RED);
        Color = GxEPD_WHITE;
        M5.Ink.setTextColor(GxEPD_WHITE);
      }else{
        Color = GxEPD_BLACK;
        M5.Ink.setTextColor(GxEPD_BLACK);
      }
      if(i>8){
        M5.Ink.setCursor(Pos.x+(Col+1)*Sz.w-26, Pos.y+Row*Sz.h+16);
      }else{
        M5.Ink.setCursor(Pos.x+(Col+1)*Sz.w-16, Pos.y+Row*Sz.h+16);
      }
      M5.Ink.printf("% 2d",i+1);
      //M5.Ink.cSimPrint(i+1,     Pos.x+Col*Sz.w, Pos.y+Row*Sz.h);
      M5.Ink.cSimPrint(MarkStr, Pos.x+Col*Sz.w, Pos.y+(Row+1)*Sz.h-15, Color);
    }
}

void drawDashLine(POINT Start, POINT End, uint8_t width){
  double s = (End.y-Start.y) / (End.x-Start.x);
  double l = sqrt((End.y-Start.y)*(End.y-Start.y) + (End.x-Start.x)*(End.x-Start.x));
  double dx= width*(End.x-Start.x)/l;
  int x1=Start.x, y1=Start.y, x2, y2;
  bool draw=true;

//  Serial.printf("%0.2f, %0.2f\n", dx, l);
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

void drawGraph(AREA_t Area){
  Area.w-=20;
  Area.h-=20;
  double rateX = Area.w/7;
  uint16_t x1=0, y1=0;
  uint16_t x2=0, y2=0;
  uint16_t x3=0, y3;
  long tx  , ty;
  long px  , py;
  char Buf[16];
  uint16_t idx=0;
  
  M5.Ink.drawLine(Area.x+15,      Area.y         , Area.x+15      , Area.y+Area.h  , 0);     // Y軸 (溫度)
  M5.Ink.drawLine(Area.x+16,      Area.y         , Area.x+16      , Area.y+Area.h  , 0);     // Y軸 (溫度)
  M5.Ink.drawLine(Area.x+Area.w,  Area.y,          Area.x+Area.w  , Area.y+Area.h  , 0);     // Y軸 (濕度)
  M5.Ink.drawLine(Area.x+Area.w+1,Area.y,          Area.x+Area.w+1, Area.y+Area.h  , 0);     // Y軸 (濕度)
  M5.Ink.drawLine(Area.x+15,      Area.y+Area.h-1, Area.x+Area.w  , Area.y+Area.h-1, 0);        // X軸
  M5.Ink.drawLine(Area.x+15,      Area.y+Area.h  , Area.x+Area.w  , Area.y+Area.h  , 0);        // X軸
  M5.Ink.cSimPrint("℃", Area.x, Area.y+Area.h-4, 0);
  M5.Ink.cSimPrint("Rh%", Area.x+Area.w+3, Area.y+Area.h-4, 0);

  for(int i=1; i<5; i++){                           // Y軸 - 副座標軸
    ty = Area.y+Area.h-Area.h*i/4;
    sprintf(Buf,"%01d", i*10);
    M5.Ink.cSimPrint(Buf, Area.x, ty-4, 0);
    M5.Ink.cSimPrint(i*25, Area.x+Area.w+3, ty-4, 0);
    drawDashLine((POINT){Area.x+15, ty}, (POINT){Area.x+Area.w, ty}, 5);
  }
  
  M5.Ink.setFont(&TomThumb);
  for(int i=0;i<7;i++){
    sprintf(Buf,"%04d%02d%02d", Yr, Mh, Dy);
    Serial.println(Buf);
    M5.Ink.cSimPrint(Dy, Area.x+rateX*(i+1)-8, Area.y+Area.h+2);
    auto tmp1 = DayTemp.find(Buf);    // 只拿白天的氣溫
    if(tmp1==DayTemp.end()){          // 如果沒有的話，以夜間氣溫來補
      if(Dy==gToday.tm_mday){
        tmp1 = NitTemp.find(Buf);
      }
    }
    if(tmp1!=DayTemp.end()){
      tx = Area.x + rateX*(i+1);
      ty = Area.y + Area.h - Area.h*  tmp1->second/40;
      if(x1){
        M5.Ink.drawLine(x1, y1, tx, ty, GxEPD_RED);
      }
      M5.Ink.setCursor(tx-4, ty-8);
      M5.Ink.setTextColor(GxEPD_RED);
      M5.Ink.printf("%d",tmp1->second);
      x1 = tx;
      y1 = ty;
      ty = Area.y + Area.h - Area.h* Humid[idx  ]/100;
      py = Area.y + Area.h - Area.h* RainProp[idx++]/100;
      if(x3){
        M5.Ink.drawLine(x3, y3, tx, ty, GxEPD_BLACK);
      }
      M5.Ink.fillRect(x3-2, py, 4, Area.y + Area.h-py, GxEPD_RED);
      x3 = tx;
      y3 = ty;
    }
    tx = Area.x + rateX*(i+1);
    ty = Area.y + Area.h - Area.h* Humid[idx  ]/100;
    py = Area.y + Area.h - Area.h* RainProp[idx++]/100;
    if(x3&&(i<6)){
      M5.Ink.drawLine(x3, y3, tx + rateX/2, ty, GxEPD_BLACK);
    }
    M5.Ink.fillRect(x3-2, py, 4, Area.y + Area.h-py, GxEPD_RED);
    x3 = tx+rateX/2;
    y3 = ty;

    NextDay(Yr, Mh, Dy);
  }
}
void showChart(AREA_t Area) {
  M5.Ink.fillRect(Area.x, Area.y-20, 85, 15, GxEPD_BLACK);
  M5.Ink.cSimPrint((char*)cityInfo.c_str(), Area.x, Area.y-18, GxEPD_WHITE);
  Serial.println(cityInfo.c_str());
  Yr=gToday.tm_year+1900;
  Mh=gToday.tm_mon+1;
  Dy=gToday.tm_mday;
  drawGraph(Area);
}

void setup() {
    const char* ssid     = "chenHouse2.0";
    const char* password = "j5t2jj2p4zbr";

    M5.begin();
    M5.Ink.InitClib(GxEPD_BLACK, GxEPD_WHITE);
    
    getNTPTime(ssid, password);
    
    POS_t Pos      = {10, 10};
    PAD_t CellSize = {50, 40}; 
    AREA_t Area = {10, 340, 360, 130};
    M5.Ink.firstPage();
    
    do{
      ShowCal(Pos, CellSize, gToday);
      showChart(Area);
    }while(M5.Ink.nextPage());
}

void loop() {
//  if(getInfo){
//    getInfo = false;
//    flushTime();
//  }
  delay(60000);
}
