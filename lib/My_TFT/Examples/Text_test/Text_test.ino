#include <avr/io.h>
#include <util/delay.h>  //_delay_ms(500);
#include "MY_ST7735.h"
#include "batman.cpp"
#include "Rad_Zilla.c"


// DONT FORGET ABOUT "USER SETTINGS.H"


//#define MY_DEBUG

MY_ST7735 TFT(1);  //object


int main() {
  TFT.Init(1);  // initialize the display, argument - rotation (from 0 to 3)
  TFT.FillScreen(ST7735_BLACK);

  TFT.DrawArray(0, 0, batman_160x128, 160, 128, ST7735_WHITE, ST7735_BLACK);
  _delay_ms(1000);
  TFT.FillScreen(ST7735_BLACK);
  TFT.DrawColorArray(0,0,Rad_Zilla);
  _delay_ms(2000);
  TFT.FillScreen(ST7735_WHITE);
  TFT.DrawCircle(80,60,20,ST7735_RED);
  _delay_ms(500);
  TFT.FillCircle(80,60,20,ST7735_BLUE);
  _delay_ms(500);
  TFT.FillScreen(ST7735_WHITE);
  for (uint8_t i=0;i<128;i++) {
    TFT.DrawLine(0,0,160,i,ST7735_BLUE);
  }
  for (uint8_t i=0;i<160;i++) {
    TFT.DrawLine(0,0,160-i,128,ST7735_RED);
  }
  TFT.FillScreen(ST7735_WHITE);
  TFT.PrintString(0, 0, "ABCDEFGHIJKLM", 13, AF_FONT, 1, ST7735_BLACK, ST7735_WHITE);
  TFT.PrintString(0, 7, "NOPQRSTUVWXYZ", 13, AF_FONT, 1, ST7735_BLACK, ST7735_WHITE);
  TFT.PrintString(0, 21, "EBATb", 5, AF_FONT, 2, ST7735_BLACK, ST7735_WHITE);
  TFT.PrintString(0, 49, "EBATb", 5, AF_FONT, 3, ST7735_BLACK, ST7735_WHITE);
  _delay_ms(3000);
  TFT.FillScreen(ST7735_WHITE);
  TFT.PrintString(0, 0, "ABCDEFGHIJK", 11, SEV_SEG_FONT, 1, ST7735_BLACK, ST7735_WHITE);
  TFT.PrintString(0, 16, "LMNOPQRSTUV", 11, SEV_SEG_FONT, 1, ST7735_BLACK, ST7735_WHITE);
  TFT.PrintString(0, 32, "XWYZ", 4, SEV_SEG_FONT, 1, ST7735_BLACK, ST7735_WHITE);
  TFT.PrintString(0, 48, "0123456789", 10, SEV_SEG_FONT, 1, ST7735_BLACK, ST7735_WHITE);
  TFT.PrintString(0, 64, "AUW1234", 7, SEV_SEG_FONT, 2, ST7735_BLACK, ST7735_WHITE);
  TFT.PrintString(0, 88, "AU123", 5, SEV_SEG_FONT, 3, ST7735_BLACK, ST7735_WHITE);

  while (1) {
  } 
}
