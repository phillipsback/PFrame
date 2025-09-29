#include <PFrame.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "bmp.h"

const char * ssid     = "chenHouse2.0";
const char * password = "j5t2jj2p4zbr";
const char * url      = "http://192.168.1.162/bmp";
WiFiClient * stream;
int     palColor[3][3]={{127,127,127},
            {  0,  0,  0},
            {127,  0,  0}}; 
int      buf_Line[320][2][3];

uint16_t Color24to16(uint8_t* ptr){
  uint8_t R = *ptr; ptr++;
  uint8_t G = *ptr; ptr++;
  uint8_t B = *ptr; ptr++;
  uint16_t RtnVal = R&0xF8;
  RtnVal = (RtnVal << 6) | (G>>2);
  RtnVal = (RtnVal << 5) | (B>>3);
  return RtnVal;
}
uint8_t  Color24to1(uint8_t* ptr){
  float fR = (float)(ptr[0]);
  float fG = (float)(ptr[1]);
  float fB = (float)(ptr[2]);
  float fVal=0;

  fVal = 0.299*fR + 0.587*fG + 0.114*fB;
  if(fVal<96.0){
    return 0;
  }else{
    if(fVal<128.0){
      return 1;
    }else{
      return 2;
    }
  }
  return 0;
}
int      dist     (int* C1, int* C2){
  int eR = (C1[0]-C2[0]);
  int eG = (C1[1]-C2[1]);
  int eB = (C1[2]-C2[2]);
  int rtnVal = (eR*eR + eG*eG + eB*eB);

  return rtnVal;
}
uint8_t  nearColor(int* Color){
  int     minDist = 0xFFFFFF;
  int     tmpDist;
  uint8_t idx=0;
    
  for(int i=0; i<3; i++){
    tmpDist = dist(Color, palColor[i]);
    
    if(tmpDist < minDist){
      idx=i;
      minDist = tmpDist;
    }
  }
  return idx;
}
void     AdjColor (int* tgr, int errR, int errG, int errB, int wt){
  int   Color[] = {errR, errG, errB};
  float temp;
  
  for(int i=0; i<3; i++){
    temp = tgr[i];
    temp += (Color[i]*wt)/32;
    if(temp<0.0){
      temp=0;
    }else{
      if(temp>127.0){
        temp = 127.0;
      }
    }
    tgr[i] = temp;  
  }
}
void     setColor (uint16_t idx, uint8_t Palidx, uint8_t Cur){
  int* newColor = palColor[Palidx];
  int* oldColor = buf_Line[idx][Cur];
  int w0 = 7;
  int w1 = 3;
  int w2 = 5;
  int w3 = 1;
  int errR = oldColor[0] - newColor[0];
  int errG = oldColor[1] - newColor[1];
  int errB = oldColor[2] - newColor[2];

  if(idx<319){
    AdjColor(buf_Line[idx+1][Cur], errR, errG, errB, w0);
    AdjColor(buf_Line[idx+1][(1-Cur)], errR, errG, errB, w3);
  }
  if(idx){
    AdjColor(buf_Line[idx-1][(1-Cur)], errR, errG, errB, w1);
  }
    AdjColor(buf_Line[idx  ][(1-Cur)], errR, errG, errB, w2);
}

