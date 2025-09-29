#include <PFrame.h>
#include <WiFi.h>
#include <HTTPClient.h>

const char * ssid     = "chenHouse2.0";
const char * password = "j5t2jj2p4zbr";
const char * url      = "http://192.168.1.162/bmp";

void setup() {
    M5.begin();
    WiFi.begin(ssid, password);
    M5.Ink.end();
    delay(1000);
    while (WL_CONNECTED != WiFi.status()) {
      Serial.println("connecting to Wi-Fi ...");
      delay(1000);
    }
    
    HTTPClient http;

    http.begin(url);
    int httpCode = http.GET();
    if (httpCode > 0) {
      if (httpCode == HTTP_CODE_OK) {
        int len = http.getSize();
        Serial.printf("image size = %dB\n", len);
      
        uint8_t * buf = (uint8_t *)malloc(len * sizeof(uint8_t));
        uint8_t * ptr = buf;
        if(buf){
          Serial.print("Noop");
        }
//        WiFiClient * stream = http.getStreamPtr();
//        int left = len;
//        while (http.connected() && (left > 0 || len == -1)) {
//          size_t size = stream->available();
//          if (size) {
//            int s = ((size > len) ? len : size);
//            int c = stream->readBytes(ptr, s);
//            ptr += c;
//            if (left > 0) { left -= c; }
//          }
//        }
        //M5.Ink.drawJpg(buf, len);
    
//        free(buf);
//        buf = NULL;
      }
    } else {
      Serial.printf("[HTTP] GET... failed, error: %s\n", http.errorToString(httpCode).c_str());
    }
    http.end(); 
//    M5.Ink.refresh();
}

void loop() {


}
