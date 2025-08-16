#ifndef _My_ST7735_H
#define _My_ST7735_H

#include "UserSettings.h"

#define ST7735_TFTWIDTH  128
#define ST7735_TFTHEIGHT 160

#define MADCTL_MY  0x80
#define MADCTL_MX  0x40
#define MADCTL_MV  0x20
#define MADCTL_ML  0x10
#define MADCTL_RGB 0x00
#define MADCTL_MH  0x04

#define ST7735_NOP     0x00
#define ST7735_SWRESET 0x01
#define ST7735_RDDID   0x04
#define ST7735_RDDST   0x09

#define ST7735_SLPIN   0x10
#define ST7735_SLPOUT  0x11
#define ST7735_PTLON   0x12
#define ST7735_NORON   0x13

#define ST7735_INVOFF  0x20
#define ST7735_INVON   0x21
#define ST7735_DISPOFF 0x28
#define ST7735_DISPON  0x29
#define ST7735_CASET   0x2A
#define ST7735_RASET   0x2B
#define ST7735_RAMWR   0x2C
#define ST7735_RAMRD   0x2E

#define ST7735_PTLAR   0x30
#define ST7735_COLMOD  0x3A
#define ST7735_MADCTL  0x36

#define ST7735_FRMCTR1 0xB1
#define ST7735_FRMCTR2 0xB2
#define ST7735_FRMCTR3 0xB3
#define ST7735_INVCTR  0xB4
#define ST7735_DISSET5 0xB6

#define ST7735_PWCTR1  0xC0
#define ST7735_PWCTR2  0xC1
#define ST7735_PWCTR3  0xC2
#define ST7735_PWCTR4  0xC3
#define ST7735_PWCTR5  0xC4
#define ST7735_VMCTR1  0xC5

#define ST7735_RDID1   0xDA
#define ST7735_RDID2   0xDB
#define ST7735_RDID3   0xDC
#define ST7735_RDID4   0xDD

#define ST7735_PWCTR6  0xFC

#define ST7735_GMCTRP1 0xE0
#define ST7735_GMCTRN1 0xE1
                                            
#define ST7735_BLACK       0x0000      /*   0,   0,   0 */
#define ST7735_NAVY        0x000F      /*   0,   0, 128 */
#define ST7735_DARKGREEN   0x03E0      /*   0, 128,   0 */
#define ST7735_DARKCYAN    0x03EF      /*   0, 128, 128 */
#define ST7735_MAROON      0x7800      /* 128,   0,   0 */
#define ST7735_PURPLE      0x780F      /* 128,   0, 128 */
#define ST7735_OLIVE       0x7BE0      /* 128, 128,   0 */
#define ST7735_LIGHTGREY   0xC618      /* 192, 192, 192 */
#define ST7735_DARKGREY    0x7BEF      /* 128, 128, 128 */
#define ST7735_BLUE        0x001F      /*   0,   0, 255 */
#define ST7735_GREEN       0x07E0      /*   0, 255,   0 */
#define ST7735_CYAN        0x07FF      /*   0, 255, 255 */
#define ST7735_RED         0xF800      /* 255,   0,   0 */
#define ST7735_MAGENTA     0xF81F      /* 255,   0, 255 */
#define ST7735_YELLOW      0xFFE0      /* 255, 255,   0 */
#define ST7735_WHITE       0xFFFF      /* 255, 255, 255 */
#define ST7735_ORANGE      0xFD20      /* 255, 165,   0 */
#define ST7735_GREENYELLOW 0xAFE5      /* 173, 255,  47 */
#define ST7735_PINK        0xF81F


#define FONT_5x7_WIDTH 5
#define FONT_5x7_HEIGHT 7
#define FONT_5x7_GAP 1

#define FONT_12x16_WIDTH 12
#define FONT_12x16_HEIGHT 16
#define FONT_12x16_GAP 2

#define FONT_17x24_WIDTH 17
#define FONT_17x24_HEIGHT 24
#define FONT_17x24_GAP 2

#define FONT_23x32_WIDTH 23
#define FONT_23x32_HEIGHT 32
#define FONT_23x32_GAP 3

#define BMP_BUFF_SIZE 64

#define AF_FONT 1
#define SEV_SEG_FONT 2

#define MY_Round(x) ((x) >= 0 ? (uint8_t)((x) + 0.5) : (uint8_t)((x)-0.5))

class MY_ST7735 {

 public:
  uint8_t _width,_height; //limits

  void     
		Init(uint8_t rotation),
		
		DrawPixel(uint8_t x, uint8_t y, uint16_t color),//no range protection
		DrawFastVLine(uint8_t x, uint8_t y, uint8_t h, uint16_t color),
		DrawFastHLine(uint8_t x, uint8_t y, uint8_t w, uint16_t color),
		DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color),
        DrawRect(uint8_t x, uint8_t y,uint8_t w, uint8_t h, uint16_t color),
        FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h,uint16_t color),
		DrawRoundRect(uint8_t x0, uint8_t y0, uint8_t w, uint8_t h, uint16_t color),
		FillRoundRect(uint8_t x0, uint8_t y0, uint8_t w, uint8_t h, uint16_t color),
        FillScreen(uint16_t color),
        DrawRomb(uint8_t x, uint8_t y, uint8_t r, uint16_t color),
        DrawCircle(uint8_t x, uint8_t y, uint8_t r, uint16_t color),
		FillCircle(uint8_t x, uint8_t y, uint8_t r, uint16_t color),
		DrawArray(const uint8_t *array,int8_t x, int8_t y,uint8_t array_width, uint8_t array_height, uint16_t color, uint16_t bg_color),
		DrawColorArray(const uint16_t *array,int8_t x, int8_t y),
		
		PrintString(const char *string,uint8_t string_length,uint8_t font,uint8_t size,uint8_t x,uint8_t y,uint16_t color,uint16_t bg_color),
		PrintUint8(uint8_t num,uint8_t font,uint8_t size,uint8_t x,uint8_t y,uint16_t color,uint16_t bg_color),
		PrintInt(int num,uint8_t num_quant,uint8_t font,uint8_t size,uint8_t x,uint8_t y,uint16_t color,uint16_t bg_color),
		PrintFloat(float num,uint8_t font,uint8_t size,uint8_t x,uint8_t y,uint16_t color,uint16_t bg_color),
		
		DrawBar(float num,float num_max,uint8_t x, uint8_t y,uint8_t width,uint8_t length,uint16_t color,uint16_t stroke_color,uint16_t bg_color),
		DrawGraphStroke(uint8_t num1_max,uint8_t num_max2),
		DrawGraph(bool *start_flag,float num1,uint8_t num1_max,float num2,uint8_t num2_max);
private:
		inline void SPI_Transmit(uint8_t);
	void
		SendCommand(uint8_t c),
		SendData(uint8_t d),
		
		SetAddrWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1),
        PushColor(uint16_t color),
		PushColors(uint16_t *data, uint8_t len),
		SetRotation(uint8_t r),
        InvertDisplay(bool i),

		PrintChar(unsigned char c,uint8_t font,uint8_t size,uint8_t x, uint8_t y,uint16_t color,uint16_t bg_color);
};
extern MY_ST7735 TFT;
#endif