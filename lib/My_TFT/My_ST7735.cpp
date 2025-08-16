/*My first library
v 1 - 08.2024 , Philippines 
It was very hard and i know that a lot of errors/mistakes/not optimized come in here.
If you dont see some figure/text after code input, there is screen limits protection.
Librbary is a mix of adafruit, TFT_Master, Gyver_OLED libs.
Optimization/improvement possibilities:
*DrawString looks bulky, mayby there is a way to solve this.
*Include one more font (classic one) and 3 sizes for it.
*Do simething with Init func. I like the adafruit example with a progmem array and a cicle. I did this only for better understanding
*Float fuct is big compromise for more optimization, it looks like a child did it.
*/

//#define pgm_read_byte(addr) (*(const unsigned char *)(addr))

#include <avr/io.h>
#include <avr/pgmspace.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#include "My_ST7735.h"
#include "My_font.c"
 
#include <Print.h>
#include <math.h>


//////////////////////////////////////////
//#define MY_DEBUG
//////////////////////////////////////////


// Auto object
MY_ST7735 TFT = MY_ST7735(); 




// Initialization code common to both 'B' and 'R' type displays
void MY_ST7735::Init(uint8_t rotation) 
{

    ST7735_DC_PIN_TO_OTPUT;
    ST7735_CS_PIN_1; //to enable the internal pull-up resistor
    ST7735_CS_PIN_TO_OTPUT;
    // Warning: if the SS pin ever becomes a LOW INPUT then SPI
    // automatically switches to Slave, so the data direction of
    // the SS pin MUST be kept as OUTPUT.
    SPCR |= (1<<MSTR);  // SPI as master
    SPCR |= (1<<SPE);   // enable SPI
	SPCR &= ~((1<<SPR1)|(1<<SPR0)); //SPR1,0 - 0,0 full speed
	SPSR |= (1<<SPI2X); //double speed bit, maximum power
    // Set direction register for SCK and MOSI pin.
    // MISO pin automatically overrides to INPUT.
    // By doing this AFTER enabling SPI, we avoid accidentally
    // clocking in a single bit since the lines go directly
    // from "input" to SPI control.
	SPI_PINS_TO_OUTPUT;
    ST7735_RESET_PIN_TO_OTPUT;
    ST7735_RESET_PIN_1;
    _delay_ms(5);
    ST7735_RESET_PIN_0;
    _delay_ms(20);
    ST7735_RESET_PIN_1;
    _delay_ms(150);
	
    //CommandList(Gcmd);
  SendCommand(ST7735_SWRESET);  
  _delay_ms(150);

  SendCommand(ST7735_SLPOUT);  
  _delay_ms(500);

  SendCommand(ST7735_FRMCTR1);
  SendData(0x01);
  SendData(0x2C);
  SendData(0x2D);

  SendCommand(ST7735_FRMCTR2);
  SendData(0x01);
  SendData(0x2C);
  SendData(0x2D);

  SendCommand(ST7735_FRMCTR3);
  SendData(0x01);
  SendData(0x2C);
  SendData(0x2D);
  SendData(0x01);
  SendData(0x2C);
  SendData(0x2D);

  SendCommand(ST7735_INVCTR);
  SendData(0x07);

  SendCommand(ST7735_PWCTR1);
  SendData(0xA2);
  SendData(0x02);
  SendData(0x84);

  SendCommand(ST7735_PWCTR2);
  SendData(0xC5);

  SendCommand(ST7735_PWCTR3);
  SendData(0x0A);
  SendData(0x00);

  SendCommand(ST7735_PWCTR4);
  SendData(0x8A);
  SendData(0x2A);

  SendCommand(ST7735_PWCTR5);
  SendData(0x8A);
  SendData(0xEE);

  SendCommand(ST7735_VMCTR1);
  SendData(0x0E);

  SendCommand(ST7735_INVOFF);

  SendCommand(ST7735_MADCTL);
  SendData(0xC0);

  SendCommand(ST7735_COLMOD);
  SendData(0x05);

  SendCommand(ST7735_GMCTRP1);
  SendData(0x02);
  SendData(0x1c);
  SendData(0x07);
  SendData(0x12);
  SendData(0x37);
  SendData(0x32);
  SendData(0x29);
  SendData(0x2d);
  SendData(0x29);
  SendData(0x25);
  SendData(0x2B);
  SendData(0x39);	
  SendData(0x00);
  SendData(0x01);
  SendData(0x03);
  SendData(0x10);

  SendCommand(ST7735_GMCTRN1);
  SendData(0x03);
  SendData(0x1d);
  SendData(0x07);
  SendData(0x06);
  SendData(0x2E);
  SendData(0x2C);
  SendData(0x29);
  SendData(0x2D);
  SendData(0x2E);
  SendData(0x2E);
  SendData(0x37);
  SendData(0x3F);	
  SendData(0x00);
  SendData(0x00);
  SendData(0x02);
  SendData(0x10);

  SendCommand(ST7735_NORON);
  _delay_ms(10);

  SendCommand(ST7735_DISPON);
  _delay_ms(100);
	SetRotation(rotation);
	
}



