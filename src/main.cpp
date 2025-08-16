/* 
PD2 - INT0 for INA226_Alert
PD3 - SOLDER RELAY
PD4 - PS relay
PD5 - USB relay
PD6 - FANS

PBO - TFT_DC(A0)
PB1 - TFT_reset
PB2 - TFT_CS
PB3 - TFT_MOSI
PB5 - TFT_SCK

PC0 - ENC_KEY
PC1 - ENC_S2
PC2 - EMC_S1
PC5 - INA_SCL
PC4 - INA_SDA

ADC6 - NTC1
ADC7 - NTC2
*/

/* 
BUGS:
*during fast turn in settings page the pointer is not cleared
*Timer set parameter - words artefacts left after timer reducing in dummy space

NOT FINISHED IN PROGRAM:
*DAC, digital adjust of V and A, list of presets
*add all strings in PGM
*collect all click/turn actions into one switch
*make a charge mode
*protection func (<5V on USB, soldering out timer, main out timer)
*make buzzer via fans PWM
*alarm fuction (INA, PCF, NTC)
*status page???
*add new font and possibility to change it
*function to watch on redrawing of elements (change randomly BG color)
*colors change parameter in settings
*graph - add values at y axis
*EPROM saving (INA calib value)
*write library of mediana filter (template)


NOT FINISHED IN ELECTRICAL:
*laboratory supply board
*connections (fan, NTC, ON/OFF switch)
*get up PS output (try to change another OpAmp input voltage, referenced one, 20kOhm is native for R of potentiometer)
*relay
*safety diode and fuse againts battery wrong connection
*radiators and fans isolation for better cooling
*stroke for screen

*/

#include "My_Encoder.h"
#include "My_Millis.h"
#include "My_ST7735.h"
#include "INA226.h"
#include "My_Filter.h"
#include "My_ADC.h"
#include "My_UART.h"
#include "My_EEPROM.h"


#include <avr/io.h>
#include <util/delay.h>  //_delay_ms(500);
#include <avr/interrupt.h>


//#include <HardwareSerial.h>
////////////////////////////////////////////////////////////////////

// IF YOU SEE THAT CODED FIGURE IS NOT DROWN, CHECK WIDTH/HEIGHT.

//DEFINES
////////////////////////////////////////////////////////////////////
//#define MY_DEBUG
////////////////////////////////

#define SCREEN_REFRESH_RATE 40
#define TEMP_CONVERSATION_DELAY 1000
#define ALARM_ANNOUNC_DELAY 1000
#define VIRT_BTN_BLINK_PERIOD 500
#define SAFETY_CURRENT_LIMIT 10
#define TEMP_HYSTER_OFF 3
#define SOLD_IRON_OFF_ALARM 1000
#define SOLD_IRON_OFF_SWITCH 1200 //20 min
////////////////////////////////
//SCREEN RESOLUTION : 160x128
////////////////////////////////

//Main field rect
///////////////////////////////
#define MAIN_FIELD_X 3
#define MAIN_FIELD_Y 16
#define MAIN_FIELD_WIDTH 154
#define MAIN_FIELD_HEIGHT 110

//Colors
/////////////////////////////////
#define VOL_COLOR 0x7BFF
#define CUR_COLOR 0xFBEF
#define WATT_COLOR 0x7FEF
#define BG_COLOR ST7735_BLACK
#define FONT_COLOR ST7735_LIGHTGREY
#define LOW_INF_BAR_STROKE_COLOR ST7735_DARKGREY
#define MP_STROKE_COLOR ST7735_RED
#define MP_STROKE_INT_COLOR ST7735_MAROON

//lower information bar rect
#define LOW_ST_BAR_X 7
#define LOW_ST_BAR_Y 100
#define LOW_ST_BAR_W 146
#define LOW_ST_BAR_H 21

#define LOW_BAR_UP_FONT_Y 102       //upper string X
#define LOW_INF_BAR_LOW_FONT_Y 112  //lower string X

//Virt upper buttons
////////////////////////////////


#define VUB_Y 4       //rect of btn Y
#define VUB_FONT_Y 5  //text in rect Y
#define VUB_HEIGHT 9  //height of rect

#define VUB_0_X 4    //SOLD rect - X
#define VUB_1_X 36   //P.S. rect - X
#define VUB_2_X 68   //USB rect - X
#define VUB_3_X 97   //GRAPH rect - X
#define VUB_4_X 136  //SET rect - X

#define VUB_0_FONT_X 5    //SOLD text X
#define VUB_1_FONT_X 38   //PS rect X
#define VUB_2_FONT_X 71   //ISB rect X
#define VUB_3_FONT_X 99   //GRAPH rect X
#define VUB_4_FONT_X 137  //SET rect X

#define VUB_0_L 26  //SOLD width
#define VUB_1_L 26  //PS width
#define VUB_2_L 23  //USB width
#define VUB_3_L 34  //GRAPH width
#define VUB_4_L 20  //SET width

//Settings page
//////////////////////////////////
#define SET_UPP_INDENT_Y 30  //settings upper indent
#define SET_TEXT_X 16        //settings text start X
#define SET_VAL_X 112        //settings values x
#define SET_Y_GAP 10         //the Y gap between strings


//for switch (virt butt counter)
///////////////////////////////
#define COUNTER_SOLD_NO 1
#define COUNTER_PSOUT_NO 0
#define COUNTER_USB_NO 2
#define COUNTER_GRAPH_NO 3
#define COUNTER_SET_NO 4

