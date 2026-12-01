#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <terminal_utils.h>

int main(void){
  int iOk = 1;

  vInitRectList();

  /* 1) posicionamento */
  vGotoXY(15, 4);
  printf("X");

  /* 2) painel 8x5 em (5,3) */
  if(iCreateRect(1, 5, 3, 8, 5, COLOR_BG_BLUE, COLOR_FG_WHITE) != 0) return 1;
  vDrawBox(1);
  vFillRect(1);

  /* 3) escrita delimitada */
  iDrawLine(1, "ABCDEF", 1);
  iDrawLine(1, "OK", 1);          /* OK + 4 espacos azuis */
  iDrawCentered(1, "AB", 2);      /* 2 espacos, AB, 2 espacos */

  /* 4) preenchimento livre */
  vFillArea(20, 5, 2, 1, COLOR_BG_MAGENTA);

  /* 5) casos invalidos: devem retornar 1 e nao escrever */
  iOk &= (iDrawLine(1, "ABCDEFG", 1) == 1);
  iOk &= (iDrawLine(1, "AB", 0)      == 1);
  iOk &= (iDrawLine(1, "AB", 4)      == 1);
  iOk &= (iDrawLine(1, NULL, 1)      == 1);
  iOk &= (iCreateRect(1, 5, 3, 8, 5, COLOR_BG_BLUE, COLOR_FG_WHITE) == 1);
  iOk &= (iCreateRect(2, 12, 1, 2, 2, COLOR_BG_BLUE, COLOR_FG_WHITE) == 1);
  iOk &= (iCreateRect(3, 12, 1, 3, 3, 99, COLOR_FG_WHITE) == 1);

  /* 6) resultados fora do painel */
  vGotoXY(1, 10);
  vPrintFormatted("100% OK", TCOLOR_GREEN, ANSI_END);
  vPrintLine("", 1);

  printf("casos invalidos: %s\n", iOk ? "todos retornaram 1" : "ERRO");
  printf("bIsBGColor: NULL=%d 42abc=%d 42=%d\n",
         bIsBGColor(NULL), bIsBGColor("42abc"), bIsBGColor("42"));

  vPrintLine("barras 0/50/100:", 1);
  vPrintBar(0,   100, 10, BGCOLOR_RED); vPrintLine("", 1);
  vPrintBar(50,  100, 10, BGCOLOR_RED); vPrintLine("", 1);
  vPrintBar(100, 100, 10, BGCOLOR_RED); vPrintLine("", 1);

  /* 7) liberar duas vezes, consultar, recriar e liberar */
  vFreeRectList();
  vFreeRectList();
  printf("apos free: pstGetRect(1)=%s cor=%d\n",
         pstGetRect(1) == NULL ? "NULL" : "NAO-NULO", iGetBGColor(1));
  iCreateRect(1, 5, 3, 8, 5, COLOR_BG_BLUE, COLOR_FG_WHITE);
  vFreeRectList();

  /* 8) restaurar terminal */
  printf("%s", ANSI_RESET);
  vShowCursor(1);
  fflush(stdout);
  return 0;
}