//Draw one pixel
void MY_ST7735::DrawPixel(uint8_t x, uint8_t y, uint16_t color) 
{ 
//no range protection
  SetAddrWindow(x,y,x+1,y+1);
  ST7735_CS_PIN_0;
  SPI_Transmit(color >> 8);
  SPI_Transmit(color);
  ST7735_CS_PIN_1;
}

// Vertical line drawing
void MY_ST7735::DrawFastVLine(uint8_t x, uint8_t y, uint8_t h, uint16_t color) 
{
  if((x >= _width) || (y >= _height)) return;
  if((y+h-1) >= _height) h = _height-y;
  SetAddrWindow(x, y, x, y+h-1);
  ST7735_CS_PIN_0;
  while (h--) {
    SPI_Transmit(color >> 8);
    SPI_Transmit(color);
  }
  ST7735_CS_PIN_1;
}

// Horizontal line drawing
void MY_ST7735::DrawFastHLine(uint8_t x, uint8_t y, uint8_t w,uint16_t color) 
{
  if(y >= _height||(x+w-1) >= _width) return;
  SetAddrWindow(x, y, x+w-1, y);
  ST7735_CS_PIN_0;
  while (w--) {
    SPI_Transmit(color >> 8);
    SPI_Transmit(color);
  }
  ST7735_CS_PIN_1;
}

void MY_ST7735::DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color) 
{
        if (x0 == x1) DrawFastVLine(x0, y0, y1-y0, color);
        else if (y0 == y1) DrawFastHLine(y0, x0, x1-x0, color);
        else {
            int sx, sy, e2, err;
            int dx = abs(x1 - x0);
            int dy = abs(y1 - y0);
            sx = (x0 < x1) ? 1 : -1;
            sy = (y0 < y1) ? 1 : -1;
            err = dx - dy;
            for (;;) {
                DrawPixel(x0, y0, color);
                if (x0 == x1 && y0 == y1) return;
                e2 = err<<1;
                if (e2 > -dy) { 
                    err -= dy; 
                    x0 += sx; 
                }
                if (e2 < dx) { 
                    err += dx; 
                    y0 += sy; 
                }
            }
        }
}

//Rectangle drawing
void MY_ST7735::DrawRect(uint8_t x, uint8_t y,uint8_t w, uint8_t h, uint16_t color) 
{
  DrawFastHLine(x, y, w, color);
  DrawFastHLine(x, y+h-1, w, color);
  DrawFastVLine(x, y, h, color);
  DrawFastVLine(x+w-1, y, h, color);
}

//Filled rectangle drawing
void MY_ST7735::FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h,uint16_t color) 
{
  if((x + w - 1) >= _width||(y + h - 1) >= _height) return;
  SetAddrWindow(x, y, x+w-1, y+h-1);
  ST7735_CS_PIN_0;
  for(y=h; y>0; y--) {
    for(x=w; x>0; x--) {
      SPI_Transmit(color >> 8);
      SPI_Transmit(color);
    }
  }
  ST7735_CS_PIN_1;
}


void MY_ST7735::DrawRoundRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color) 
{
  DrawFastHLine(x, y, w-1, color);
  DrawFastHLine(x, y+h-1, w-1, color);
  DrawFastVLine(x, y, h-1, color);
  DrawFastVLine(x+w-1, y, h-1, color);
    DrawPixel(x+1, y+1,color);
    DrawPixel(x+w-1, y+1,color);
    DrawPixel(x+w-1, y+h-1,color);
    DrawPixel(x+1, y+h-1,color);
}

