#include <PFrame.h>

const char* menuitem[]={"系統設定","設備列表","圖表資訊"};
bool        update=true;

typedef struct{
  const char** Item;
  uint8_t Num;
  uint8_t sel;  
  uint16_t xPos;
  uint16_t yPos;
} MENU_t;

MENU_t RegMenu(const char** Item, uint8_t Num){
  MENU_t Temp;
  Temp.Item = Item;
  Temp.Num  = Num;
  return Temp;
}

MENU_t MainMenu;

void setup(){
  M5.begin();
  M5.Ink.InitClib(GxEPD_BLACK, GxEPD_WHITE);

  MainMenu = RegMenu(menuitem, sizeof(menuitem)/sizeof(char**));
  MainMenu.xPos = 20;
  MainMenu.yPos = 40;

  M5.Ink.firstPage();
  do{
    M5.Ink.setCursor(10,20);
    M5.Ink.print("menu test");
  }while(M5.Ink.nextPage());
  delay(500);
}

void loop(){
  M5.update();
  if (M5.BtnA.wasPressed()){
    if(MainMenu.sel==0){
      MainMenu.sel=2;
    }else{
      MainMenu.sel--;
    }
    update=true;
  }
  if (M5.BtnB.wasPressed()){
    Serial.print("B");
  }
  if (M5.BtnC.wasPressed()){
    if(MainMenu.sel==(MainMenu.Num-1)){
      MainMenu.sel=0;
    }else{
      MainMenu.sel++;
    }
    update=true;
  }
  if(update){
    renewMenu(MainMenu);
    update=false;
  }
}

void renewMenu(MENU_t &Menu){
  uint8_t Bg;
  uint8_t Fg;

  M5.Ink.setPartialWindow(Menu.xPos, Menu.yPos, 65, 45);
  M5.Ink.firstPage();
  do
  {
    for(int i=0; i<Menu.Num; i++){
      if(i==Menu.sel){
        Bg = GxEPD_BLACK;
        Fg = GxEPD_WHITE;
        M5.Ink.fillRect(Menu.xPos, Menu.yPos+i*15, 65, 15, Bg);
      }else{
        Bg = GxEPD_WHITE;
        Fg = GxEPD_BLACK;
      }
      M5.Ink.cSimPrint((char*)Menu.Item[i], Menu.xPos+5, Menu.yPos+i*15+2, Fg);
    }
    M5.Ink.drawRect(Menu.xPos, Menu.yPos, 65, 45, GxEPD_BLACK);
  }while (M5.Ink.nextPageBW());
  M5.Ink.powerOff();
}
