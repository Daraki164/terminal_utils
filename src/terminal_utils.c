#include <terminal_utils.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

STRUCT_RECT_LIST gstRectList;

int iDrawCentered(int iType, const char *pszText, int iLine){
  PSTRUCT_RECT pstRect;
  int iSpaces; 
  int iLen;
  int ii;
  
  if((pstRect = pstGetRect(iType)) == NULL) return 1;

  int iWidth = pstRect->iWidth - 2;

  if(iLine > pstRect->iHeight || iLine <= 0)  return 1;
  if(strlen(pszText) > iWidth) return 1;

  vGotoXY(pstRect -> iX + iLine, pstRect -> iY + 1);
  printf("%s%d%s",ANSI_PREFIX_INIT, pstRect->iBGColor, ANSI_LINE_END);
  printf("%s%d%s",ANSI_PREFIX_INIT, pstRect->iTColor, ANSI_LINE_END);


  iLen = (int)strlen(pszText);
  iSpaces = (iWidth - iLen) / 2;
  if(iSpaces < 0) iSpaces = 0;

  for(ii = 0; ii < iSpaces; ii++) putchar(' ');     
    printf("%s", pszText);
   
  printf(ANSI_RESET);
  return 0;
}

int iDrawLine(int iType, const char *pszText, int iLine){
  PSTRUCT_RECT pstRect;

  if((pstRect = pstGetRect(iType)) == NULL) return 1;
  if(iLine > pstRect->iHeight || iLine <= 0)  return 1;
  if(strlen(pszText) > pstRect->iWidth) return 1;

  vGotoXY(pstRect -> iX + iLine, pstRect -> iY + 1);
  printf("%s%d%s",ANSI_PREFIX_INIT, pstRect->iBGColor, ANSI_LINE_END);
  printf("%s%d%s",ANSI_PREFIX_INIT, pstRect->iTColor, ANSI_LINE_END);
  
  printf("%s", pszText);

  printf(ANSI_RESET);
  return 0;
}

void vFreeRectList(){
  PSTRUCT_RECT pstWorkRect = gstRectList.pstFirst;

  while(pstWorkRect != NULL){
    PSTRUCT_RECT pstLast = pstWorkRect->pstNext;
    free(pstWorkRect);
    pstWorkRect = pstLast;
  }
  vInitRectList();
}

void vFreeRect(PSTRUCT_RECT pstRect){
  if(pstRect)
    free(pstRect);
}

void vInitRectList(){
  gstRectList.pstFirst = gstRectList.pstLast = NULL;
}

int iCreateRect(
  int iType,
  int iX,
  int iY,
  int iWidth,
  int iHeight,
  int iBGColor,
  int iTColor
){
  PSTRUCT_RECT pstNew = malloc(sizeof(STRUCT_RECT));
  if(pstNew == NULL) return -1;

  pstNew-> iType    = iType;
  pstNew-> iX       = iX;
  pstNew-> iY       = iY;
  pstNew-> iWidth   = iWidth;
  pstNew-> iHeight  = iHeight;
  pstNew-> iBGColor = iBGColor;
  pstNew-> iTColor  = iTColor;
  pstNew-> pstNext  = NULL;
  
  if(gstRectList.pstFirst == NULL) 
    gstRectList.pstFirst = gstRectList.pstLast = pstNew;
  else{
    gstRectList.pstLast->pstNext = pstNew;
    gstRectList.pstLast = pstNew;
  }

  return 0;
}

PSTRUCT_RECT pstGetRect(int iType){
  PSTRUCT_RECT pstWork = gstRectList.pstFirst;
  if(pstWork == NULL) return NULL;

  for(; pstWork != NULL ; pstWork = pstWork->pstNext){
    if(pstWork->iType == iType) return pstWork;
  }
  return NULL;
}

int iGetBGColor(int iType){
  return pstGetRect(iType) != NULL ? pstGetRect(iType)->iBGColor : NO_COLOR;
}

