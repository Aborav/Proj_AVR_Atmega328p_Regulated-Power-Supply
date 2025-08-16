#ifndef _Millis_H
#define _Millis_H

#include <avr/interrupt.h>
#include <avr/io.h>

//////////////////////////////////////////////////////////////////////////////////
#define TIMER0_MILLIS //use Timer 0, CRC mode

#define USE_PTR_IN_FUCT //use variant to create uiint32_t and put in func
//#define USE_TIMER_CLASS //use timer class, need to create class object in scetch
//////////////////////////////////////////////////////////////////////////////////
volatile uint32_t millis_tick;

void MillisInit(void);
uint32_t Millis(void);
bool MillisTick(uint32_t *counter, uint16_t delay);


// Millis creation
///////////////////////////////////////////////////////////////////
#ifdef TIMER0_MILLIS
ISR(TIMER0_COMPA_vect) {
  millis_tick < 4000000000 ? millis_tick++ : millis_tick = 0;
}
#endif

void MillisInit(void) {
#ifdef TIMER0_MILLIS
  //TCCR0A - Timer/Counter Register A
  TCCR0A |= 1 << WGM01;                 //Mode of operation of Timer 0 and 2 - CTC (clear timer on compare match)
  TCCR0A |= 1 << COM0A1;                //clear OCOA on compare match
  OCR0A = 248;                          //compare register ( 1 mc )
  TCCR0B |= (1 << CS00) | (1 << CS01);  // prescaler 1/64
  TIMSK0 |= 1 << OCIE0A;                // compare match A interrupt enable
  sei();
#endif
}

uint32_t Millis(void) {
	return (uint32_t)millis_tick;
}
	
#ifdef USE_PTR_IN_FUCT
//to use this func create global variable uint32_t and put address in "counter" argument
bool MillisTick(uint32_t *counter, uint16_t delay) 
{
  if (millis_tick - *counter <= delay) {
    //*flag=0;
    return 0;
  } else {
    *counter = Millis();
    //*flag=1;
    return 1;
  }
}
#endif
/////////////////////////////////////////////////////////////////////////////
#ifdef USE_TIMER_CLASS
 class MILLIS_TIMER {
  public:
  uint32_t tmr;
  int period;
  MILLIS_TIMER (uint16_t period);
  bool MillisFlag() {
    if (Millis()-tmr>=period) {
      tmr=millis();
      return 1;
    }
    return 0;
  }
  };
#endif



#endif




