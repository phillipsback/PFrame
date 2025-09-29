#include <WiFi.h>

#include "buff.h"                                       // POST要求的資料累加器
#include "scripts.h"                                    // JavaScript代碼
#include "css.h"                                        // Cascading Style Sheets
#include "html.h"                                       // HTML page of the tool

extern PFrame M5;

uint8_t  Buf_Scr[2][100];
int      xidx=0;
int      yidx=0;
int      idx=0;
uint8_t  chn=0;

const char *ssid     = "chenHouse2.0"; 
const char *password = "j5t2jj2p4zbr";

/* Static IP address Settings ------------------------------------------------*/
IPAddress staticIP(192, 168, 1, 159);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress dns(223, 5, 5, 5);

/* Server and IP address ------------------------------------------------------*/
WiFiServer server(80);                                  // Wifi伺服器範例使用 port 80
IPAddress myIP;                                         // 區網中的IP位址

/* The 'index' page flag ------------------------------------------------------*/
bool isIndexPage = true;                                // true : 使用 GET  要求, 客戶端需要 'index' 頁面
                                                        // false: 使用 POST 要求，伺服器傳送空頁面

/* Image data loading function for 7.5b e-Paper ------------------------------*/
void LoadData()
{
    // Come back to the image data end
    Buff__bufInd -= 8;

    // Get the index of the image data begin
    int pos = Buff__bufInd - Buff__getWord(Buff__bufInd);

    // Enumerate all of image data bytes
    while (pos < Buff__bufInd)
    {
        int value = Buff__getByte(pos);
        Buf_Scr[0][idx++]= ~value;
        xidx+=8;
        if(xidx>=800){
          idx=0;
          xidx=0;
          if(chn){
            M5.Ink.writeImage(NULL, &Buf_Scr[0][0], 0, yidx, 800, 1, true, false, false);
          }else{
            M5.Ink.writeImage(&Buf_Scr[0][0], 0, yidx, 800, 1, true); 
          }
          yidx+=1;
        }
        pos += 2;
    }
}
/* Server initialization -------------------------------------------------------*/
void Srvr__setup()
{
    Serial.println();
    Serial.println();
    Serial.print("Connecting to ");
    Serial.println(ssid);
  	if (WiFi.config(staticIP, gateway, subnet, dns, dns) == false) {
  		Serial.println("Configuration failed.");
  	} 
    WiFi.begin(ssid, password);                         // Applying SSID and password
    while (WiFi.status() != WL_CONNECTED) {             // Waiting the connection to a router
        delay(500);
        Serial.print(".");
    }
    Serial.println("");                                 // Connection is complete
    Serial.println("己連接WiFi");
    server.begin();                                     // Start the server
    Serial.println("伺服器啟動");
    Serial.println(myIP = WiFi.localIP());              // Show obtained IP address in local Wifi net
    
}

/* 傳送 script 代碼到客戶端的瀏覽器 ------------------------------------*/
bool Srvr__file(WiFiClient client, int fileIndex, char *fileName)
{
    Serial.print(fileName);                             // Print log message: sending of script file
    client.print(fileIndex == 0                         // Sent to the 'client' the header describing the type of data.
                 ? "HTTP/1.1 200 OK\r\nContent-Type: text/css\r\n\r\n"
                 : "HTTP/1.1 200 OK\r\nContent-Type: text/javascript\r\n\r\n");

    switch (fileIndex) {                                // 選擇 script 的索引
    case 0:                                             // (ESP8266 無法僅用一個檔傳送所有的代碼，因此需要將它分割成幾個部份)
        sendCSS(client);
        break;
    case 1:
        sendJS_A(client);
        break;
    case 2:
        sendJS_B(client);
        break;
    case 3:
        sendJS_C(client);
        break;
    case 4:
        sendJS_D(client);
        break;
    }

    client.print("\r\n");
    delay(1);
    Serial.println(">>>");                              // Print log message: the end of request processing

    return true;
}

/* 伺服器狀態觀察迴圈 -------------------------------------------*/
bool Srvr__loop()
{
    // 尋找嘗試連接伺服器的用戶端
    WiFiClient client = server.available();
    int16_t label = 0;
    int16_t fale = 1000;

    if (!client)                                      // 無使用端時退出
        return false;

    Serial.print("<<<");                              // 要求處理開始
    while (!client.available())                       // 等候客戶端開始傳送資料
    {
        delay(1); 
        label++;
        if(label > fale)
        {
            label = fale + 1;
            if(!server.available())
                return false;
        }
    }

    Buff__bufInd = 0;                                 // 將緩衝的索引設為0，意為該緩衝初始化為空白
    
    while (client.available()) {                      // 當客戶端的資料串流有資料進來時...        
        int q = client.read();                        // 由客戶端讀取一個字元
        Serial.printf("%d ", q);
//        Buff__bufArr[Buff__bufInd++] = (byte)q;       // 然後將它存入緩衝中並增加索引值
//        if ((q == 10) || (q == 13)) {                 // 若字元代表行結束時，則...
//            
//            Buff__bufInd = 0;                         // 清除緩衝區
//            continue;
//        }

        
//        if (Buff__bufInd >= 11) {                     // 要求檔案
//            if (Buff__signature(Buff__bufInd - 11, "/styles.css"))
//                return Srvr__file(client, 0, "styles.css");
//
//            if (Buff__signature(Buff__bufInd - 11, "/scriptA.js"))
//                return Srvr__file(client, 1, "scriptA.js");
//
//            if (Buff__signature(Buff__bufInd - 11, "/scriptB.js"))
//                return Srvr__file(client, 2, "scriptB.js");
//
//            if (Buff__signature(Buff__bufInd - 11, "/scriptC.js"))
//                return Srvr__file(client, 3, "scriptC.js");
//
//            if (Buff__signature(Buff__bufInd - 11, "/scriptD.js"))
//                return Srvr__file(client, 4, "scriptD.js");
//        }
        
//        if (Buff__bufInd > 4) {                       // 若緩衝長度4還長時 (命令名稱長度), 則...
//            
//            isIndexPage = false;                      // 可能是 POST 要求，則不需要回傳 'index' 頁面
//
//            if (Buff__signature(Buff__bufInd - 4, "LOAD")) {            // 要求載入影像
//                Serial.print("LOAD");                                   // 載入影像
//                                                                        // 將資料載入電子紙
//                LoadData();
//                break;
//            }
//
//            if (Buff__signature(Buff__bufInd - 4, "NEXT")) {            // Select the next data channel
//                chn=1;idx=0;
//                xidx=0;yidx=0;
//                Serial.print("NEXT");                                   // Print log message: next data channel
//
//                break;
//            }
//
//            if (Buff__signature(Buff__bufInd - 4, "SHOW")) {            // If the loading is complete, then...
//
//                Serial.print("\r\nSHOW");                               //Print log message: show
//                M5.Ink.refresh();
//                chn=0;idx=0;
//                xidx=0;yidx=0;
//                break;
//            }
//
//            isIndexPage = true;
//        }
    }

    
    client.flush();                                   // Clear data stream of the 'client'
//    client.print("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n");

    client.print("HTTP/1.1 200 OK\r\n");    
    
//    if (isIndexPage)                                  // Send the 'index' page if it's needed
//        sendHtml(client, myIP);
//    else
        client.print("Ok!");

    client.print("\r\n");
    delay(1);

    Serial.println(">>>");                            // Print log message: the end of request processing
    return true;
}