//for switch (pages_counter)
#define MAIN_PAGE_NO 0
#define GRAPH_PAGE_NO 1
#define SETTINGS_PAGE_NO 2

//for switch (settings_counter)
#define SET_PS_START_NO 0
#define SET_TEMP_LIM_NO 1
#define SET_MAX_VOL_NO 2
#define SET_MAX_CUR_NO 3
#define SET_GRAPH_TICK_NO 4
#define SET_CALIB_NO 5
#define SET_RETURN_NO 6



//fast functions
//////////////////////////////
#define REFRESH_MAIN_FIELD() TFT.FillRect(MAIN_FIELD_X, MAIN_FIELD_Y, MAIN_FIELD_WIDTH, MAIN_FIELD_HEIGHT, BG_COLOR)
#define DRAW_LOW_INF_BAR() TFT.DrawRect(LOW_ST_BAR_X, LOW_ST_BAR_Y, LOW_ST_BAR_W, LOW_ST_BAR_H, LOW_INF_BAR_STROKE_COLOR)                          // lower information stroke
#define DRAW_MAIN_FIELD_STROKE() TFT.DrawRect(MAIN_FIELD_X, MAIN_FIELD_Y, MAIN_FIELD_WIDTH, MAIN_FIELD_HEIGHT - 1, MP_STROKE_INT_COLOR)            //main field stroke
#define SET_PTR_DRAW(x, y) TFT.PrintString(">", 1, AF_FONT, 1, (x) ? SET_VAL_X - 6 : 4, (SET_UPP_INDENT_Y + (y)*SET_Y_GAP), FONT_COLOR, BG_COLOR)  //draw settings psge pointer
#define SET_PTR_CLEAR(x, y) TFT.FillRect((x) ? SET_VAL_X - 6 : 4, (SET_UPP_INDENT_Y + (y)*SET_Y_GAP), 5, 10, BG_COLOR)                             //clear settings psge pointer (left side)
#define SET_PTR_CHOSEN_CLEAR(x, y) TFT.FillRect((x) ? 4 : SET_VAL_X-6, (SET_UPP_INDENT_Y + (y)*SET_Y_GAP), 5, 10, BG_COLOR)                     //clear settings psge pointer (right side)
#define SETTING_VAL_CLEAR(y) TFT.FillRect(SET_VAL_X, (SET_UPP_INDENT_Y + (y)*SET_Y_GAP), 160 - SET_VAL_X - 3, 10, BG_COLOR)                        //clear field of old settigns values text

//NTC defines
#define NTC_B_FACTOR 4090 // B-коэффициент
#define NTC_SERIAL_RESISTOR 10000 // сопротивление последовательного резистора, 10 кОм
#define NTC_RESISTANCE 10000 // номинальное сопротивления термистора, 10 кОм
#define NTC_NOMINAL_T 25 // номинальная температура (при которой TR = 10 кОм)
#define NTC_PIN A7


//OBJECTS
/////////////////////////////////////////////////////////////////////

ENCODER ENC;
INA226 INA(0.004,20.75,0x40);

// INTERRUPTS
///////////////////////////////////////////////////////////////////

//PCINT interrupt for click
ISR(PCINT1_vect) {
  ENC.TurnFlagISR();
  ENC.ClickFlagISR();
}

//VARIABLES
////////////////////////////////////////////////////////////
struct {
  float vol;
  float cur;
  uint16_t watt;
  float vol_old;
  float cur_old;
  uint16_t watt_old;
  int32_t tmr;
  uint16_t calib_value;
  uint8_t t_dc;
  uint8_t t_ps;
  
} vaw;

struct save_param{
  uint8_t ps_autostart;
  uint8_t high_temp_limit;
  uint8_t vol_max;
  uint8_t cur_max;
  uint8_t watt_max;
  uint8_t graph_tick;
} eeprom;



//bits field for status flags
/////////////////////////////////
struct {
  unsigned main_page_start : 1;      //main page constant figures draw
  unsigned graph_page_start : 1;     //draw stroke and start screen of graph page flag
  unsigned settings_page_start : 1;  //start drawing wettings page not redrawing parts

  unsigned sold_out_on : 1;  //soldering output relay on
  unsigned ps_out_on : 1;    //power supply output relay on
  unsigned usb_out_on : 1;   // usb out on

  unsigned virt_btn_start : 1;     //draw virt buttons at start
  unsigned virt_btn_draw : 1;      //redraw flag of virtual up buttons (SOLD,PSOUT,USB,MENU)
  unsigned old_virt_btn_draw : 1;  //stace redraw flag up buttons (SOLD,PSOUT,USB,MENU)
  unsigned virt_btn_click : 1;     //virtual upper button click flag
  unsigned virt_btn_blink : 1;     //millis tick changes this flag to toggle btn blink flag

  unsigned new_conversion : 1;  //INA conversion and old measurement refresh flag
  unsigned vol_draw : 1;        //vol redraw flag
  unsigned cur_draw : 1;        //current redraw flag
  unsigned watt_draw : 1;       ////watt redraw flag
  unsigned temp_draw : 1; //temp drawing ready flag

  unsigned setting_is_chosen : 1;  //is setting is chosen or not
  unsigned ps_at_start_on : 1;     //turn on power supply output when start LPS
  unsigned settings_val_draw : 1;  //settings values draw flag
  unsigned charger_mode_on : 1;    //charger mode: open ciruit when current is 0  and shows A/h
  unsigned set_ptr_draw : 1;       //draw settings page pointer
  unsigned set_show_cur : 1;       //current show during calibration flag