void MY_ST7735::FillRoundRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color) 
{
    DrawFastVLine(x, y+2, y+h-2, color);
    DrawFastVLine(x+1, y+1, y+h-1, color);
    DrawFastVLine(x+w-1, y+1, y+h-1, color);
    DrawFastVLine(x+w, y+2, y+h-2, color);
    FillRect(x+2, y, x+w-2, y+h, color);
}


//Fill all screen, dont forget that 0 line of screen exists.
void MY_ST7735::FillScreen(uint16_t color) 
{
  FillRect(0, 0,  _width, _height, color);
}

//Circle drawing, Some algorithm is used.
void MY_ST7735::DrawCircle(uint8_t x, uint8_t y, uint8_t r, uint16_t color) 
{
        int f = 1 - r;
        int ddF_x = 1;
        int ddF_y = -2 * r;
        int x1 = 0;
        int y1 = r;
        
        DrawPixel(x, y + r, color);
        DrawPixel(x, y - r, color);
        DrawPixel(x + r, y, color);
        DrawPixel(x - r, y, color);		

        while (x1 < y1) {
            if(f >= 0) {
                y1--;
                ddF_y += 2;
                f += ddF_y;
            }
            x1++;
            ddF_x += 2;
            f += ddF_x;		
            DrawPixel(x + x1, y + y1,color);
            DrawPixel(x - x1, y + y1,color);
            DrawPixel(x + x1, y - y1,color);
            DrawPixel(x - x1, y - y1,color);			
            DrawPixel(x + y1, y + x1,color);
            DrawPixel(x - y1, y + x1,color);
            DrawPixel(x + y1, y - x1,color);
            DrawPixel(x - y1, y - x1,color);
        }
}  

//Circle drawing, Some algorithm is used.
void MY_ST7735::FillCircle(uint8_t x, uint8_t y, uint8_t r, uint16_t color) 
{
        int f = 1 - r;
        int ddF_x = 1;
        int ddF_y = -2 * r;
        int x1 = 0;
        int y1 = r;

        DrawFastHLine(x-r, y, 2*r+1, color);
        while (x1 < y1) {
            if(f >= 0) {
                y1--;
                ddF_y += 2;
                f += ddF_y;
            }
            x1++;
            ddF_x += 2;
            f += ddF_x;
            DrawFastHLine(x - x1, y + y1, x1*2+1, color);
            DrawFastHLine(x - x1, y - y1, x1*2+1, color);
            DrawFastHLine(x - y1, y + x1, y1*2+1, color);
            DrawFastHLine(x - y1, y - x1, y1*2+1, color);			
            
        }
} 

//DrawRomb fuct. I tried to make circle func, but i got this
void MY_ST7735::DrawRomb(uint8_t x, uint8_t y, uint8_t r, uint16_t color) 
{
	 if(x>=_width||y>=_height||(x+r)>=_width||(y+r)>=_height) return;
	for (uint8_t i=0;i<=r;i++) {
    DrawPixel(x+i, (y+r)-i, ST7735_WHITE);
    DrawPixel(x+i, (y-r)+i, ST7735_WHITE);

    DrawPixel(x-i, (y+r)-i, ST7735_WHITE);
    DrawPixel(x-i, (y-r)+i, ST7735_WHITE);
	}
}
  

//Monochrome array drawing. Height should be integer after division on 8.
void MY_ST7735::DrawArray(const uint8_t *array,int8_t x, int8_t y,uint8_t array_width, uint8_t array_height, uint16_t color, uint16_t bg_color)
{
	if(array_width>_width||array_height>_height) return;
	uint8_t raw_mask;
	uint8_t raws_amount=array_height/8;
	for (uint8_t k = 0; k < raws_amount; k++) {
	SetAddrWindow(x, y + 8 * k, x + array_width - 1, y + 7 + 8 * k);
	for (uint8_t j = 0; j < 8; j++) {
	for (uint8_t i = 0; i < array_width; i++) {
		raw_mask=pgm_read_byte(&array[i+k*array_width]);
		raw_mask & 1 << j ? PushColor(color) : PushColor(bg_color);
		}
		}
		}	
}

