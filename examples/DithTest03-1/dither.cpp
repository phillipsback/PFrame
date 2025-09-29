#include "dither.h"

extern PFrame M5;

uint8_t  Buf_Scr[2][100];
int   Buf_Line[800][2][3];
int   PalColor[3][3]={{127,127,127},
                         {  0,  0,  0},
                         {127,  0,  0}}; 
uint8_t  newLine, oldLine;
uint16_t _Width;

uint8_t  toGray(uint8_t R, uint8_t G, uint8_t B){
	float fR = R;
	float fG = G;
	float fB = B;
	float fVal=0;

	fVal = 0.299*fR + 0.587*fG + 0.114*fB;
	if(fVal > 255.0){ fVal=255.0f; }
  
	return (uint8_t)fVal;
}
int Dist(int* C1, int* C2){
  int eR = (C1[0]-C2[0]);
  int eG = (C1[1]-C2[1]);
  int eB = (C1[2]-C2[2]);
  int rtnVal = (eR*eR + eG*eG + eB*eB);

  return rtnVal;
}
uint8_t  NearColor(int* Color){
  int     minDist = 0xFFFFFF;
  int     tmpDist;
  uint8_t idx=0;
    
  for(int i=0; i<3; i++){
    tmpDist = Dist(Color, PalColor[i]);
    
    if(tmpDist < minDist){
      idx=i;
      minDist = tmpDist;
    }
  }
  return idx;
}
void     adjColor(int* tgr, int errR, int errG, int errB, int wt){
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
void     setColor(uint16_t idx, uint8_t Palidx){
  int* newColor = PalColor[Palidx];
  int* oldColor = Buf_Line[idx][oldLine];
  int w0 = 7;
  int w1 = 3;
  int w2 = 5;
  int w3 = 1;
  int errR = oldColor[0] - newColor[0];
  int errG = oldColor[1] - newColor[1];
  int errB = oldColor[2] - newColor[2];

  if(idx<_Width-1){
    adjColor(Buf_Line[idx+1][oldLine], errR, errG, errB, w0);
    adjColor(Buf_Line[idx+1][newLine], errR, errG, errB, w3);
  }
  if(idx){
    adjColor(Buf_Line[idx-1][newLine], errR, errG, errB, w1);
  }
    adjColor(Buf_Line[idx  ][newLine], errR, errG, errB, w2);
}

uint8_t valMap(uint8_t s0, uint8_t e0, uint8_t s1, uint8_t e1, uint8_t Val){
  float seq  = e0-s0;
  float scal = e1-s1;
  float rtnVal = (scal*Val)/seq;

  return (uint8_t)rtnVal;
}
void     procImg(int x, int y, IMG_t Image, bool isLv){
	uint16_t idx=0;
	uint8_t  offset;
	uint8_t  gVal;
	COLOR16_t srcTemp;
	COLOR8_t  blkTemp;
	COLOR8_t  redTemp;
	COLOR8_t* ptrTemp;

  oldLine=0;
  newLine=1;
  _Width = Image.Width;
  
	if(isLv){
		for(int j=0;j<Image.Height; j++){
			for(int i=0; i<Image.Width; i++){
				offset=i%8;
				if(offset==0){
					if(i>0||j>0){
						Buf_Scr[0][idx] = blkTemp.Val;
						Buf_Scr[1][idx] = redTemp.Val;
					}
					blkTemp.Val = 0;
					redTemp.Val = 0;
					idx=i/8;
				}
				srcTemp.Val = Image.Img[j*Image.Width+i];
				gVal = toGray(srcTemp.R, srcTemp.G, srcTemp.B);
				if(gVal>32){    // 白色
					continue;
				}else{
					if(gVal>=16){
						ptrTemp = &redTemp;  
					}else{
						ptrTemp = &blkTemp;
					}
				}
				switch(offset){
					case 0:
						ptrTemp->d0 = 1;
						break;
					case 1:
						ptrTemp->d1 = 1;
						break;
					case 2:
						ptrTemp->d2 = 1;
						break;
					case 3:
						ptrTemp->d3 = 1;
						break;
					case 4:
						ptrTemp->d4 = 1;
						break;
					case 5:
						ptrTemp->d5 = 1;
						break;
					case 6:
						ptrTemp->d6 = 1;
						break;
					case 7:
						ptrTemp->d7 = 1;
						break;
				}
			}
			M5.Ink.writeImage(&Buf_Scr[0][0], &Buf_Scr[1][0], x, j+y, Image.Width, 1, true, false, false);  
		}
	}else{
		for(int j=0; j<Image.Height; j++){
			for(int i=0; i<Image.Width; i++){
        if(j==0){
				  srcTemp.Val = Image.Img[j*Image.Width+i];
				  Buf_Line[i][oldLine][0] = valMap(0, 31, 0, 127, srcTemp.R);
				  Buf_Line[i][oldLine][1] = valMap(0, 63, 0, 127, srcTemp.G);
				  Buf_Line[i][oldLine][2] = valMap(0, 31, 0, 127, srcTemp.B);
        }
				if(j<scrH-1){
					srcTemp.Val = Image.Img[(j+1)*Image.Width+i];
					Buf_Line[i][newLine][0] = valMap(0, 31, 0, 127, srcTemp.R);
					Buf_Line[i][newLine][1] = valMap(0, 63, 0, 127, srcTemp.G);
					Buf_Line[i][newLine][2] = valMap(0, 31, 0, 127, srcTemp.B);
				}
			}
			for(int i=0; i<Image.Width; i++){
				offset=i%8;
				if(offset==0){
					if(i>0||j>0){
						Buf_Scr[0][idx] = blkTemp.Val;
						Buf_Scr[1][idx] = redTemp.Val;
					}
					blkTemp.Val = 0;
					redTemp.Val = 0;
				}
				idx=i/8;

				gVal = NearColor(Buf_Line[i][oldLine]);
				setColor(i, gVal);
				switch(gVal){
					case 0:           // 白色
						continue;
						break;
					case 1:           // 黑色
						ptrTemp = &blkTemp;
						break;
					case 2:           // 紅色
						ptrTemp = &redTemp;
						break;
				}

				switch(offset){
					case 0:
						ptrTemp->d0 = 1;
						break;
					case 1:
						ptrTemp->d1 = 1;
						break;
					case 2:
						ptrTemp->d2 = 1;
						break;
					case 3:
						ptrTemp->d3 = 1;
						break;
					case 4:
						ptrTemp->d4 = 1;
						break;
					case 5:
						ptrTemp->d5 = 1;
						break;
					case 6:
						ptrTemp->d6 = 1;
						break;
					case 7:
						ptrTemp->d7 = 1;
						break;
				}
			}
      M5.Ink.writeImage(&Buf_Scr[0][0], &Buf_Scr[1][0], x, j+y, Image.Width, 1, true, false, false); 
      newLine = oldLine;
      oldLine = 1-oldLine;
		}
	}
}