  unsigned alarm_on:1; //alarm sound on (by fans)
  unsigned alarm_start:1; //alarm sequence start flag
  unsigned cooling:1; //fans active flag, temp is high

  
} sflags;


/////////////////////////////////
uint8_t pages_counter;        //screen pages counter: main, graph,settings
int8_t virt_btn_counter;      //main page virtual buttons counter, scroller
int8_t old_virt_btn_counter;  //old virtual buttons counter, scroller
int8_t settings_counter;      //setings counter, scroller
int8_t set_ptr_old_pos;       //old position to clean old ptr
uint16_t sold_off_counter;    //to count seconds for turn off sold iron after delay


bool graph_start_flag;              //flag to find end of graph, to refresh
uint32_t graph_scroll_delay;  //bar graph point mooving delay

uint8_t eeprom_test;
//Timers
/////////////////////////////////////
uint32_t millis_tmr_serial;
uint32_t millis_tmr_graph;
uint32_t millis_tmr_virt_btn_blink;
uint32_t millis_tmr_screen_refresh;
uint32_t millis_tmr_temperature_conv;
uint32_t millis_tmr_alarm_announc;
uint32_t millis_tmr_sold_off;
/////////////////////////////////////

//Median Filter buffers 
/////////////////////////////////////
float med_fil_vol_buf[3];
float med_fil_cur_buf[3];
/////////////////////////////////////

//FUNCTIONS PROTOTYPES
////////////////////////////////////////////////////////////
void StartStroke(void);
void MainPage(void);
void GraphPage(void);
void VirtUpButtons(void);
void EncoderFunc(void);
void SettingsPage(void);
void INA_Conversion(void);
uint8_t NTC_Read(uint16_t adc_meas);
void Temp_Control(void);
void AlarmAnnounc(void);
void EEPROM_SaveSett(void);
void EEPROM_ReadSett(struct save_param *s);




//MAIN
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////