//Color array drawing
void MY_ST7735::DrawColorArray(const uint16_t *array,int8_t x, int8_t y)
{
	//uint16_t pixel_color;
	uint16_t array_width = pgm_read_word(&array[1]);
	uint16_t array_height = pgm_read_word(&array[0]);

	uint16_t  pix_buffer[BMP_BUFF_SIZE];   // Pixel buffer (16 bits per pixel)
	SetAddrWindow(x, y, x + array_width - 1, y + array_height - 1);
	uint16_t nb = ((uint16_t)array_height * array_width) / BMP_BUFF_SIZE;// Work out the number whole buffers to send

	// Fill and send "nb" buffers to TFT
	for (uint8_t i = 0; i < nb; i++) {
		for (uint8_t j = 0; j < BMP_BUFF_SIZE; j++) {
		pix_buffer[j] = pgm_read_word(&array[i * BMP_BUFF_SIZE + j+2]);
		}
		PushColors(pix_buffer, BMP_BUFF_SIZE);
	}

	// Work out number of pixels not yet sent
	uint16_t np = ((uint16_t)array_height * array_width) % BMP_BUFF_SIZE;

	// Send any partial buffer left over
	if (np) {
		for (uint8_t i = 0; i < np; i++) {
			*(pix_buffer+i) = pgm_read_word(&array[nb * BMP_BUFF_SIZE + i+2]);
			PushColors(pix_buffer, np);
		}
	}
}





//String showing func. 	
void MY_ST7735::PrintString(const char *string,uint8_t string_length,uint8_t font,uint8_t size,uint8_t x,uint8_t y,uint16_t color,uint16_t bg_color)
{	
	switch (font) {
		case AF_FONT:
		if ((x+string_length*(FONT_5x7_WIDTH+FONT_5x7_GAP)*size)>=_width||(y+FONT_5x7_HEIGHT*size)>=_height) return;
		for (uint8_t i=0;i<=string_length-1;i++) {
		PrintChar(*string++,font,size,x+(FONT_5x7_WIDTH+FONT_5x7_GAP)*size*i,y,color,bg_color);
		}
		break;
		case SEV_SEG_FONT:
		if (size==1) {
		if ((x+string_length*(FONT_12x16_WIDTH+FONT_12x16_GAP))>=_width||(y+FONT_12x16_HEIGHT)>=_height) return;
		for (uint8_t i=0;i<string_length;i++) {
		PrintChar(*string++,font,size,x+i*(FONT_12x16_WIDTH+FONT_12x16_GAP),y,color,bg_color);
		}
		}
		if (size==2) {
		if ((x+string_length*(FONT_17x24_WIDTH+FONT_17x24_GAP))>=_width||(y+FONT_17x24_HEIGHT)>=_height) return;
		for (uint8_t i=0;i<string_length;i++) {
		PrintChar(*string++,font,size,x+i*(FONT_17x24_WIDTH+FONT_17x24_GAP),y,color,bg_color);
		}
		}
		if (size==3){
		if ((x+string_length*(FONT_23x32_WIDTH+FONT_23x32_GAP))>=_width||(y+FONT_23x32_HEIGHT)>=_height) return;
		for (uint8_t i=0;i<string_length;i++) {
		PrintChar(*string++,font,size,x+i*(FONT_23x32_WIDTH+FONT_23x32_GAP),y,color,bg_color);
		}
		}
		break;
	}
	/* //This looks better, but it adds +2 kbyte
	
		uint8_t font_width,font_height;
		
	switch (font) {
		case AF_FONT:
		if (size=1) {
		font_width=FONT_5x7_WIDTH+FONT_5x7_GAP;
		font_height=FONT_5x7_HEIGHT;
		} else {
			font_width=(FONT_5x7_WIDTH+FONT_5x7_GAP)*size;
			font_height=FONT_5x7_HEIGHT*size;
		}
		break;
		
		case SEV_SEG_FONT:
			switch (size) {
				case 1:
				font_width=(FONT_12x16_WIDTH+FONT_12x16_GAP);
				font_height=FONT_12x16_HEIGHT;
				break;
				
				case 2:
				font_width=(FONT_17x24_WIDTH+FONT_17x24_GAP);
				font_height=FONT_17x24_HEIGHT;
				break;
				
				case 3:
				font_width=(FONT_23x32_WIDTH+FONT_23x32_GAP);
				font_height=FONT_23x32_HEIGHT;
				break;
			}
		break;
	}
	if ((x+string_length*(font_width)*size)>_width||(y+font_height*size)>_height) return;			
	for (uint8_t i=0;i<string_length;i++) {
	PrintChar(x+i*(font_width),y,*string++,font,size,color,bg_color);
	}
}
*/
}

