#include "calendar.h"
String cityInfo = "";
int Yr=0, Mh, Dy;

char timeStrbuff[64];
struct tm gToday;                   // 取得今天日期
uint8_t conWeekend = 3;             // 星期六顏色顯示: 1=黑色, 2=綠色, 3=紅色, 4=隔週休

uint32_t lunarInfo[]={
0x096d0,0x04dd5,0x04ad0,0x0a4d0,0x0d4d4,0x0d250,0x0d558,0x0b540,0x0b6a0,0x195a6,
0x095b0,0x049b0,0x0a974,0x0a4b0,0x0b27a,0x06a50,0x06d40,0x0af46,0x0ab60,0x09570,
0x04af5,0x04970,0x064b0,0x074a3,0x0ea50,0x06b58,0x055c0,0x0ab60,0x096d5,0x092e0,
0x0c960,0x0d954,0x0d4a0,0x0da50,0x07552,0x056a0,0x0abb7,0x025d0,0x092d0,0x0cab5,
0x0a950,0x0b4a0,0x0baa4,0x0ad50,0x055d9,0x04ba0,0x0a5b0,0x15176,0x052b0,0x0a930,
0x07954,0x06aa0,0x0ad50,0x05b52,0x04b60,0x0a6e6,0x0a4e0,0x0d260,0x0ea65,0x0d530,
0x05aa0,0x076a3,0x096d0,0x04bd7,0x04ad0,0x0a4d0,0x1d0b6,0x0d250,0x0d520,0x0dd45,
0x0b5a0,0x056d0,0x055b2,0x049b0,0x0a577,0x0a4b0,0x0aa50,0x1b255,0x06d20,0x0ada0,
0x14b63};
uint8_t solarMonth = (31,28,31,30,31,30,31,31,30,31,30,31);
char* Gan[]={"甲","乙","丙","丁","戊","己","庚","辛","壬","癸"};
char* Zhi[]={"子","丑","寅","卯","辰","巳","午","未","申","酉","戌","亥"};
char* Animals[]={"鼠","牛","虎","兔","龍","蛇","馬","羊","猴","雞","狗","豬"};
char* solarTerm[] = {"小寒","大寒","立春","雨水","驚蟄","春分","清明","穀雨","立夏","小滿","芒種","夏至","小暑","大暑","立秋","處暑","白露","秋分","寒露","霜降","立冬","小雪","大雪","冬至"};
char* nStr1[] = {"日","一","二","三","四","五","六","七","八","九","十"};
char* nStr2[] = {"初","十","廿","卅","卌"};
char* monthName[] = {"JAN","FEB","MAR","APR","MAY","JUN","JUL","AUG","SEP","OCT","NOV","DEC"};

//國曆節日 *表示放假日
HOLIDAY_t TWMday[]={
  {"0101", true,  "元旦"},
  {"0214", false, "情人節"},
  {"0228", true,  "228"},
  {"0308", false, "婦女節"},
  {"0312", false, "植樹節"},
  {"0329", false, "青年節"},
  {"0401", false, "愚人節"},
  {"0404", false, "婦幼節"},
  {"0501", true,  "勞動節"},
  {"0808", false, "父親節"},
  {"0928", false, "教師節"},
  {"1031", false, "萬聖節"},
  {"1225", false, "聖誕節"}};
//某月的第幾個星期幾。 5,6,7,8 表示到數第 1,2,3,4 個星期幾
HOLIDAY_t TWWday[]{
  {"0520", false, "母親"},
  {"1144", false, "感恩"}};
//農曆節日
HOLIDAY_t TWLday[]{
  {"0101", true,  "春節"},
  {"0109", false, "天公生"},
  {"0115", false, "元宵節"},
  {"0202", false, "土地公生"},
  {"0323", false, "媽祖生"},
  {"0408", false, "浴佛"},
  {"0505", true,  "端午"},
  {"0701", false, "開鬼門"},
  {"0707", false, "七夕"},
  {"0715", false, "中元"},
  {"0800", false, "關鬼門"},
  {"0815", true,  "中秋"},
  {"0909", false, "重陽"},
  {"1216", false, "尾牙"},
  {"1224", false, "送神"},
  {"0100", true,  "除夕"}};
