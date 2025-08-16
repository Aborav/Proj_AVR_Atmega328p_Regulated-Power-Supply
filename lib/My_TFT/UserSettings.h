#ifndef _UserSettings_H
#define _UserSettings_H
//USER SETTINGS

//arduino 8th pin
#define ST7735_RESET_PIN PB1 //chose RES pin
#define ST7735_RESET_PIN_TO_OTPUT DDRB |= (1 << ST7735_RESET_PIN) 
#define ST7735_RESET_PIN_1 PORTB |= (1 << ST7735_RESET_PIN)
#define ST7735_RESET_PIN_0 PORTB &= ~(1 << ST7735_RESET_PIN)
//arduino 9th pin
#define ST7735_DC_PIN PB0 //chose A0/DC pin
#define ST7735_DC_PIN_TO_OTPUT DDRB |= (1 << ST7735_DC_PIN) 
#define ST7735_DC_PIN_1 PORTB |= (1 << ST7735_DC_PIN)
#define ST7735_DC_PIN_0 PORTB &= ~(1 << ST7735_DC_PIN)
//arduino 10th pin
#define ST7735_CS_PIN PB2 //chose CS pin
#define ST7735_CS_PIN_TO_OTPUT DDRB |= (1 << ST7735_CS_PIN) 
#define ST7735_CS_PIN_1 PORTB |= (1 << ST7735_CS_PIN)
#define ST7735_CS_PIN_0 PORTB &= ~(1 << ST7735_CS_PIN)

#define SPI_PINS_TO_OUTPUT DDRB|=(1<<PB5)|(1<<PB3)


// Bar graph arguments
#define GRAPH_X 7
#define GRAPH_Y 20
#define GRAPH_WIDTH 146
#define GRAPH_HEIGHT 75	
#define GRAPH_BG_COLOR ST7735_BLACK
#define GRAPH_STROKE_COLOR ST7735_LIGHTGREY
#define GRAPH_NUM1_COLOR 0x7BFF
#define GRAPH_NUM2_COLOR 0xFBEF


#endif