// This function occupites memory same like PrintInt, but it has right alignment
void MY_ST7735::PrintUint8(uint8_t num,uint8_t font,uint8_t size,uint8_t x,uint8_t y,uint16_t color,uint16_t bg_color) 
{
	char uint8_str[3];
	*(uint8_str+2) = (num % 10) + 48;
	num > 9 ? *(uint8_str+1) = ((num % 100) / 10) + 48 : *(uint8_str+1) = 32;
	num > 99 ? *uint8_str = ((num % 1000) / 100) + 48 : *uint8_str = 32;

	PrintString(uint8_str,3,font,size,x,y,color,bg_color);
}


//Int showing fuction
void MY_ST7735::PrintInt(int num,uint8_t num_quant,uint8_t font,uint8_t size,uint8_t x,uint8_t y,uint16_t color,uint16_t bg_color) 
{
  char int_str[num_quant];
  uint8_t num_max;
   if (num<99999) num_max=5;
   if (num<9999) num_max=4;
   if (num<999) num_max=3;
   if (num<99) num_max=2;
   if (num<9) num_max=1;
  itoa(num, int_str, 10);
  if (num_max<num_quant) {
    uint8_t num_count=num_quant;
    for (num_count;num_count>num_max;num_count--) {
      *(int_str+num_count)=32;
    }
  }
	PrintString(int_str,num_quant,font,size,x,y,color,bg_color);
}
	
//Float fuct. It is a big compromise to lower gap using signs (like comma).
void MY_ST7735::PrintFloat(float num,uint8_t font,uint8_t size,uint8_t x,uint8_t y,uint16_t color,uint16_t bg_color) 
{
	char float_str_whole[2];
	char float_str_fract[2];
	if (num < 0) {
		*float_str_whole = 32;
		*(float_str_whole+1) = 76;
		*float_str_fract = 79;
		*(float_str_fract+1) = 87;
	} else if (num > 100) {
		*float_str_whole = 72;
		*(float_str_whole+1) = 73;
		*float_str_fract = 71;
		*(float_str_fract+1) = 72;
	} else {
	uint8_t whole = (uint8_t)num; //uint8_t *whole_ptr=&whole;
	uint8_t fract = (MY_Round(((float)num - whole) * 100)); // Example: 32.29 -> whole = 32, fract = 29;
	*(float_str_fract+1) = (fract % 10) + 48;
	*float_str_fract = ((fract % 100) / 10) + 48;
	*(float_str_whole+1) = (whole % 10) + 48;
	whole > 9 ? *float_str_whole = ((whole % 100) / 10) + 48 : *float_str_whole = 32;
	}
	//print str on display
	switch (font) {
		case AF_FONT:
		PrintString(float_str_whole,2,font,size,x,y,color,bg_color);
		//FillRect(x+(FONT_5x7_WIDTH+1)*2*size,y*size,3*size,(FONT_5x7_HEIGHT-1)*size,bg_color);
		FillRect(x+(FONT_5x7_WIDTH+FONT_5x7_GAP)*size*2+1,y+(FONT_5x7_HEIGHT-1)*size,1*size,1*size,color);
		PrintString(float_str_fract,2,font,size,x+(FONT_5x7_WIDTH+FONT_5x7_GAP)*2*size+3*size,y,color,bg_color);
		break;
		case SEV_SEG_FONT:
		if (size==1) {
			PrintString(float_str_whole,2,font,size,x,y,color,bg_color);
			//FillRect(x+(FONT_12x16_WIDTH+FONT_12x16_GAP)*2,y,7,(FONT_12x16_HEIGHT),bg_color);
			FillRect(x+(FONT_12x16_WIDTH+FONT_12x16_GAP)*2,y+(FONT_12x16_HEIGHT-2),2,2,color);
			PrintString(float_str_fract,2,font,size,x+(FONT_12x16_WIDTH+FONT_12x16_GAP)*2+7,y,color,bg_color);
		}
		if (size==2) {
			PrintString(float_str_whole,2,font,size,x,y,color,bg_color);
			//FillRect(x+(FONT_17x24_WIDTH+FONT_17x24_GAP)*2,y,5,(FONT_17x24_HEIGHT),bg_color);
			FillRect(x+(FONT_17x24_WIDTH+FONT_17x24_GAP)*2,y+(FONT_17x24_HEIGHT-3),2,3,color);
			PrintString(float_str_fract,2,font,size,x+(FONT_17x24_WIDTH+FONT_17x24_GAP)*2+4,y,color,bg_color);
		}
		if (size==3){
			PrintString(float_str_whole,2,font,size,x,y,color,bg_color);
			//FillRect(x+(FONT_23x32_WIDTH+FONT_23x32_GAP)*2,y,7,(FONT_23x32_HEIGHT),bg_color);
			FillRect(x+(FONT_23x32_WIDTH+FONT_23x32_GAP)*2,y+(FONT_23x32_HEIGHT-4),4,4,color);
			PrintString(float_str_fract,2,font,size,x+(FONT_23x32_WIDTH+FONT_23x32_GAP)*2+7,y,color,bg_color);
		}

		break;
	}
	
}