void setup() {
    M5.begin();
    WiFi.begin(ssid, password);
    delay(1000);
    while (WL_CONNECTED != WiFi.status()) {
      Serial.println("connecting to Wi-Fi ...");
      delay(1000);
    }
    
    HTTPClient http;
    BMPHEADER_t header;
    BMPINFO_t   Info;
    uint8_t Buf[8];
    uint8_t *ptr;

    http.begin(url);
    int httpCode = http.GET();
    if (httpCode > 0) {
      if (httpCode == HTTP_CODE_OK) {
        int len = http.getSize();
        Serial.printf("image size = %dB\n", len);

//================================================================        
        uint8_t BlkBuff[40];
        uint8_t RedBuff[40];
        uint8_t Cur=0;
        int     tmpPal;
        uint8_t  idx=0;
        uint8_t  xidx=0;
        COLOR8_t blkTemp;
        COLOR8_t redTemp;
        stream = http.getStreamPtr();
        
        while (http.connected()){
          size_t size = stream->available();
          stream->readBytes(header.Buf, 14);
          stream->readBytes(Info.Buf  , 40);
          Serial.printf("BMP Width  = %d\n", Info.Width);
          Serial.printf("BMP Height = %d\n", Info.Height);
          for(int w=0;w<320;w++){
            for(int c=0;c<3;c++){
              buf_Line[w][Cur][c] = 0;
            }
          }
          Cur=(1-Cur);
          for(int h=240;h>0;h--){
            xidx=0;
            for(int w=0;w<320;w++){
              for(int c=0;c<3;c++){
                buf_Line[w][Cur][c] = 0;
              }
            }
            Cur=(1-Cur);
            for(int w=0;w<320;w++){
              if(idx==0){
                blkTemp.Val=0;
                redTemp.Val=0;
              }
              ptr = Buf;
              stream->readBytes(ptr  ,3);
              buf_Line[w][Cur][0] += (Buf[0]>>1);
              buf_Line[w][Cur][1] += (Buf[1]>>1);
              buf_Line[w][Cur][2] += (Buf[2]>>1);
              switch(nearColor(buf_Line[w][Cur])){
                case 0:
                  break;
                case 1:
                  setColor(w, 1, Cur);
                  blkTemp.Val |= (1<<(7-idx));
                  break;
                case 2:
                  setColor(w, 2, Cur);
                  redTemp.Val |= (1<<(7-idx));
                  break;
              }
              if(idx==7){
                BlkBuff[xidx  ]=blkTemp.Val;
                RedBuff[xidx++]=redTemp.Val;
                idx=0;
              }else{
                idx++;
              }
            }
            M5.Ink.writeImage(BlkBuff, RedBuff, 0, h, 320, 1, true, false, false);  
          }
          break;
        }
        
//==============================================================
//        uint8_t BlkBuff[40];
//        uint8_t RedBuff[40];
//        uint8_t idx=0;
//        uint8_t xidx=0;
//        COLOR8_t  blkTemp;
//        COLOR8_t  redTemp;
//        stream = http.getStreamPtr();
//        
//        while (http.connected()){
//          size_t size = stream->available();
//          stream->readBytes(header.Buf, 14);
//          stream->readBytes(Info.Buf  , 40);
//          Serial.printf("BMP Width  = %d\n", Info.Width);
//          Serial.printf("BMP Height = %d\n", Info.Height);
//          blkTemp.Val=0;
//          redTemp.Val=0;
//          for(int h=240;h>0;h--){
//            xidx=0;
//            for(int w=0;w<320;w++){
//              if(idx==8){
//                BlkBuff[xidx  ]=blkTemp.Val;
//                RedBuff[xidx++]=redTemp.Val;
//                blkTemp.Val=0;
//                redTemp.Val=0;
//                idx=0;
//              }
//              ptr = Buf;
//              stream->readBytes(ptr  ,3);
//              switch(Color24to1(ptr)){
//                case 0:
//                  blkTemp.Val |= (1<<(7-idx));
//                  break;
//                case 1:
//                  redTemp.Val |= (1<<(7-idx));
//                  break;
//              }
//              idx++;
//            }
//            M5.Ink.writeImage(BlkBuff, RedBuff, 0, h, 320, 1, true, false, false);  
//          }
//          break;
//        }
//========================================================================================
      }
    } else {
      Serial.printf("[HTTP] GET... failed, error: %s\n", http.errorToString(httpCode).c_str());
    }
    http.end(); 
    M5.Ink.refresh();
    delay(3000);
}

void loop() {
  delay(200);

}