uint8_t MonthDays[]={31,28,31,30,31,30,31,31,30,31,30,31};
//===== 某年的第n個節氣為幾日(從0小寒起算)
uint8_t solarTermBase[] = {4,19,3,18,4,19,4,19,4,20,4,20,6,22,6,22,6,22,7,22,6,21,6,21};
char solarTermIdx[] = "0123415341536789:;<9:=<>:=1>?012@015@015@015AB78CDE8CD=1FD01GH01GH01IH01IJ0KLMN;LMBEOPDQRST0RUH0RVH0RWH0RWM0XYMNZ[MB\\]PT^_ST`_WH`_WH`_WM`_WM`aYMbc[Mde]Sfe]gfh_gih_Wih_WjhaWjka[jkl[jmn]ope]qph_qrh_sth_W";
char solarTermOS[] = "211122112122112121222211221122122222212222222221222122222232222222222222222233223232223232222222322222112122112121222211222122222222222222222222322222112122112121222111211122122222212221222221221122122222222222222222222223222232222232222222222222112122112121122111211122122122212221222221221122122222222222222221211122112122212221222211222122222232222232222222222222112122112121111111222222112121112121111111222222111121112121111111211122112122112121122111222212111121111121111111111122112122112121122111211122112122212221222221222211111121111121111111222111111121111111111111111122112121112121111111222111111111111111111111111122111121112121111111221122122222212221222221222111011111111111111111111122111121111121111111211122112122112121122211221111011111101111111111111112111121111121111111211122112122112221222211221111011111101111111110111111111121111111111111111122112121112121122111111011111121111111111111111011111111112111111111111011111111111111111111221111011111101110111110111011011111111111111111221111011011101110111110111011011111101111111111211111001011101110111110110011011111101111111111211111001011001010111110110011011111101111111110211111001011001010111100110011011011101110111110211111001011001010011100110011001011101110111110211111001010001010011000100011001011001010111110111111001010001010011000111111111111111111111111100011001011001010111100111111001010001010000000111111000010000010000000100011001011001010011100110011001011001110111110100011001010001010011000110011001011001010111110111100000010000000000000000011001010001010011000111100000000000000000000000011001010001010000000111000000000000000000000000011001010000010000000";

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

uint8_t Remark(struct tm Date, char* name){
  LDATE_t LD = toLunar(Date);
  uint8_t tmp1  = sTerm(Date.tm_year+1900, Date.tm_mon*2  )-1;
  uint8_t tmp2  = sTerm(Date.tm_year+1900, Date.tm_mon*2+1)-1;
  char*   stmp1 = solarTerm[Date.tm_mon*2];
  char*   stmp2 = solarTerm[Date.tm_mon*2+1];
  char    strBuf[10];
  uint8_t MHlen = sizeof(TWMday)/sizeof(HOLIDAY_t);
  uint8_t LHlen = sizeof(TWLday)/sizeof(HOLIDAY_t);
  uint8_t RtnVal = 0;
  bool    HDEmpty = true;
  
  name[0]=0;
  if(Date.tm_mday==tmp1){                                     // 節氣1
    strcpy(name, stmp1);
    RtnVal=1;
  }else{
    if(Date.tm_mday==tmp2){                                   // 節氣2
      strcpy(name, stmp2);
      RtnVal=1;
    }
    else{
      sprintf(strBuf,"%02d%02d", Date.tm_mon+1, Date.tm_mday);   // 國曆
      for(int i=0; i<MHlen; i++){
        if(strcmp(strBuf, TWMday[i].date)==0){
          strcpy(name,TWMday[i].name.c_str());
          RtnVal = TWMday[i].holiday?2:0;
          HDEmpty = false;
          break;
        }
      }
      sprintf(strBuf,"%02d%02d", LD.Month, LD.Day);       // 農曆
      for(int i=0; i<LHlen; i++){
        if(strcmp(strBuf, TWLday[i].date)==0){
          strcpy(name,TWLday[i].name.c_str());
          RtnVal = TWLday[i].holiday?2:0;
          HDEmpty = false;
          break;
        }
      }
      if(HDEmpty){
        if(LD.Day==1){
          sprintf(name, "%s月", nStr1[LD.Month]);
        }else{
          sprintf(name, "%s%s", nStr2[LD.Day/10], nStr1[LD.Day%10]);
        }
      }
    }
  }
  return RtnVal;
}