void MY_ST7735::DrawBar(float num,float num_max,uint8_t x, uint8_t y,uint8_t width,uint8_t length,uint16_t color,uint16_t stroke_color,uint16_t bg_color)
{
	if ((y+length)>_height) return;
	if (num<0) num=0;
	if (num>num_max) num=num_max;
	uint8_t bar_height= num * ((length-2) / num_max); 
	//return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
	DrawRect(x,y,width,length,stroke_color);
	FillRect(x+1,y+1,width-2,length-bar_height-2,bg_color);
	FillRect(x+1,y+1-2+length-bar_height,width-2,bar_height,color);

}
/*
// graph arguments
#define GRAPH_X 7
#define GRAPH_Y 25
#define GRAPH_WIDTH 146
#define GRAPH_HEIGHT 75	
#define GRAPH_BG_COLOR ST7735_BLACK
#define GRAPH_STROKE_COLOR ST7735_LIGHTGREY
#define GRAPH_NUM1_COLOR 0x7BFF
#define GRAPH_NUM2_COLOR 0xFBEF
*/
	
		
void MY_ST7735::DrawGraph(bool *start_flag,float num1,uint8_t num1_max,float num2,uint8_t num2_max)
{
  if ((GRAPH_Y+GRAPH_HEIGHT-1)>_height || (GRAPH_X+GRAPH_WIDTH-1)>_width) return;
  static uint8_t counter;
  if (*start_flag) {
    *start_flag=0;
    counter=0;
    FillRect(GRAPH_X,GRAPH_Y,GRAPH_WIDTH,GRAPH_HEIGHT,GRAPH_BG_COLOR);
    DrawFastHLine(GRAPH_X,GRAPH_Y+GRAPH_HEIGHT,GRAPH_WIDTH,GRAPH_STROKE_COLOR); //y axis
    DrawFastVLine(GRAPH_X+6,GRAPH_Y,GRAPH_HEIGHT,GRAPH_STROKE_COLOR); //x axis
	  uint8_t strips_quantity5;
	  uint8_t strips_quantity10;
	  if (num1_max>=num2_max) {
		  strips_quantity5=uint8_t(num1_max/5); //4
		  strips_quantity10=uint8_t(num1_max/10); //2
    } else {
      strips_quantity5=uint8_t(num2_max/5); //4
      strips_quantity10=uint8_t(num2_max/10); //2
    }
        
    for (uint8_t i=1;i<=strips_quantity10;i++) {
      uint8_t strip_10=(uint8_t)(10*i* ((GRAPH_HEIGHT) / num1_max));
      DrawFastHLine(GRAPH_X,GRAPH_Y+GRAPH_HEIGHT-strip_10,6,GRAPH_STROKE_COLOR); //y axis
    }
    for (uint8_t j=1;j<=strips_quantity5;j++) {
      uint8_t strip_5=(uint8_t)(5*j* ((GRAPH_HEIGHT) / num1_max));
      DrawFastHLine(GRAPH_X+3,GRAPH_Y+GRAPH_HEIGHT-strip_5,3,GRAPH_STROKE_COLOR); //y axis
    }


  }

	if (counter>(GRAPH_WIDTH-10)) {
    counter=0;
		FillRect(GRAPH_X+7,GRAPH_Y,GRAPH_WIDTH-7,GRAPH_HEIGHT,GRAPH_BG_COLOR);
    DrawFastHLine(GRAPH_X,GRAPH_Y+GRAPH_HEIGHT,GRAPH_WIDTH,GRAPH_STROKE_COLOR); //y axis
	} else counter++;

	if (num1<0) num1=0;
	if (num1>num1_max) num1=(float)num1_max;
	if (num2<0) num2=0;
	if (num2>num2_max) num2=(float)num2_max;
	uint8_t num2_length =(num2_max*GRAPH_HEIGHT)/num1_max;
	uint8_t num1_bar_height = (uint8_t)(num1 * ((GRAPH_HEIGHT) / num1_max)); //return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
	uint8_t num2_bar_height = (uint8_t)(num2 * ((num2_length) / num2_max));


	DrawPixel(6+1+GRAPH_X+counter,GRAPH_Y+GRAPH_HEIGHT-num1_bar_height,GRAPH_NUM1_COLOR);
	DrawPixel(6+1+GRAPH_X+counter,GRAPH_Y+GRAPH_HEIGHT-num2_bar_height,GRAPH_NUM2_COLOR);
}