int iGetTColor(int iType){
  return pstGetRect(iType) != NULL ? pstGetRect(iType)->iTColor : NO_COLOR;
}

//void vFillRect(int iX, int iY, int iWidth, int iHeight, const char *pszColor){
void vFillRect(int iType){
  int iRow, iCol;
  int iX;
  int iY;
  int iWidth;
  int iHeight;
  char szColor[8];

  PSTRUCT_RECT pstRect;

  if((pstRect = pstGetRect(iType)) == NULL) return;

  iX = pstRect->iX;
  iY = pstRect->iY;
  iWidth = pstRect->iWidth;
  iHeight = pstRect->iHeight;
  
  sprintf(szColor, "%d", pstRect->iBGColor);

  if(iX < 1) iX = 1;
  if(iY < 1) iY = 1;
  if(iHeight < 1) iHeight = 1;

  if(iWidth >= 3) iWidth -= 2;
  else
    return;

  if(!bIsBGColor(szColor)) return;

  vPrintColor(szColor);
  for(iRow = iX; iRow <= iHeight; iRow++)
    for(iCol = iY; iCol <= iWidth; iCol++){
      vGotoXY(iX + iRow, iY + iCol);
      printf("%c", ' ');
    }
  printf(ANSI_RESET);
}

void vDrawBox(int iType){
  int iX;
  int iY;
  int iWidth;
  int iHeight;

  PSTRUCT_RECT pstRect;

  if((pstRect = pstGetRect(iType)) == NULL) return;

  iX = pstRect->iX;
  iY = pstRect->iY;
  iWidth = pstRect->iWidth;
  iHeight = pstRect->iHeight;
  

  vGotoXY(iX, iY);
  printf(BOX_TOP_LEFT);

  vDrawHLine(iX, iY + 1, iWidth - 2);
  printf(BOX_TOP_RIGHT);

  vDrawVLine(iX + 1, iY, iHeight);
  vDrawVLine(iX + 1, iY + iWidth - 1, iHeight);

  vGotoXY(iX + iHeight + 1, iY);
  printf(BOX_BOTTOM_LEFT);

  vDrawHLine(iX + iHeight + 1, iY + 1, iWidth - 2);
  printf(BOX_BOTTOM_RIGHT);
}

void vDrawVLine(int iX, int iY, int iHeight){
  int ii;

  for(ii = 0; ii < iHeight; ii++){
    vGotoXY(iX + ii, iY);
    printf("%s", BOX_VERTICAL);
  }
}

void vDrawHLine(int iX, int iY, int iWidth){
  int ii;

  vGotoXY(iX, iY);
  for(ii = 0; ii < iWidth; ii++)
    printf("%s", BOX_HORIZONTAL);
}

void vUpdateHP(int iHP, int iMaxHP, int iX, int iY){
  if(iHP < 0) iHP = 0;
  if(iMaxHP < 0) iMaxHP = 0;
  if(iHP > iMaxHP) iHP = iMaxHP;

  vGotoXY(iX, iY);
  printf("HP: %d/%d\n", iHP, iMaxHP);

  vGotoXY(iX + 1, iY);
  vPrintBar(iHP, iMaxHP, 20, BGCOLOR_RED);
}

void vUpdateStatus(const char *pszStatus){
  printf(CUR_CLEAR_LINE_FINAL);
  printf("STATUS: %s", pszStatus);
}

void vShowCursor(int bShow){
  if(bShow)
    printf(CUR_SHOW);
  else
    printf(CUR_HIDE);
}

void vSaveCursor(void){
  printf(CUR_SAVE);
}

void vRestoreCursor(void){
  printf(CUR_RESTORE);
}

void vClearLine(void){
  printf(CLEAR_FULL_LINE);
}

void vClearScreen(void){
  printf(CLEAR_SCREEN);
  vGotoXY(1,1);
}