//====================================== 傳回農曆 y年的總天數
uint16_t lYearDays(uint16_t y) {
   uint16_t i, sum = 348;
   for(i=0x8000; i>0x8; i>>=1) sum += (lunarInfo[y-1970] & i)? 1: 0;
   return(sum+leapDays(y));
}
//====================================== 傳回農曆 y年閏月的天數
uint16_t leapDays(uint16_t y) {
  uint32_t Val = lunarInfo[y-1970];
  if (Val&0xF)
    return (Val&0x10000? 30: 29);
  else 
    return 0;
}
//====================================== 傳回農曆 y年閏哪個月 1-12 , 沒閏傳回 0
uint8_t leapMonth(uint16_t y) {
   uint16_t lm = lunarInfo[y-1970] & 0xf;
   return lm;
}
//====================================== 傳回農曆 y年m月的總天數
uint8_t monthDays(uint16_t y, uint8_t m) {
   return( (lunarInfo[y-1970] & (0x10000>>m))? 30: 29 );
}
//====================================== 傳回國曆 y年某m+1月的天數
uint8_t solarDays(uint16_t y, uint8_t m) {
   if(m==1)
      return(((y%4 == 0) && (y%100 != 0) || (y%400 == 0))? 29: 28);
   else
      return(MonthDays[m]);
}
//====================================== 傳入 offset 傳回干支, 0=甲子
String cyclical(uint16_t num) {
  String Temp = String(Gan[num%10]) + String(Zhi[num%12]);
  return Temp;
}
//====================================== 傳入國曆y年m月 傳回農曆年
String lYear(uint16_t y, uint8_t m) {
  String cY;
  
  if(m<3) cY=cyclical(y-1900+36-1);
  else cY=cyclical(y-1900+36);

  return cY;
}

uint8_t sTerm(uint16_t y, uint8_t n) {
   return (solarTermBase[n] +  solarTermOS[(solarTermIdx[y-1900] - 48) * 24 + n ]-47);
}
LDATE_t toLunar(struct tm Date) {
   LDATE_t RtnVal;
   int16_t i, leap=0, temp=0;
   struct tm tm_Date1 = {0,0,0,Date.tm_mday, Date.tm_mon, Date.tm_year};
   time_t tDate1      = mktime(&tm_Date1);
   int32_t offset   = (tDate1/86400)-35;

   //Serial.printf("[%04d]",offset);
   for(i=1970; i<2100 && offset>0; i++) { temp=lYearDays(i); offset-=temp; }
   if(offset<0) { offset+=temp; i--; }
   RtnVal.Year = i;

   leap = leapMonth(i); //閏哪個月
   RtnVal.isLeap = false;

   for(i=1; i<13 && offset>0; i++) {
      //閏月
      if(leap>0 && i==(leap+1) && RtnVal.isLeap==false)
         { --i; RtnVal.isLeap = true; temp = leapDays(RtnVal.Year); }
      else
         { temp = monthDays(RtnVal.Year, i); }

      //解除閏月
      if(RtnVal.isLeap==true && i==(leap+1)) RtnVal.isLeap = false;

      offset -= temp;
   }

   if(offset==0 && leap>0 && i==leap+1)
      if(RtnVal.isLeap)
         { RtnVal.isLeap = false; }
      else
         { RtnVal.isLeap = true; --i; }

   if(offset<0){ offset += temp; --i; }

   RtnVal.Month = i;
   RtnVal.Day = offset + 1;

   return RtnVal;
}
bool isLeap(uint16_t Year){
  bool RtnVal = true;
  if(Year%400){
    if((Year%100)){
      if(Year%4){
        RtnVal=false;
      }else{
        RtnVal=true;
      }
    }else{
      RtnVal=false;
    }
  }else{
    RtnVal=true;
  }
  return RtnVal;
}

void ShowCal(POS_t Pos, PAD_t Sz, struct tm tgr){
    uint8_t Col= tgr.tm_wday;
    uint8_t Row=0;
    //uint8_t Offset= (7-Col+tgr.tm_mday)%7; 
    uint8_t Offset= (7-(tgr.tm_mday-1)%7+Col)%7; 
    uint16_t Color;
    uint16_t RMColor;
    struct tm Today;
    struct tm tmpDay = tgr;
    LDATE_t LD; 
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
    M5.Ink.print(monthName[tgr.tm_mon]);                    // 月份
    M5.Ink.setFont(&FreeSansBold18pt7b);
    M5.Ink.setCursor(Pos.x+130, Pos.y+40);                  // 日期
    M5.Ink.printf("%2d", tgr.tm_mday);
    
    Pos.y+=45;
    M5.Ink.setFont(&FreeSansBold9pt7b);
    M5.Ink.setTextColor(GxEPD_BLACK);
    M5.Ink.fillRect(Pos.x, Pos.y, 7*Sz.w, 20, GxEPD_BLACK);
    int wo = (Sz.w-12)/2;
    for(int i=0;i<7;i++){                                             // 標題列
      M5.Ink.cSimPrint(nStr1[i], Pos.x+i*Sz.w+wo, Pos.y+5, GxEPD_WHITE);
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
    M5.Ink.drawRect(Pos.x,Pos.y,7*Sz.w,6*Sz.h, GxEPD_BLACK);
}

void NextDay(){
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