//private:
///////////////////////////////////////////////////////////////////////////////////////////////

//SPI transfer procedure
void MY_ST7735::SPI_Transmit(uint8_t c) 
{
  cli();
  SPDR = c;  //put data to data register
  asm volatile( "nop\n\t" ::); // Sync SPIF
  while (!(SPSR & (1 << SPIF)));  //wait for transmission complete
  sei();
}

//Send commant
void MY_ST7735::SendCommand(uint8_t c) 
{
  ST7735_DC_PIN_0; // 0 - command
  ST7735_CS_PIN_0;
  SPI_Transmit(c);
  ST7735_CS_PIN_1;
  ST7735_DC_PIN_1; // 1 - data
 
}


void MY_ST7735::SendData(uint8_t c) 
{
  ST7735_CS_PIN_0;
  SPI_Transmit(c);
  ST7735_CS_PIN_1;
}

// Rotate display. Screen width and Height parameters will be changed
//I use "0" argument, album orientation
void MY_ST7735::SetRotation(uint8_t m) 
{

  SendCommand(ST7735_MADCTL);
  switch (m) {
   case 0:
  SendData(MADCTL_MX | MADCTL_MY | MADCTL_RGB); //0x40|0x80|0x08
    _width  = ST7735_TFTWIDTH;
    _height = ST7735_TFTHEIGHT;
    break;
   case 1:
    SendData(MADCTL_MY | MADCTL_MV | MADCTL_RGB);
    _width  = ST7735_TFTHEIGHT;
    _height = ST7735_TFTWIDTH;
    break;
   case 2:
    SendData(MADCTL_RGB);
    _width  = ST7735_TFTWIDTH;
    _height = ST7735_TFTHEIGHT;
    break;
   case 3:
    SendData(MADCTL_MX | MADCTL_MV | MADCTL_RGB);
    _width  = ST7735_TFTHEIGHT;
    _height = ST7735_TFTWIDTH;
    break;
  }
}
//Invert func. From white to black etc.
void MY_ST7735::InvertDisplay(bool i) 
{
  SendCommand(i ? ST7735_INVON : ST7735_INVOFF);
}
//Set area of display drawing
void MY_ST7735::SetAddrWindow(uint8_t x0, uint8_t y0, uint8_t x1,uint8_t y1) 
{
  SendCommand(ST7735_CASET); // Column addr Set
  SendData(0x00);
  SendData(x0);     // XSTART 
  SendData(0x00);
  SendData(x1);     // XEND

  SendCommand(ST7735_RASET); // Row addr Set
  SendData(0x00);
  SendData(y0);     // YSTART
  SendData(0x00);
  SendData(y1);     // YEND

  SendCommand(ST7735_RAMWR); // write to RAM
}


//Drawing function. One uint16_t for one pixel.Should be after setAddr.
void MY_ST7735::PushColor(uint16_t color) 
{
  ST7735_CS_PIN_0;
  SPI_Transmit(color >> 8);
  SPI_Transmit(color);
  ST7735_CS_PIN_1;
}

void MY_ST7735::PushColors(uint16_t *data, uint8_t len)
{
  uint16_t color;
  ST7735_CS_PIN_0;
  while (len--) {
    color = *(data++);
	SPI_Transmit(color >> 8);
	SPI_Transmit(color);
  }
  ST7735_CS_PIN_1;
}


