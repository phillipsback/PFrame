#include <PFrame.h>
//#include <GFX.h>

#include "Fonts/FreeMonoBold24pt7b.h"

const uint32_t partial_update_period_s = 60;
const uint32_t full_update_period_s = 1 * 60 * 60;
const uint32_t speed_up_factor = 20; // for simulation
const uint32_t millis_per_second = 1000 / speed_up_factor;

uint32_t start_time;
uint32_t next_time;
uint32_t previous_time;
uint32_t previous_full_update;

uint32_t total_seconds = 0;
uint32_t seconds, minutes, hours, days;

void setup(){
  M5.begin();
  
  full_black();             delay(500);
  full_white();             delay(500);

  horizontal_stripes(8);    delay(1000);
  vertical_stripes(8);      delay(3000);

  full_white();             delay(1000);

  // clock simulation test, for limited length
  start_time = next_time = previous_time = previous_full_update = millis();
  for (int i = 0; i < 50; i++) { clock_test(); }
  delay(3000);
  
  full_white();             delay(1000);
  M5.Ink.powerOff();        delay(1000);
  start_time = next_time = previous_time = previous_full_update = millis();
  Serial.println("setup done");
}
void loop(){
  // uncomment for continuous clock simulation test
  //clock_test();
}
void full_white(){
  M5.Ink.setFullWindow();
  M5.Ink.firstPage();
  do{
    M5.Ink.fillScreen(GxEPD_WHITE);
  }
  while (M5.Ink.nextPage());
}
void full_black(){
  M5.Ink.setFullWindow();
  M5.Ink.firstPage();
  do
  {
    M5.Ink.fillScreen(GxEPD_BLACK);
  }
  while (M5.Ink.nextPage());
}
void partial_white(){
  M5.Ink.setPartialWindow(0, 0, M5.Ink.width(), M5.Ink.height());
  M5.Ink.firstPage();
  do{
    M5.Ink.fillScreen(GxEPD_WHITE);
  }
  while (M5.Ink.nextPage());
}
void partial_black(){
  M5.Ink.setPartialWindow(0, 0, M5.Ink.width(), M5.Ink.height());
  M5.Ink.firstPage();
  do
  {
    M5.Ink.fillScreen(GxEPD_BLACK);
  }
  while (M5.Ink.nextPage());
}
void horizontal_stripes(uint16_t nr){
  uint16_t h = M5.Ink.height() / nr;
  M5.Ink.setPartialWindow(0, 0, M5.Ink.width(), M5.Ink.height());
  M5.Ink.firstPage();
  do
  {
    uint16_t y = 0;
    do
    {
      M5.Ink.fillRect(0, y, M5.Ink.width(), h, GxEPD_BLACK);
      y += h;
      if (y >= M5.Ink.height()) break;
      M5.Ink.fillRect(0, y, M5.Ink.width(), h, GxEPD_WHITE);
      y += h;
    } while (y < M5.Ink.height());
  }
  while (M5.Ink.nextPage());
}
void vertical_stripes(uint16_t nr){
  uint16_t w = M5.Ink.width() / nr;
  M5.Ink.setPartialWindow(0, 0, M5.Ink.width(), M5.Ink.height());
  M5.Ink.firstPage();
  do
  {
    uint16_t x = 0;
    do
    {
      M5.Ink.fillRect(x, 0, w, M5.Ink.height(), GxEPD_BLACK);
      x += w;
      if (x >= M5.Ink.width()) break;
      M5.Ink.fillRect(x, 0, w, M5.Ink.height(), GxEPD_WHITE);
      x += w;
    } while (x < M5.Ink.width());
  }
  while (M5.Ink.nextPage());
}
void clock_test(){
  uint32_t actual = millis();
  while (actual < next_time)
  {
    // the "BlinkWithoutDelay" method works also for overflowed millis
    if ((actual - previous_time) > (partial_update_period_s * 1000))
    {
      //Serial.print(actual - previous_time); Serial.print(" > "); Serial.println(partial_update_period_s * 1000);
      break;
    }
    delay(100);
    actual = millis();
  }
  if ((actual - previous_full_update) > full_update_period_s * millis_per_second)
  {
    //M5.Ink.clearScreen();
    previous_full_update = actual;
  }
  previous_time = actual;
  next_time += uint32_t(partial_update_period_s * millis_per_second);
  total_seconds += partial_update_period_s;
  seconds = total_seconds % 60;
  minutes = (total_seconds / 60) % 60;
  hours = (total_seconds / 3600) % 24;
  days = (total_seconds / 3600) / 24;
  if ((M5.Ink.width() >= 400) && (M5.Ink.height() >= 300))
  {
    showDays();
    showTime();
  }
  else showMinutes();
  //M5.Ink.powerOff();
}
String str02(uint32_t v){
  return (v < 10 ? String(0) + String(v) : String(v));
}
void showMinutes(){
  static int16_t bbx = 400;
  static int16_t bby = 300;
  static uint16_t bbw = 0;
  static uint16_t bbh = 0;
  //Serial.println("showMinutes");
  String str = str02(minutes);
  //M5.Ink.setRotation(M5.Ink.epd2.WIDTH > M5.Ink.epd2.HEIGHT ? 0 : 1);
  M5.Ink.setFont(&FreeMonoBold24pt7b);
  M5.Ink.setTextColor(GxEPD_BLACK);
  int16_t tbx, tby; uint16_t tbw, tbh;
  M5.Ink.getTextBounds(str, 0, 0, &tbx, &tby, &tbw, &tbh);
  // place the bounding box, cover any previous ones
  int16_t tx = max(0, ((M5.Ink.width() - tbw) / 2));
  int16_t ty = max(0, ((M5.Ink.height() - tbh) / 2));
  bbx = min(bbx, tx);
  bby = min(bby, ty);
  bbw = max(bbw, tbw);
  bbh = max(bbh, tbh);
  // calculate the cursor
  int16_t x = bbx - tbx;
  int16_t y = bby - tby;
  M5.Ink.setPartialWindow(bbx, bby, bbw, bbh);
  // M5.Ink.firstPage();
  // do
  // {
    M5.Ink.fillScreen(GxEPD_WHITE);
    M5.Ink.drawRect(bbx, bby, bbw, bbh, GxEPD_BLACK);
    M5.Ink.setCursor(x, y);
    M5.Ink.print(str);
    M5.Ink.display(true);
  // }
  // while (M5.Ink.nextPage());
  delay(1000);
  //Serial.println("showMinutes done");
}
void showDays(){
  static int16_t bbx = 400;
  static int16_t bby = 300;
  static uint16_t bbw = 0;
  static uint16_t bbh = 0;
  //Serial.println("showDays");
  String str(days); str += " days";
  //M5.Ink.setRotation(0);
  M5.Ink.setFont(&FreeMonoBold24pt7b);
  M5.Ink.setTextColor(GxEPD_BLACK);
  int16_t tbx, tby; uint16_t tbw, tbh;
  M5.Ink.getTextBounds(str, 0, 0, &tbx, &tby, &tbw, &tbh);
  // place the bounding box
  int16_t tx = max(0, ((M5.Ink.width() - tbw) / 2));
  int16_t ty = max(0, (M5.Ink.height() / 4 - tbh / 2));
  bbx = min(bbx, tx);
  bby = min(bby, ty);
  bbw = max(bbw, tbw);
  bbh = max(bbh, tbh);
  // calculate the cursor
  uint16_t x = bbx - tbx;
  uint16_t y = bby - tby;
  M5.Ink.setPartialWindow(bbx, bby, bbw, bbh);
  M5.Ink.firstPage();
  do
  {
    //M5.Ink.fillScreen(GxEPD_WHITE);
    //M5.Ink.drawRect(bbx, bby, bbw, bbh, GxEPD_BLACK);
    M5.Ink.setCursor(x, y);
    M5.Ink.print(str);
  }
  while (M5.Ink.nextPageBW());
  delay(1000);
  //Serial.println("showDays done");
}
void showTime(){
  static int16_t bbx = 400;
  static int16_t bby = 300;
  static uint16_t bbw = 0;
  static uint16_t bbh = 0;
  //Serial.println("showTime");
  //String str = str02(minutes) + ":" + str02(seconds);
  String str = str02(hours) + ":" + str02(minutes);
  //M5.Ink.setRotation(0);
  M5.Ink.setFont(&FreeMonoBold24pt7b);
  M5.Ink.setTextColor(GxEPD_BLACK);
  int16_t tbx, tby; uint16_t tbw, tbh;
  M5.Ink.getTextBounds(str, 0, 0, &tbx, &tby, &tbw, &tbh);
  // place the bounding box
  int16_t tx = max(0, ((M5.Ink.width() - tbw) / 2));
  int16_t ty = max(0, (M5.Ink.height() * 3 / 4 - tbh / 2));
  bbx = min(bbx, tx);
  bby = min(bby, ty);
  bbw = max(bbw, tbw);
  bbh = max(bbh, tbh);
  // calculate the cursor
  uint16_t x = bbx - tbx;
  uint16_t y = bby - tby;
  M5.Ink.setPartialWindow(bbx, bby, bbw, bbh);
  M5.Ink.firstPage();
  do
  {
    //M5.Ink.fillScreen(GxEPD_WHITE);
    //M5.Ink.drawRect(bbx, bby, bbw, bbh, GxEPD_BLACK);
    M5.Ink.setCursor(x, y);
    M5.Ink.print(str);
  }
  while (M5.Ink.nextPageBW());
  //Serial.println("showTime done");
}