void vGotoXY(int iX, int iY){
  printf("%s%d;%d%s", ANSI_PREFIX_INIT, iX, iY, CUR_LINE_END);
}

void vPrintColor(const char *pszColor){
  printf("%s%s%s", ANSI_PREFIX_INIT, pszColor, ANSI_LINE_END);
}

int bIsBGColor(const char *pszColor){
  if(atoi(pszColor) < atoi(BGCOLOR_BLACK) || atoi(pszColor) > atoi(BGCOLOR_WHITE)) return 0;
  
  return 1;
}

int bIsTColor (const char *pszColor){
  if(atoi(pszColor) < atoi(TCOLOR_BLACK) || atoi(pszColor) > atoi(TCOLOR_WHITE)) return 0;
  
  return 1;
}

void vPrintFormatted(const char *pszText, ...){
  va_list args;
  const char *pszAttr;

  if (pszText == NULL)
    return;

  va_start(args, pszText);

  while ((pszAttr = va_arg(args, const char *)) != ANSI_END){
    if(bIsTColor(pszAttr) || bIsBGColor(pszAttr))
      vPrintColor(pszAttr);

    else
      printf(pszAttr);
  }

  va_end(args);
  printf(pszText);
  printf(ANSI_RESET);
}

void vPrintProgress(int iPercent){
  char szPercent[4];
  if(iPercent < 0) iPercent = 0;
  if(iPercent > 100) iPercent = 100;

  vPrintLine("Progresso: ", 0);
  snprintf(szPercent, sizeof(szPercent), "%d", iPercent);

  printf("%3.3s%%\r", szPercent);

  fflush(stdout);
}

void vPrintCentered(const char *pszText, int iWidth, ...){
  int iSpaces; 
  int iLen;
  int ii;

  va_list args;
  
  const char *pszAttr;

  if(iWidth <= 0 || pszText == NULL) return;

  iLen = (int)strlen(pszText);
  iSpaces = (iWidth - iLen) / 2;
  if(iSpaces < 0) iSpaces = 0;
  
  va_start(args, iWidth);
  while ((pszAttr = va_arg(args, const char *)) != ANSI_END) {
    if(bIsTColor(pszAttr) || bIsBGColor(pszAttr))
      vPrintColor(pszAttr);
    else
      printf(pszAttr);
  }
  va_end(args);

  for (ii = 0; ii < iSpaces; ii++) putchar(' ');     
    printf("%s", pszText);

  for (ii = 0; ii < iWidth - iLen - iSpaces; ii++)
    putchar(' ');

  printf(ANSI_RESET);
}

void vPrintSeparator(char cChar, int iWidth){
  for(; iWidth >= 0; iWidth--)
    iWidth ? printf("%c", cChar) : printf("\n");
}

void vPrintLine(const char *pszText, int bNewLine){
  bNewLine ? printf("%s\n", pszText) : printf("%s", pszText);
}
void vPrintBar(int iValue, int iMax, int iWidth, const char *pszColor){
  double dFullBar;
  char *szBar;
  int ii = 0;
  
  if(!bIsBGColor(pszColor))return;

  if(iWidth > 100) iWidth = 100;
  if(iMax <= 0 || iWidth <= 0) return;

  if(iValue < 0) iValue = 0;
  if(iValue > iMax) iValue = iMax;

  szBar = calloc(iWidth + 3, sizeof(char));
  if(szBar == NULL) return;
 
  dFullBar = ((double)iValue / (double)iMax) * iWidth;    /*deu até fome*/

  szBar[ii] = '[';

  for(ii = 1; ii <= iWidth; ii++)
      szBar[ii] = ' ';

  szBar[ii] = ']';

  for(ii = 0; ii <= iWidth +1; ii++){
    printf(ANSI_RESET);
    if(ii <= dFullBar && szBar[ii] == ' ')
      vPrintColor(pszColor);
      
    printf("%c", szBar[ii]);
  }
  free(szBar);
}