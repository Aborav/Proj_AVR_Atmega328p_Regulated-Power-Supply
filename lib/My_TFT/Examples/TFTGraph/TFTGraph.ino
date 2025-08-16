#include <avr/io.h>
#include <util/delay.h>  //_delay_ms(500);
#include <HardwareSerial.h>
#include <Print.h>
#include <avr/interrupt.h>
#include "MY_ST7735.h"

//#define MY_DEBUG

#define MY_Round(x) ((x) >= 0 ? (uint8_t)((x) + 0.5) : (uint8_t)((x)-0.5))

#define ENC_S1_STATE ((PIND >> PIND2) & 1)
#define ENC_S2_STATE ((PIND >> PIND6) & 1)
#define ENC_KEY_STATE ((PIND >> PIND5) & 1)

MY_ST7735 TFT(1);  //object

const uint8_t comma_array[] PROGMEM = {
  0b01010101,
};


float VAW_voltage = 24.15;
int VAW_voltage_int;
char VAW_voltage_string[6];
char VAW_wattage_string[4];
int16_t VAW_wattage = 135;
volatile int enc_minus_flag = 0;
volatile int enc_plus_flag = 0;
uint8_t display_pointer = 0;
uint8_t button_delay;

ISR(INT0_vect) {
  if (ENC_S2_STATE != 0) {
    enc_minus_flag = 1;
  } else {
    enc_plus_flag = 1;
  }
}

int main() {
#ifdef MY_DEBUG
  Serial.begin(9600);
#endif

  ENC_Init();
  TFT.Init(1);  // initialize the display, argument - rotation (from 0 to 3)
  ST7735_StartScreen();
  //dtostrf( VAW_voltage , 5, 2, VAW_voltage_string);

  TFT.PrintChar_5x7(4, 70, 65, ST7735_WHITE, ST7735_BLACK, 2);
  //TFT.DrawArray8bit(4, 70, comma_array,0,1, ST7735_WHITE, ST7735_BLACK);
  TFT.PrintString_5x7(4, 8, "HELLO.30", 8, ST7735_WHITE, ST7735_BLACK);

  while (1) {
    if ((PIND >> PIND2) & 0) TFT.Init(1);
    if (!ENC_KEY_STATE & button_delay > 30) {
      display_pointer++;
      button_delay = 0;
      if (display_pointer > 3) display_pointer = 0;
    }
    if (button_delay < 32) button_delay++;
    if (enc_minus_flag) {
      VAW_voltage -= 0.01 * (fastPow10(display_pointer));
      enc_minus_flag = 0;
    }
    if (enc_plus_flag) {
      VAW_voltage += 0.01 * (fastPow10(display_pointer));
      enc_plus_flag = 0;
    }

    if (button_delay < 6) button_delay++;

    MY_FloatToStr(VAW_voltage, VAW_voltage_string);
    TFT.PrintString_17x24(7, 25, VAW_voltage_string, sizeof(VAW_voltage_string) - 1, 0x7BFF, ST7735_BLACK);


#ifdef MY_DEBUG
    //Serial.println(display_pointer, DEC);
#endif
  }
}


void ENC_Init(void) 
{
  //  EICRA&=~(1 << ISC11)|(1<<ISC10) //low level generates an interrupt request for INT1_vect
  //  EICRA&=~(1 << ISC01)|(1<<ISC00) //low level generates an interrupt request for INT0_vect
  //  EICRA |= (1 << ISC11); //falling edge generates an interrupt request for INT1_vect
  EICRA |= (1 << ISC01);  //falling edge generates an interrupt request for INT0_vect
  //  EICRA |= (1 << ISC11)|(1<<ISC10); //Rising edge generates an interrupt request for INT1_vect
  //  EICRA |= (1 << ISC01)|(1<<ISC00); //Rising edge generates an interrupt request for INT0_vect
  //EICRA |= (1 << ISC10); //Any change generates an interrupt request for PCINT1_vect
  // EICRA |= (1 << ISC00); //Any change generates an interrupt request for PCINT0_vect
  //EIMSK |= (1 << INT1); //Interrupt 1 - enable
  EIMSK |= (1 << INT0);  //Interrupt 0 - enable
  sei();                 //set enable intterupts
}

void MY_FloatToStr(float num, char *float_str) 
{
  char *float_str_ptr;
  float_str_ptr = float_str;
  if (num < 0 || num > 100) {
    for (uint8_t i = 0; i < 5; i++) {
      *(float_str_ptr + i) = 32;
    }
    return;
  }
  uint8_t whole = (uint8_t)num;
  //uint8_t *whole_ptr=&whole;
  uint8_t fract = (MY_Round(((float)num - whole) * 100));
  // Example: 32.29 -> whole = 32, fract = 29;

  *(float_str_ptr + 4) = (fract % 10) + 48;
  *(float_str_ptr + 3) = ((fract % 100) / 10) + 48;
  *(float_str_ptr + 2) = 46;
  *(float_str_ptr + 1) = (whole % 10) + 48;
  whole > 9 ? *float_str_ptr = ((whole % 100) / 10) + 48 : *float_str_ptr = 32;
}

uint16_t fastPow10(uint8_t exp) 
{  // fast 10^x (for MAX7219_Float)
  switch (exp) {
    case 1: return 10;
    case 2: return 100;
    case 3: return 1000;
  }
  return 1;
}


void ST7735_StartScreen(void) 
{
  TFT.FillScreen(ST7735_RED);
  TFT.FillRect(3, 20, 154, 105, ST7735_BLACK);  //main field
  TFT.DrawRect(3, 20, 154, 105, ST7735_MAROON);
  TFT.FillRect(3, 3, 50, 14, ST7735_BLACK);
  TFT.DrawRect(3, 3, 50, 14, ST7735_MAROON);
  TFT.DrawRect(0, 0, 160, 128, ST7735_MAROON);
  TFT.DrawPixel(0, 0, ST7735_BLACK);
  TFT.DrawPixel(159, 0, ST7735_BLACK);
  TFT.DrawPixel(159, 127, ST7735_BLACK);
  TFT.DrawPixel(0, 127, ST7735_BLACK);

 /* TFT.PrintString_17x24(135, 25, "U", 1, 0x7BFF, ST7735_BLACK);
  TFT.PrintString_17x24(7, 54, "5.48", 4, 0xFBEF, ST7735_BLACK);
  TFT.PrintString_17x24(135, 54, "A", 1, 0xFBEF, ST7735_BLACK);
  itoa(VAW_wattage, VAW_wattage_string, DEC);
  TFT.PrintString_17x24(7, 83, VAW_wattage_string, sizeof(VAW_wattage_string) - 1, 0x3FE7, ST7735_BLACK);
  TFT.PrintString_17x24(135, 83, "W", 1, 0x3FE7, ST7735_BLACK);
  */
}