// PrintChar func - yes, i know that this way is not convenient due to many arguments usage, but i dont like "SetTextSize/Color..."
void MY_ST7735::PrintChar(unsigned char c,uint8_t font,uint8_t size,uint8_t x, uint8_t y,uint16_t color,uint16_t bg_color) 
{
	if (c<32) c=32;
  char char_pointer;
	switch (font) {
		case AF_FONT:
			if (size>3) return;
			if (size==1) {
				SetAddrWindow(x,y,x+FONT_5x7_WIDTH-1,y+FONT_5x7_HEIGHT-1);
				for (uint8_t j=0;j<FONT_5x7_HEIGHT;j++){
				for (uint8_t i=0;i<FONT_5x7_WIDTH;i++){
				pgm_read_byte(&font_5x7[(c*FONT_5x7_WIDTH)+i]) & 1 << j ? PushColor(color):PushColor(bg_color);
				}
				}
			}
			if (size>1) {
				for (uint8_t j=0;j<FONT_5x7_HEIGHT;j++){
				for (uint8_t i=0;i<FONT_5x7_WIDTH;i++){
					pgm_read_byte(&font_5x7[(c*FONT_5x7_WIDTH)+i]) & 1 << j ? FillRect(x+size*i,y+size*j,size,size,color):FillRect(x+size*i,y+size*j,size,size,bg_color);
				}	
				}
			}
			//FillRect(x+FONT_5x7_WIDTH*size,y,1*size,(FONT_5x7_HEIGHT)*size,bg_color);
		break;

		case SEV_SEG_FONT:
		
		if (size==1) {
			c>90?char_pointer=0:char_pointer=pgm_read_byte(&font_7SEG_small_pointer[c-32]);
			for (uint8_t k = 0; k < 2; k++) {
			SetAddrWindow(x, y + 8 * k, x + FONT_12x16_WIDTH - 1, y + 7 + 8 * k);
			for (uint8_t j = 0; j < 8; j++) {
			for (uint8_t i = 0; i < FONT_12x16_WIDTH; i++) {
				pgm_read_byte(&font_12x16[char_pointer * FONT_12x16_WIDTH*2 + i+k*FONT_12x16_WIDTH]) & 1 << j ? PushColor(color) : PushColor(bg_color);
				}
				}
				}
			//FillRect(x+FONT_12x16_WIDTH,y,FONT_12x16_GAP,FONT_12x16_HEIGHT,bg_color);
		}
		if (size==2) {
			c>87?char_pointer=0:char_pointer=pgm_read_byte(&font_7SEG_pointer[c-32]);
			for (uint8_t k = 0; k < 3; k++) {
			SetAddrWindow(x, y + 8 * k, x + FONT_17x24_WIDTH - 1, y + 7 + 8 * k);
			for (uint8_t j = 0; j < 8; j++) {
			for (uint8_t i = 0; i < FONT_17x24_WIDTH; i++) {
				pgm_read_byte(&font_17x24[char_pointer * FONT_17x24_WIDTH*3 + i+k*FONT_17x24_WIDTH]) & 1 << j ? PushColor(color) : PushColor(bg_color);
				}
				}
				}
			//FillRect(x+FONT_17x24_WIDTH,y,FONT_17x24_GAP,FONT_17x24_HEIGHT,bg_color);
		}		 
		if (size==3) {
			c>87?char_pointer=0:char_pointer=pgm_read_byte(&font_7SEG_pointer[c-32]);
			for (uint8_t k = 0; k < 4; k++) {
			SetAddrWindow(x, y + 8 * k, x + FONT_23x32_WIDTH - 1, y + 7 + 8 * k);
			for (uint8_t j = 0; j < 8; j++) {
			for (uint8_t i = 0; i < FONT_23x32_WIDTH; i++) {
				pgm_read_byte(&font_23x32[char_pointer * FONT_23x32_WIDTH*4 + i+k*FONT_23x32_WIDTH]) & 1 << j ? PushColor(color) : PushColor(bg_color);
				}
				}
				}
			//FillRect(x+FONT_23x32_WIDTH,y,FONT_23x32_GAP,FONT_23x32_HEIGHT,bg_color);
		}
		break;
	}
	
}