int main() {
#ifdef MY_DEBUG
  UART_Init(9600);
#endif
  //Inits
  //////////////////////////
  MillisInit();
  ADC_Init();
  InterruptsInit();  //rise up interrupts for PCINT1
  
  TFT.Init(1);       //initialize the display, argument - rotation (from 0 to 3)
  INA.begin();
  INA.adjCalibration(68);
  INA.setSampleTime(INA226_VBUS, INA226_CONV_140US);
  INA.setSampleTime(INA226_VSHUNT, INA226_CONV_140US);
  INA.setAveraging(INA226_AVG_X128);
  DDRD|=(1<<PD3)|(1<<PD4)|(1<<PD5)|(1<<PD7); //relay pins to output
  //////////////////////////

  //starting flags
  /////////////////////////////////////////////////
  EEPROM_ReadSett(&eeprom);


  sflags.virt_btn_start = 1;   //virt buttons drawing
  sflags.main_page_start = 1;  //main page not redrawing parts drawing
  graph_scroll_delay=eeprom.graph_tick*1000; //to save in EEPROM uint8_t, not uint16_t

  if (eeprom.ps_autostart) {
    PORTD&=~(1<<PD4);
    sflags.virt_btn_click = 1;
    sflags.ps_out_on=1;
    } else {
      PORTD|=(1<<PD4);
    }
    
  StartStroke();  //draw stroke at start of program

  //WHILE
  //////////////////////////////////////////////////////////////////////////////////////////
  while (1) {
#ifdef MY_DEBUG
    if (MillisTick(&millis_tmr_serial, 300)) {
      UART_Write(alarms_counter);
    }
#endif 

    //if ((PIND >> PIND2) & 0) TFT.Init(1); //protection against fridge EM waves
    ENC.MainTick(); //service func for encoder (collect, write, clear flags)
    EncoderFunc();
    if (sflags.new_conversion) {  //make conversion only after screen refresh, once
      sflags.new_conversion = 0;
      INA_Conversion();
    }
    Temp_Control();
    AlarmAnnounc();
    //Drawing
    ///////////////////////////////////////
    if (MillisTick(&millis_tmr_screen_refresh, SCREEN_REFRESH_RATE)) {  //refresh rate
      switch (pages_counter) {
        case MAIN_PAGE_NO:
          MainPage();
          VirtUpButtons();
          break;
        case GRAPH_PAGE_NO:
          GraphPage();
          VirtUpButtons();
          break;
        case SETTINGS_PAGE_NO:
          SettingsPage();
          break;
      }
      sflags.new_conversion = 1;
    }
    ///////////////////////////////////
  }
}
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
//END WHILE



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void INA_Conversion(void) {
  vaw.vol_old = vaw.vol;
  vaw.cur_old = vaw.cur;
  vaw.watt_old = vaw.watt;
  vaw.vol = INA.getVoltage();
  MedianFilter(&vaw.vol, med_fil_vol_buf);
  vaw.vol = ExpRunAverage(vaw.vol, 0.7f);
  vaw.cur = INA.getCurrent();
  if(vaw.cur>SAFETY_CURRENT_LIMIT) {
    sflags.ps_out_on=0;
    sflags.virt_btn_draw=1;
    sflags.virt_btn_blink = 0;
    sflags.alarm_start=1;
  }
  MedianFilter(&vaw.cur, med_fil_cur_buf);
  vaw.watt = (uint8_t)INA.getPower();

  if (vaw.vol_old != vaw.vol) sflags.vol_draw = 1;
  if (vaw.cur_old != vaw.vol) sflags.cur_draw = 1;
  if (vaw.watt_old != vaw.vol) sflags.watt_draw = 1;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void EEPROM_SaveSett(void) {
  cli();
  EEPROM_Write(0,eeprom.ps_autostart);
  EEPROM_Write(1,eeprom.high_temp_limit);
  EEPROM_Write(2,eeprom.vol_max);
  EEPROM_Write(3,eeprom.cur_max);
  EEPROM_Write(4,eeprom.watt_max);
  EEPROM_Write(5,eeprom.graph_tick);
  sei();
}

void EEPROM_ReadSett(struct save_param *s) {
  cli();
  s->ps_autostart=EEPROM_Read(0);
  s->high_temp_limit=EEPROM_Read(1);
  s->vol_max=EEPROM_Read(2);
  s->cur_max=EEPROM_Read(3);
  s->watt_max=EEPROM_Read(4);
  s->graph_tick=EEPROM_Read(5);
  sei();
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void AlarmAnnounc(void) {
  static uint8_t alarms_counter;
  if (sflags.alarm_start) {
    alarms_counter=4;
    sflags.alarm_start=0;
    sflags.alarm_on=1;
  }
    if (sflags.alarm_on) {
      if(MillisTick(&millis_tmr_alarm_announc,ALARM_ANNOUNC_DELAY)){
        alarms_counter--;
        if (alarms_counter>0) {
        PORTD^=(1<<PD7);
        } else {
          if (sflags.cooling==0) PORTD&=~(1<<PD7);
          sflags.alarm_on=0;
        }
      }
    }
  
}

void SolderProtection(void) {
  
  if(MillisTick(&millis_tmr_sold_off,1000)) {
    if (sflags.sold_out_on) {
      sold_off_counter++;
    }
    if (sold_off_counter>=SOLD_IRON_OFF_ALARM) {
      sflags.alarm_start=1;
    }
    if (sold_off_counter>=SOLD_IRON_OFF_SWITCH) { 
      sold_off_counter=0;
      sflags.sold_out_on=0;
      PORTD^=(1<<PD5);  //turn off soldering iron
      sflags.virt_btn_click = 0;
      sflags.virt_btn_blink = 0;
      sflags.virt_btn_draw = 1;
      sflags.alarm_start=1;
    }
  }

}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
uint8_t NTC_Read(uint16_t adc_meas) {
  float tr = 1023.0 / adc_meas - 1;
  tr = NTC_SERIAL_RESISTOR / tr;
  float temperature = tr / NTC_RESISTANCE; // (R/Ro)
  temperature = log(temperature); // ln(R/Ro)
  temperature /= NTC_B_FACTOR; // 1/B * ln(R/Ro)
  temperature += 1.0 / (NTC_NOMINAL_T + 273.15); // + (1/To)
  temperature = 1.0 / temperature; // Invert
  temperature -= 273.15;
  return (uint8_t)temperature;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Temp_Control(void) {
  if (MillisTick(&millis_tmr_temperature_conv,TEMP_CONVERSATION_DELAY)) {
    vaw.t_ps = NTC_Read(ADC_Read(6));
    vaw.t_dc = NTC_Read(ADC_Read(7));
    if (vaw.t_ps>eeprom.high_temp_limit or vaw.t_dc>eeprom.high_temp_limit) {
      PORTD|=(1<<PD7);
      sflags.cooling=1;
    }
    if (sflags.cooling) {
    if (vaw.t_ps<(eeprom.high_temp_limit+TEMP_HYSTER_OFF) or vaw.t_dc<(eeprom.high_temp_limit+TEMP_HYSTER_OFF)) {
      PORTD&=~(1<<PD7);
      sflags.cooling=0;
      }
    }
  }
  sflags.temp_draw=1;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void StartStroke(void) {
  TFT.FillScreen(MP_STROKE_COLOR);                                                         //basic fill
  TFT.DrawRect(0, 0, 160, 128, MP_STROKE_INT_COLOR);                                       //full screen stroke
  TFT.DrawRect(VUB_0_X - 1, VUB_Y - 1, VUB_0_L + 2, VUB_HEIGHT + 2, MP_STROKE_INT_COLOR);  //upper widow stroke 1
  TFT.DrawRect(VUB_1_X - 1, VUB_Y - 1, VUB_1_L + 2, VUB_HEIGHT + 2, MP_STROKE_INT_COLOR);  //ps
  TFT.DrawRect(VUB_2_X - 1, VUB_Y - 1, VUB_2_L + 2, VUB_HEIGHT + 2, MP_STROKE_INT_COLOR);  //usb
  TFT.DrawRect(VUB_3_X - 1, VUB_Y - 1, VUB_3_L + 2, VUB_HEIGHT + 2, MP_STROKE_INT_COLOR);  //main/graph
  TFT.DrawRect(VUB_4_X - 1, VUB_Y - 1, VUB_4_L + 2, VUB_HEIGHT + 2, MP_STROKE_INT_COLOR);  //set
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MainPage(void) {
  if (sflags.main_page_start) {
    sflags.main_page_start = 0;
    REFRESH_MAIN_FIELD();
    DRAW_MAIN_FIELD_STROKE();
    DRAW_LOW_INF_BAR();
    sflags.vol_draw = 1;
    sflags.cur_draw = 1;
    sflags.watt_draw = 1;
    //not redrawing steck
    TFT.PrintString("U", 1, SEV_SEG_FONT, 2, 108, 21, VOL_COLOR, BG_COLOR);
    TFT.PrintString("A", 1, SEV_SEG_FONT, 2, 108, 51, CUR_COLOR, BG_COLOR);
    TFT.PrintString("W", 1, SEV_SEG_FONT, 1, 108, 80, WATT_COLOR, BG_COLOR);
    TFT.PrintString("Tdc:", 4, AF_FONT, 1, 10, LOW_BAR_UP_FONT_Y, FONT_COLOR, BG_COLOR);
    TFT.PrintString("Tps:", 4, AF_FONT, 1, 10, LOW_INF_BAR_LOW_FONT_Y, FONT_COLOR, BG_COLOR);
    TFT.DrawRect(LOW_ST_BAR_X, LOW_ST_BAR_Y, LOW_ST_BAR_W, LOW_ST_BAR_H, ST7735_DARKGREY);  // status stroke
  }
  if (sflags.vol_draw) {
    sflags.vol_draw = 0;
    TFT.PrintFloat(vaw.vol, SEV_SEG_FONT, 2, 7, 21, VOL_COLOR, BG_COLOR);
    TFT.DrawBar(vaw.vol, eeprom.vol_max, 133, 21, 6, 75, VOL_COLOR, GRAPH_STROKE_COLOR, BG_COLOR);
  }
  if (sflags.cur_draw) {
    sflags.cur_draw = 0;
    TFT.PrintFloat(vaw.cur, SEV_SEG_FONT, 2, 7, 51, CUR_COLOR, BG_COLOR);
    TFT.DrawBar(vaw.cur, eeprom.cur_max, 140, 21, 6, 75, CUR_COLOR, GRAPH_STROKE_COLOR, BG_COLOR);
  }
  if (sflags.watt_draw) {
    sflags.watt_draw = 0;
    TFT.PrintInt(vaw.watt,3, SEV_SEG_FONT, 1, 27, 80, WATT_COLOR, BG_COLOR);
    TFT.DrawBar(vaw.watt, eeprom.watt_max, 147, 21, 6, 75, WATT_COLOR, GRAPH_STROKE_COLOR, BG_COLOR);
  }

  if (sflags.temp_draw) {
    sflags.temp_draw=0;
    TFT.PrintInt(vaw.t_dc, 2, AF_FONT, 1, 35, LOW_BAR_UP_FONT_Y, FONT_COLOR, BG_COLOR);
    TFT.PrintInt(vaw.t_ps, 2, AF_FONT, 1, 35, LOW_INF_BAR_LOW_FONT_Y, FONT_COLOR, BG_COLOR);
  }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void GraphPage(void) {

  if (sflags.graph_page_start) {
    sflags.graph_page_start = 0;
    REFRESH_MAIN_FIELD();
    DRAW_LOW_INF_BAR();
    sflags.vol_draw = 1;
    sflags.cur_draw = 1;
    graph_start_flag = 1;
    TFT.PrintString("U:", 2, AF_FONT, 1, 10, LOW_BAR_UP_FONT_Y, VOL_COLOR, BG_COLOR);
    TFT.PrintString("I:", 2, AF_FONT, 1, 10, LOW_INF_BAR_LOW_FONT_Y, CUR_COLOR, BG_COLOR);
    TFT.PrintString("Um:", 3, AF_FONT, 1, 55, LOW_BAR_UP_FONT_Y, VOL_COLOR, BG_COLOR);
    TFT.PrintString("Im:", 3, AF_FONT, 1, 55, LOW_INF_BAR_LOW_FONT_Y, CUR_COLOR, BG_COLOR);
    TFT.PrintUint8(eeprom.vol_max, AF_FONT, 1, 70, LOW_BAR_UP_FONT_Y, VOL_COLOR, BG_COLOR);
    TFT.PrintUint8(eeprom.cur_max, AF_FONT, 1, 70, LOW_INF_BAR_LOW_FONT_Y, CUR_COLOR, BG_COLOR);
    TFT.DrawGraph(&graph_start_flag, vaw.vol, eeprom.vol_max, vaw.cur, eeprom.cur_max);
  }
  if (MillisTick(&millis_tmr_graph, graph_scroll_delay)) {

    TFT.DrawGraph(&graph_start_flag, vaw.vol, eeprom.vol_max, vaw.cur, eeprom.cur_max);
  }
  //lower information bar - redrawing part
  if (sflags.vol_draw) {
    TFT.PrintFloat(vaw.vol, AF_FONT, 1, 20, LOW_BAR_UP_FONT_Y, VOL_COLOR, BG_COLOR);
    sflags.vol_draw = 0;
  }
  if (sflags.cur_draw) {
    sflags.cur_draw = 0;
    TFT.PrintFloat(vaw.cur, AF_FONT, 1, 20, LOW_INF_BAR_LOW_FONT_Y, CUR_COLOR, BG_COLOR);
  }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////


void SettingsPage(void) {
  if (sflags.settings_page_start) {
    sflags.settings_page_start = 0;
    sflags.settings_val_draw = 1;
    sflags.set_ptr_draw = 1;

    TFT.FillRect(3, 3, 154, 121, BG_COLOR);             //fill screen
    TFT.DrawRect(3, 3, 154, 121, MP_STROKE_INT_COLOR);  //settings stroke

    TFT.PrintString("SETTINGS", 8, AF_FONT, 2, 35, 7, FONT_COLOR, BG_COLOR);  //header
    TFT.PrintString("PS AUTOSTART", 12, AF_FONT, 1, SET_TEXT_X, SET_UPP_INDENT_Y + SET_PS_START_NO * SET_Y_GAP, FONT_COLOR, BG_COLOR);
    TFT.PrintString("TEMP LIMIT", 10, AF_FONT, 1, SET_TEXT_X, SET_UPP_INDENT_Y + SET_TEMP_LIM_NO * SET_Y_GAP, FONT_COLOR, BG_COLOR);
    TFT.PrintString("GRAPH MAX VOL", 13, AF_FONT, 1, SET_TEXT_X, SET_UPP_INDENT_Y + SET_MAX_VOL_NO * SET_Y_GAP, FONT_COLOR, BG_COLOR);
    TFT.PrintString("GRAPH MAX CUR", 13, AF_FONT, 1, SET_TEXT_X, SET_UPP_INDENT_Y + SET_MAX_CUR_NO * SET_Y_GAP, FONT_COLOR, BG_COLOR);
    TFT.PrintString("GRAPH DELAY", 11, AF_FONT, 1, SET_TEXT_X, SET_UPP_INDENT_Y + SET_GRAPH_TICK_NO * SET_Y_GAP, FONT_COLOR, BG_COLOR);
    TFT.PrintString("CALIBRATION", 11, AF_FONT, 1, SET_TEXT_X, SET_UPP_INDENT_Y + SET_CALIB_NO * SET_Y_GAP, FONT_COLOR, BG_COLOR);
    TFT.PrintString("RETURN", 6, AF_FONT, 1, SET_TEXT_X, SET_UPP_INDENT_Y + SET_RETURN_NO * SET_Y_GAP, FONT_COLOR, BG_COLOR);
  }

  if (sflags.set_ptr_draw) {
    sflags.set_ptr_draw = 0;
    SET_PTR_CLEAR(sflags.setting_is_chosen, set_ptr_old_pos);
    SET_PTR_CHOSEN_CLEAR(sflags.setting_is_chosen, settings_counter);
    SET_PTR_DRAW(sflags.setting_is_chosen, settings_counter);
  }

  if (sflags.settings_val_draw) {
    sflags.settings_val_draw = 0;
    if (sflags.setting_is_chosen) {
      switch (settings_counter) {
        case SET_PS_START_NO:
          TFT.PrintString((eeprom.ps_autostart? "ON" : "OFF"), 3, AF_FONT, 1, SET_VAL_X, SET_UPP_INDENT_Y + SET_PS_START_NO * SET_Y_GAP, FONT_COLOR, BG_COLOR);
          break;
        case SET_TEMP_LIM_NO:
          TFT.PrintInt(eeprom.high_temp_limit,2,AF_FONT,1,SET_VAL_X,SET_UPP_INDENT_Y + SET_TEMP_LIM_NO * SET_Y_GAP,FONT_COLOR,BG_COLOR);
          break;
        case SET_MAX_VOL_NO:
          TFT.PrintInt(eeprom.vol_max, 2, AF_FONT, 1, SET_VAL_X, SET_UPP_INDENT_Y + SET_MAX_VOL_NO * SET_Y_GAP, FONT_COLOR, BG_COLOR);
          break;
        case SET_MAX_CUR_NO:
          TFT.PrintInt(eeprom.cur_max, 2, AF_FONT, 1, SET_VAL_X, SET_UPP_INDENT_Y + SET_MAX_CUR_NO * SET_Y_GAP, FONT_COLOR, BG_COLOR);
          break;
        case SET_GRAPH_TICK_NO:
          TFT.PrintInt(eeprom.graph_tick, 3, AF_FONT, 1, SET_VAL_X, SET_UPP_INDENT_Y + SET_GRAPH_TICK_NO * SET_Y_GAP, FONT_COLOR, BG_COLOR);
          break;
        case SET_CALIB_NO:
          vaw.calib_value = INA.getCalibration();
          TFT.PrintInt(vaw.calib_value, 5, AF_FONT, 1, SET_VAL_X, SET_UPP_INDENT_Y + SET_CALIB_NO * SET_Y_GAP, FONT_COLOR, BG_COLOR);
          break;



      }
    } else {
      SETTING_VAL_CLEAR(settings_counter);
      if (!sflags.set_show_cur) SETTING_VAL_CLEAR(10);
    }
  }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////

void EncoderFunc(void) {

  if (ENC.Click()) {
    switch (pages_counter) {
      case MAIN_PAGE_NO:
      case GRAPH_PAGE_NO:
        sflags.virt_btn_click = ~sflags.virt_btn_click;
        if (sflags.virt_btn_click == 0) {
          sflags.virt_btn_blink = 0;
          sflags.virt_btn_draw = 1;
        }
        switch (virt_btn_counter) {
          case COUNTER_PSOUT_NO:
            sflags.ps_out_on = ~sflags.ps_out_on;
            PORTD^=(1<<PD4);
            break;
          case COUNTER_SOLD_NO:
            sflags.sold_out_on = ~sflags.sold_out_on;
            PORTD^=(1<<PD5);
            sold_off_counter=0;
            break;
          case COUNTER_USB_NO:
          if (vaw.vol < 5.25f) {
            sflags.usb_out_on = ~sflags.usb_out_on;
            PORTD^=(1<<PD3);
          } else {
            sflags.virt_btn_click = 0;
            sflags.alarm_start=1;
          }
            break;
          case COUNTER_GRAPH_NO:
            switch (pages_counter) {
              case MAIN_PAGE_NO:
                pages_counter = GRAPH_PAGE_NO;
                sflags.graph_page_start = 1;
                sflags.virt_btn_click = 0;
                sflags.virt_btn_draw = 1;

                break;
              case GRAPH_PAGE_NO:
                pages_counter = MAIN_PAGE_NO;
                sflags.main_page_start = 1;
                sflags.virt_btn_click = 0;

                break;
            }
            break;
          case COUNTER_SET_NO:
            pages_counter = SETTINGS_PAGE_NO;
            sflags.settings_page_start = 1;
            sflags.setting_is_chosen = 0;
            settings_counter=0;
        }
        break;
      case SETTINGS_PAGE_NO:
        sflags.setting_is_chosen = ~sflags.setting_is_chosen;
        sflags.set_ptr_draw = 1;
        sflags.settings_val_draw = 1;
        if (settings_counter == SET_CALIB_NO) {
          sflags.set_show_cur = ~sflags.set_show_cur;
        }
        if (settings_counter == SET_RETURN_NO) {
          EEPROM_SaveSett();
          pages_counter = MAIN_PAGE_NO;
          StartStroke();
          sflags.main_page_start = 1;
          sflags.virt_btn_start = 1;
          sflags.virt_btn_click = 0;
          virt_btn_counter=0;
        }
        break;
    }
  }


  if (ENC.TurnRight()) {
    switch (pages_counter) {
      case MAIN_PAGE_NO:
      case GRAPH_PAGE_NO:
        if (!sflags.virt_btn_click) {
          old_virt_btn_counter = virt_btn_counter;
          virt_btn_counter++;
          if (virt_btn_counter >= 4) virt_btn_counter = 4;
          if (old_virt_btn_counter != virt_btn_counter) sflags.old_virt_btn_draw = 1;
          sflags.virt_btn_draw = 1;  //draw virtual upper buttons
        }
        break;
      case SETTINGS_PAGE_NO:
        if (!sflags.setting_is_chosen) {  //setting is chosen
          set_ptr_old_pos = settings_counter;
          settings_counter++;
          if (settings_counter >= 6) settings_counter = 6;
          sflags.set_ptr_draw = 1;
        } else {
          sflags.settings_val_draw = 1;
          switch (settings_counter) {
            case SET_PS_START_NO:
              eeprom.ps_autostart^=1;
              break;
            case SET_TEMP_LIM_NO:
              //set high temperature limit
              eeprom.high_temp_limit>=80?eeprom.high_temp_limit=80:eeprom.high_temp_limit++;
            case SET_MAX_VOL_NO:
              //set max voltage for graph -
              eeprom.vol_max>=30?eeprom.vol_max=30:eeprom.vol_max++;
              break;
            case SET_MAX_CUR_NO:
              //current limit-
              eeprom.cur_max>=10?eeprom.cur_max=10:eeprom.cur_max++;
              break;
            case SET_GRAPH_TICK_NO:
              //graph scroll time -
              eeprom.graph_tick>=1000?eeprom.graph_tick=1000:eeprom.graph_tick+=1;
              graph_scroll_delay=eeprom.graph_tick*1000;
              break;
            case SET_CALIB_NO:
              //INA calib value -
              break;
          }
          break;
        }
    }
  }


  if (ENC.TurnLeft()) {
    switch (pages_counter) {
      case MAIN_PAGE_NO:
      case GRAPH_PAGE_NO:
        if (!sflags.virt_btn_click) {
          old_virt_btn_counter = virt_btn_counter;
          virt_btn_counter <= 0 ? virt_btn_counter = 0 : virt_btn_counter--;
          if (old_virt_btn_counter != virt_btn_counter) sflags.old_virt_btn_draw = 1;
          sflags.virt_btn_draw = 1;  //draw virtual upper buttons
        }
        break;
      case SETTINGS_PAGE_NO:
        if (!sflags.setting_is_chosen) {  //setting is chosen
          set_ptr_old_pos = settings_counter;
          settings_counter--;
          if (settings_counter <= 0) settings_counter = 0;
          sflags.set_ptr_draw = 1;
        } else {
          sflags.settings_val_draw = 1;
          switch (settings_counter) {
            case SET_PS_START_NO:
              eeprom.ps_autostart^=1;
              break;
            case SET_TEMP_LIM_NO:
              //set high temperature limit
              eeprom.high_temp_limit<=20?eeprom.high_temp_limit=20:eeprom.high_temp_limit--;
            case SET_MAX_VOL_NO:
              //set max voltage for graph -
              eeprom.vol_max<=5?eeprom.vol_max=5:eeprom.vol_max--;
              break;
            case SET_MAX_CUR_NO:
              //current limit-
              eeprom.cur_max<=3?eeprom.cur_max=3:eeprom.cur_max--;
              break;
            case SET_GRAPH_TICK_NO:
              //graph scroll time -
              eeprom.graph_tick<=1?eeprom.graph_tick=1:eeprom.graph_tick-=1;
              graph_scroll_delay=eeprom.graph_tick*1000;
              break;
            case SET_CALIB_NO:
              //INA calib value -
              break;
          }
          break;
        }
    }
  }
}


//////////////////////////////////////////////////////////////////////////////////////////////////
void VirtUpButtons(void) {
  if (sflags.virt_btn_start) {
    for (uint8_t i = 1; i <= 4; i++) {
      sflags.virt_btn_start = 0;
      old_virt_btn_counter = i;
      sflags.old_virt_btn_draw = 1;
      VirtUpButtons();
      sflags.virt_btn_start = 1;
    }

    sflags.virt_btn_start = 0;
    sflags.virt_btn_draw = 1;
  }

  if (sflags.virt_btn_click) {
    if (MillisTick(&millis_tmr_virt_btn_blink, VIRT_BTN_BLINK_PERIOD)) {
      sflags.virt_btn_blink = ~sflags.virt_btn_blink;
      sflags.virt_btn_draw = 1;
    }
  }

  if (sflags.virt_btn_draw) {
    sflags.virt_btn_draw = 0;  //draw flag
    switch (virt_btn_counter) {
      case COUNTER_PSOUT_NO:
        TFT.FillRect(VUB_0_X, VUB_Y, VUB_0_L, VUB_HEIGHT, sflags.virt_btn_blink ? ST7735_ORANGE : FONT_COLOR);
        TFT.PrintString("P.S.", 4, AF_FONT, 1, VUB_0_FONT_X, VUB_FONT_Y, BG_COLOR, sflags.virt_btn_blink ? ST7735_ORANGE : FONT_COLOR);
        break;
      case COUNTER_SOLD_NO:
        TFT.FillRect(VUB_1_X, VUB_Y, VUB_1_L, VUB_HEIGHT, sflags.virt_btn_blink ? ST7735_ORANGE : FONT_COLOR);
        TFT.PrintString("SOLD", 4, AF_FONT, 1, VUB_1_FONT_X, VUB_FONT_Y, BG_COLOR, sflags.virt_btn_blink ? ST7735_ORANGE : FONT_COLOR);
        break;
      case COUNTER_USB_NO:
        TFT.FillRect(VUB_2_X, VUB_Y, VUB_2_L, VUB_HEIGHT, sflags.virt_btn_blink ? ST7735_ORANGE : FONT_COLOR);
        TFT.PrintString("USB", 3, AF_FONT, 1, VUB_2_FONT_X, VUB_FONT_Y, BG_COLOR, sflags.virt_btn_blink ? ST7735_ORANGE : FONT_COLOR);
        break;
      case COUNTER_GRAPH_NO:

        switch (pages_counter) {
          case MAIN_PAGE_NO:
            TFT.FillRect(VUB_3_X, VUB_Y, VUB_3_L, VUB_HEIGHT, FONT_COLOR);
            TFT.PrintString("GRAPH", 5, AF_FONT, 1, VUB_3_FONT_X, VUB_FONT_Y, BG_COLOR, FONT_COLOR);
            break;
          case GRAPH_PAGE_NO:
            TFT.FillRect(VUB_3_X, VUB_Y, VUB_3_L, VUB_HEIGHT, FONT_COLOR);
            TFT.PrintString("MAIN", 4, AF_FONT, 1, VUB_3_FONT_X + 3, VUB_FONT_Y, BG_COLOR, FONT_COLOR);
            break;
        }
        break;

      case COUNTER_SET_NO:
        TFT.FillRect(VUB_4_X, VUB_Y, VUB_4_L, VUB_HEIGHT, FONT_COLOR);
        TFT.PrintString("SET", 3, AF_FONT, 1, VUB_4_FONT_X, VUB_FONT_Y, BG_COLOR, FONT_COLOR);
        break;
    }
  }
  if (sflags.old_virt_btn_draw) {
    sflags.old_virt_btn_draw = 0;

    switch (old_virt_btn_counter) {
      case COUNTER_PSOUT_NO:
        TFT.FillRect(VUB_0_X, VUB_Y, VUB_0_L, VUB_HEIGHT, BG_COLOR);
        TFT.PrintString("P.S.", 4, AF_FONT, 1, VUB_0_FONT_X, VUB_FONT_Y, FONT_COLOR, BG_COLOR);
        break;
      case COUNTER_SOLD_NO:
        TFT.FillRect(VUB_1_X, VUB_Y, VUB_1_L, VUB_HEIGHT, BG_COLOR);
        TFT.PrintString("SOLD", 4, AF_FONT, 1, VUB_1_FONT_X, VUB_FONT_Y, FONT_COLOR, BG_COLOR);
        break;
      case COUNTER_USB_NO:
        TFT.FillRect(VUB_2_X, VUB_Y, VUB_2_L, VUB_HEIGHT, BG_COLOR);
        TFT.PrintString("USB", 3, AF_FONT, 1, VUB_2_FONT_X, VUB_FONT_Y, FONT_COLOR, BG_COLOR);
        break;
      case COUNTER_GRAPH_NO:
        switch (pages_counter) {
          case MAIN_PAGE_NO:
            TFT.FillRect(VUB_3_X, VUB_Y, VUB_3_L, VUB_HEIGHT, BG_COLOR);
            TFT.PrintString("GRAPH", 5, AF_FONT, 1, VUB_3_FONT_X, VUB_FONT_Y, FONT_COLOR, BG_COLOR);
            break;
          case GRAPH_PAGE_NO:
            TFT.FillRect(VUB_3_X, VUB_Y, VUB_3_L, VUB_HEIGHT, BG_COLOR);
            TFT.PrintString("MAIN", 4, AF_FONT, 1, VUB_3_FONT_X + 3, VUB_FONT_Y, FONT_COLOR, BG_COLOR);
            break;
        }
        break;
      case COUNTER_SET_NO:
        TFT.FillRect(VUB_4_X, VUB_Y, VUB_4_L, VUB_HEIGHT, BG_COLOR);
        TFT.PrintString("SET", 3, AF_FONT, 1, VUB_4_FONT_X, VUB_FONT_Y, FONT_COLOR, BG_COLOR);
        break;
    }
  }
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
