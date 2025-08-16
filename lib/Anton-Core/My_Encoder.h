#ifndef My_Encoder_h
#define My_Encoder_h

#include <avr/io.h>
#include <avr/interrupt.h>

#include "My_Millis.h"

/* Instruction:
	-set pins defines in class
	-set types defines in class
Programm flow	
	-class/object
	-interrupts
	int main()
		-interrupts_init
	while(1)
		MainTick();
		if (click)
		if (turn)
		...
*/

//MAIN DEFINES 
//////////////////////////////////////////////////////////////////////////

//PINS DEFINES
//////////////////////////////////////////
//only S1 pin has to be connected to a interrupt poll source pin
//other pins can be connected to any MCU pins

#define ENC_S1_STATE ((PINC >> PINC2) & 1)
#define ENC_S2_STATE ((PINC >> PINC1) & 1)
#define ENC_KEY_STATE ((PINC >> PINC0) & 1)

#define ENAB_PCINT_CLICK() PCMSK1|=(1<<PCINT8) //ENC_KEY
#define DISAB_PCINT_CLICK() PCMSK1&=~(1<<PCINT8) 

#define ENAB_PCINT_TURN() PCMSK1|=(1<<PCINT10) //ENC_S1
#define DISAB_PCINT_TURN() PCMSK1&=~(1<<PCINT10)

//USER SETTINGS
/////////////////////////////////////////
#define USE_INTERRUPTS_INIT //defne for interrupts init

//TURN
//#define USE_INT_FOR_TURN
#define USE_PCINT_FOR_TURN
//#define USE_LOOP_FOR_TURN //in this mode you will need MainTick

//CLICK -> 1 physical click for 1 loop/while/switch cycle ("Click" bool funct clears click's flag)
#define USE_PCINT_FOR_CLICK //in this mode you will need MainTick
//#define USE_LOOP_FOR_CLICK //in this mode you will need MainTick

//ADDITIONAL FUNCTIONS
//#define USE_HOLD_TURN //if you need turn while hold action
#define USE_FAST_TURN //if you need fast turn action

//TIME SETTINGS x*10 ms
/////////////////////////////////////////
#define ENC_POLL_FREQ 10 //polling frequency
#define ENC_BUT_DEBOUNCE_INTERVAL 2
#define ENC_BUT_HOLD_INTERVAL 40
#define ENC_FAST_TURN_INTERVAL 5
////////////////////////////////////////////////////////////////////////////


//Action flags
#define ENC_AF_TURN_RIGHT 0
#define ENC_AF_TURN_LEFT 1
#define ENC_AF_HOLD_TURN_RIGHT 2
#define ENC_AF_HOLD_TURN_LEFT 3
#define ENC_AF_TURN_FAST_RIGHT 4
#define ENC_AF_TURN_FAST_LEFT 5
#define ENC_AF_CLICK 6
#define ENC_AF_HOLD 7

//Service flags
#define ENC_SF_TURN_STOP 8
#define ENC_SF_CLICK_STOP 9
#define ENC_SF_CLICK 10
#define ENC_SF_TURN_FAST_RIGHT 11
#define ENC_SF_TURN_FAST_LEFT 12





// INTERRUPTS
///////////////////////////////////////////////////////////////////
/*
//INT0 interrupt for turn
ISR(INT0_vect) {
  ENC.TurnFlagISR();
}
*/
/*
//PCINT interrupt for turn and click
ISR(PCINT0_vect) {
  ENC.TurnFlagISR();
  ENC.ClickFlagISR();
}
*/
/*
//PCINT interrupt for click
ISR(PCINT1_vect) {
  ENC.ClickFlagISR();
}
*/
///////////////////////////////////////////////////////////////////

// INTERRUPTS INIT
///////////////////////////////////////////////////////////////////
#ifdef USE_INTERRUPTS_INIT
void InterruptsInit(void) {

/* //USE_PC0_INTERRUPT
  EICRA |= (1 << ISC01);  //falling edge generates an interrupt request for INT0_vect
  EIMSK |= (1 << INT0);   //Interrupt 0 - enable
  sei(); //set enable intterupts
 */
/*
//USE_PC1_INTERRUPT
  EICRA |= (1 << ISC11);  //falling edge generates an interrupt request for INT1_vect
  EIMSK |= (1 << INT1);   //Interrupt 1 - enable
  sei();                  //set enable intterupts
*/

//USE_PCINT_INTERRUPT 
  
  //PCICR|=1<<PCIE0; //PCINT0-7 enable  //PCINT0_vect
  PCICR|=1<<PCIE1; //PCINT8-14 enable  //PCINT1_vect
  //PCICR|=1<<PCIE2; //PCINT23-16 enable  //PCINT2_vect
  //PCMSK0|=1<<PCINTx; //x=0-7 ( PCINT 0-7)
  //PCMSK1|=1<<PCINTx; //x=8-14 ( PCINT 8-14)
  //PCMSK2|=1<<PCINTx; //x=16-23 ( PCINT 16-23)
  ENAB_PCINT_CLICK(); //PCMSK1|=(1<<PCINT9)
  ENAB_PCINT_TURN(); //PCMSK1|=(1<<PCINT10);
  sei();                    //set enable intterupts

}
#endif
////////////////////////////////////////////////////////////////////





//CLASS
///////////////////////////////////////////////////////////////////
class ENCODER {
public:
  ENCODER();
  volatile uint16_t enc_flags;
  
  void MainTick(void);
  void TurnFlagISR(void);
  void ClickFlagISR(void);
  bool TurnLeft(void);
  bool TurnRight(void);
  bool Click(void);
  bool Hold(void);
  bool HoldTurnRight(void);
  bool TurnFastLeft(void);
  bool TurnFastRight(void);
  bool HoldTurnLeft(void);
  uint16_t FlagsCheckSerial(void);

//Private
////////////////////////////////////////////////////////// 
  inline void SetFlag(volatile uint16_t *flag,uint8_t shift);
  inline void ClearFlag(volatile uint16_t *flag,uint8_t shift);
  inline bool ReadFlag(volatile uint16_t *flag,uint8_t shift);
////////////////////////////////////////////////////////// 
  
};
//////////////////////////////////////////////////////////////////

ENCODER::ENCODER() {}  //empty constructor


//////////////////////////////////////////////////////////////////////////////////////////
//----------------------------//
#ifdef USE_LOOP_FOR_TURN
void ENCODER::MainTick(void) 
{
		if (!(ENC_S1_STATE & ENC_S2_STATE)) {
			if (ENC_S2_STATE && !ReadFlag(&enc_flags,ENC_SF_TURN_STOP)) {
#endif
//----------------------------//
#ifdef USE_PCINT_FOR_TURN
void ENCODER::TurnFlagISR(void) {
		if (!ENC_S1_STATE) {
			if (ENC_S2_STATE && !ReadFlag(&enc_flags,ENC_SF_TURN_STOP)) {
#endif
//----------------------------//
#ifdef USE_INT_FOR_TURN
void ENCODER::TurnFlagISR(void) {
		if (ENC_S2_STATE) {
#endif
////////////////////////////////		
			
			
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
#ifndef USE_HOLD_TURN
#ifndef USE_FAST_TURN
		SetFlag(&enc_flags,ENC_AF_TURN_LEFT); //main turn poll
#endif
#endif

#ifdef USE_HOLD_TURN
#ifndef USE_FAST_TURN
		if (ReadFlag(&enc_flags,ENC_AF_HOLD)) SetFlag(&enc_flags,ENC_AF_HOLD_TURN_LEFT);
			else SetFlag(&enc_flags,ENC_AF_TURN_LEFT);
#endif
#endif

#ifndef USE_HOLD_TURN
#ifdef USE_FAST_TURN
		SetFlag(&enc_flags,ENC_SF_TURN_FAST_LEFT);
#endif
#endif

#ifdef USE_HOLD_TURN
#ifdef USE_FAST_TURN
		if (ReadFlag(&enc_flags,ENC_AF_HOLD)) SetFlag(&enc_flags,ENC_AF_HOLD_TURN_LEFT);
			else SetFlag(&enc_flags,ENC_SF_TURN_FAST_LEFT);
#endif
#endif
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//



////////////////////////////
#ifdef USE_LOOP_FOR_TURN
				SetFlag(&enc_flags,ENC_SF_TURN_STOP);
			}
			if (ENC_S1_STATE && !ReadFlag(&enc_flags,ENC_SF_TURN_STOP)) {
#endif
//------------------------//
#ifdef USE_PCINT_FOR_TURN
				SetFlag(&enc_flags,ENC_SF_TURN_STOP);
			}
			if (!ENC_S2_STATE) {
#endif
//------------------------//
#ifdef USE_INT_FOR_TURN
			} else {
#endif
////////////////////////////


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//
#ifndef USE_HOLD_TURN
#ifndef USE_FAST_TURN
		SetFlag(&enc_flags,ENC_AF_TURN_RIGHT); //main turn poll
#endif
#endif

#ifdef USE_HOLD_TURN
#ifndef USE_FAST_TURN
		if (ReadFlag(&enc_flags,ENC_AF_HOLD)) SetFlag(&enc_flags,ENC_AF_HOLD_TURN_RIGHT);
			else SetFlag(&enc_flags,ENC_AF_TURN_RIGHT);
#endif
#endif

#ifndef USE_HOLD_TURN
#ifdef USE_FAST_TURN
		SetFlag(&enc_flags,ENC_SF_TURN_FAST_RIGHT);
#endif
#endif

#ifdef USE_HOLD_TURN
#ifdef USE_FAST_TURN
		if (ReadFlag(&enc_flags,ENC_AF_HOLD)) SetFlag(&enc_flags,ENC_AF_HOLD_TURN_RIGHT);
			else SetFlag(&enc_flags,ENC_SF_TURN_FAST_RIGHT);
#endif
#endif
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++//


////////////////////////////
#ifdef USE_LOOP_FOR_TURN
				SetFlag(&enc_flags,ENC_SF_TURN_STOP);
			}
		}
		if (ENC_S1_STATE && ENC_S2_STATE) ClearFlag(&enc_flags,ENC_SF_TURN_STOP);
#endif
//------------------------//
#ifdef USE_PCINT_FOR_TURN
				SetFlag(&enc_flags,ENC_SF_TURN_STOP);
			}
		}
		if (ENC_S1_STATE) ClearFlag(&enc_flags,ENC_SF_TURN_STOP);
}
void ENCODER::MainTick(void) 
{
#endif
//------------------------//
#ifdef USE_INT_FOR_TURN
		}
}
void ENCODER::MainTick(void) 
{
#endif
///////////////////////////////////////////////////////////////////////////////////////////////////


	static uint32_t enc_poll_tmr;
	static uint16_t counter;
#ifdef USE_FAST_TURN
	static uint8_t poll_counter;
	static uint8_t turns_counter;
#endif

//Polling
	if (Millis()-enc_poll_tmr>=ENC_POLL_FREQ) {
		enc_poll_tmr=Millis();

		
#ifdef USE_LOOP_FOR_CLICK
	//interval poll way
		if (!ENC_KEY_STATE) counter++;
			else {
				counter=0;
				ClearFlag(&enc_flags,ENC_SF_CLICK_STOP);
				ClearFlag(&enc_flags,ENC_AF_CLICK);
				ClearFlag(&enc_flags,ENC_AF_HOLD);
			}
		if (counter>ENC_BUT_DEBOUNCE_INTERVAL && !ReadFlag(&enc_flags,ENC_SF_CLICK_STOP)) {
			SetFlag(&enc_flags,ENC_AF_CLICK);
			SetFlag(&enc_flags,ENC_SF_CLICK_STOP);
		}
		if (counter>ENC_BUT_HOLD_INTERVAL) SetFlag(&enc_flags,ENC_AF_HOLD);
		
	
#endif

#ifdef USE_PCINT_FOR_CLICK
	//PCINT + interval poll

		if (ENC_KEY_STATE) {
			counter=0;
			ENAB_PCINT_CLICK();
			ClearFlag(&enc_flags,ENC_AF_HOLD);
			ClearFlag(&enc_flags,ENC_AF_CLICK);
		} else counter++;
		if (counter>ENC_BUT_DEBOUNCE_INTERVAL && ReadFlag(&enc_flags,ENC_SF_CLICK)) {
			SetFlag(&enc_flags,ENC_AF_CLICK);
			ClearFlag(&enc_flags,ENC_SF_CLICK);
		}
		if (counter>ENC_BUT_HOLD_INTERVAL) SetFlag(&enc_flags,ENC_AF_HOLD);
	
	
#endif
	

#ifdef USE_FAST_TURN
		poll_counter++; //to make long poll for FastTurn
		if (poll_counter>5) { // enc_poll_freq * poll_counter ( 20 ms * 5 = 100 ms)
			poll_counter=0;
			turns_counter=0;
		}
		if (ReadFlag(&enc_flags,ENC_SF_TURN_FAST_LEFT)) {
			turns_counter++;
			ClearFlag(&enc_flags,ENC_SF_TURN_FAST_LEFT);
			if (turns_counter>1) SetFlag(&enc_flags,ENC_AF_TURN_FAST_LEFT);
			if (turns_counter==1) SetFlag(&enc_flags,ENC_AF_TURN_LEFT);
		}
		if (ReadFlag(&enc_flags,ENC_SF_TURN_FAST_RIGHT)) {
			turns_counter++;
			ClearFlag(&enc_flags,ENC_SF_TURN_FAST_RIGHT);
			if (turns_counter>1) SetFlag(&enc_flags,ENC_AF_TURN_FAST_RIGHT);
			if (turns_counter==1) SetFlag(&enc_flags,ENC_AF_TURN_RIGHT);
		}
	}
	
#endif
	
	
}

////////////////////////////////////////////////////////////////////////////////////////////




#ifdef USE_PCINT_FOR_CLICK
void ENCODER::ClickFlagISR(void) {
	if (!ENC_KEY_STATE) {
	SetFlag(&enc_flags,ENC_SF_CLICK);
	DISAB_PCINT_CLICK(); //disable PCINT7 interrupt for a debounce
	}
}
#endif

bool ENCODER::TurnRight(void) {
#ifdef USE_INT_FOR_TURN
	if (ReadFlag(&enc_flags,ENC_AF_TURN_RIGHT)) {
		ClearFlag(&enc_flags,ENC_AF_TURN_RIGHT);
	return 1;
  } else return 0;	
#endif
#ifndef USE_INT_FOR_TURN
	if (ReadFlag(&enc_flags,ENC_AF_TURN_RIGHT) && !ReadFlag(&enc_flags,ENC_SF_TURN_STOP)) {
		ClearFlag(&enc_flags,ENC_AF_TURN_RIGHT);
		return 1;
	} else return 0;	
#endif
}

bool ENCODER::TurnLeft(void) {
#ifdef USE_INT_FOR_TURN
	if (ReadFlag(&enc_flags,ENC_AF_TURN_LEFT)) {
		ClearFlag(&enc_flags,ENC_AF_TURN_LEFT);
	return 1;
  } else return 0;	
#endif
#ifndef USE_INT_FOR_TURN
	if (ReadFlag(&enc_flags,ENC_AF_TURN_LEFT) && !ReadFlag(&enc_flags,ENC_SF_TURN_STOP)) {
		ClearFlag(&enc_flags,ENC_AF_TURN_LEFT);
		return 1;
	} else return 0;	
#endif
}

bool ENCODER::Click(void) {
	if (ReadFlag(&enc_flags,ENC_AF_CLICK)) {
		ClearFlag(&enc_flags,ENC_AF_CLICK);
#ifdef USE_PCINT_FOR_CLICK
		ENAB_PCINT_CLICK();
#endif
	return 1;
  } else return 0;
}

bool ENCODER::Hold(void) {
	return ReadFlag(&enc_flags,ENC_AF_HOLD);
}

#ifdef USE_HOLD_TURN
bool ENCODER::HoldTurnLeft(void) {
	if (ReadFlag(&enc_flags,ENC_AF_HOLD_TURN_LEFT)) {
		ClearFlag(&enc_flags,ENC_AF_HOLD_TURN_LEFT);
	return 1;
  } else return 0;
}

bool ENCODER::HoldTurnRight(void) {
	if (ReadFlag(&enc_flags,ENC_AF_HOLD_TURN_RIGHT)) {
		ClearFlag(&enc_flags,ENC_AF_HOLD_TURN_RIGHT);
	return 1;
  } else return 0;
}
#endif

#ifdef USE_FAST_TURN
bool ENCODER::TurnFastLeft(void) {
	if (ReadFlag(&enc_flags,ENC_AF_TURN_FAST_LEFT)) {
		ClearFlag(&enc_flags,ENC_AF_TURN_FAST_LEFT);
	return 1;
  } else return 0;
}

bool ENCODER::TurnFastRight(void) {
	if (ReadFlag(&enc_flags,ENC_AF_TURN_FAST_RIGHT)) {
		ClearFlag(&enc_flags,ENC_AF_TURN_FAST_RIGHT);
	return 1;
  } else return 0;
}
#endif

uint16_t ENCODER::FlagsCheckSerial(void) {
	return (uint16_t)enc_flags;
}

//PRIVATE
//////////////////////////////////////////////////////////////////
void ENCODER::SetFlag(volatile uint16_t *flag,uint8_t shift) {
	*flag|=(1<<shift);
}

void ENCODER::ClearFlag(volatile uint16_t *flag,uint8_t shift) {
	*flag&=~(1<<shift);
}

bool ENCODER::ReadFlag(volatile uint16_t *flag,uint8_t shift) {
	return ((*flag >> shift) & 1);
}
//////////////////////////////////////////////////////////////////




#endif


	/*
#ifdef USE_LOOP_FOR_TURN
    if (!ENC_S1_STATE || !ENC_S2_STATE) {
      if (ENC_S1_STATE && !ReadFlag(&enc_flags,ENC_SF_TURN_STOP)) {
#ifndef USE_FAST_TURN
		SetFlag(&enc_flags,ENC_AF_TURN_RIGHT); //main poll
#endif
#ifdef USE_HOLD_TURN
		SetFlag(&enc_flags,ENC_AF_HOLD_TURN_RIGHT);
#endif
#ifdef USE_FAST_TURN
		SetFlag(&enc_flags,ENC_SF_TURN_FAST_RIGHT);
#endif
		SetFlag(&enc_flags,ENC_SF_TURN_STOP);
      } else if (ENC_S2_STATE && !ReadFlag(&enc_flags,ENC_SF_TURN_STOP)) {
#ifndef USE_FAST_TURN
		SetFlag(&enc_flags,ENC_ACTION_TURN_LEFT); //main poll
#endif
#ifdef USE_HOLD_TURN
		SetFlag(&enc_flags,ENC_AF_HOLD_TURN_LEFT);
#endif
#ifdef USE_FAST_TURN
		SetFlag(&enc_flags,ENC_SF_TURN_FAST_LEFT);
#endif
        SetFlag(&enc_flags,ENC_SF_TURN_STOP);
      }
    }
    if (ENC_S1_STATE && ENC_S2_STATE) ClearFlag(ENC_SF_TURN_STOP);
#endif
*/

/*
	//Usual click, only debounce
	//Works fine, but it sets 1 every debounce time
	//Need to cleen flag at Click function
	if (!ENC_KEY_STATE && (Millis()-debounce_tmr)>=200) {
		debounce_tmr=Millis();
		SetFlag(&enc_flags,ENC_AF_CLICK);
	}
*/
/*
	// debounce timer as hold timer + counter of funct enterance
	//works bad : 
	//-couple clicks before hold
	//-bad decounce elimination
	if ((!ENC_KEY_STATE) && ((Millis()-hold_tmr)>=300)) {
		
		counter++;
		if (counter==1) SetFlag(&enc_flags,ENC_AF_CLICK);
		if (counter>1) SetFlag(&enc_flags,ENC_AF_HOLD);
		hold_tmr=Millis();
	}
	if (ENC_KEY_STATE && (Millis()-hold_tmr>=300)) counter=0;
*/

/*
	//Debounce + time count after click
	//works bad:
	//-count at start of program
	//-button click can be from 2 to 104 ms, 
	if (!ENC_KEY_STATE && (Millis()-debounce_tmr)>=200) {
		counter=Millis()-count_tmr;
		debounce_tmr=Millis();
	}
	if (ENC_KEY_STATE) {
		count_tmr=Millis();
		counter=0;
	}
	if (counter<130 && counter>1) SetFlag(&enc_flags,ENC_AF_CLICK);
	if (counter>400) SetFlag(&enc_flags,ENC_AF_HOLD);
	
	if (counter==0) {
		ClearFlag(&enc_flags,ENC_AF_CLICK);
		ClearFlag(&enc_flags,ENC_AF_HOLD);
	}
	if (!counter==0) return counter;
*/
/*
	//stop flag + debounce for push + debounce for release
	//works as usual millis debounce becouse stop flag changes during release
	if (!ENC_KEY_STATE && !stop_flag && (Millis()-push_deb_tmr)>=200) {
		push_deb_tmr=Millis();
		stop_flag=1;
		SetFlag(&enc_flags,ENC_AF_CLICK);
	}
	if (ENC_KEY_STATE && stop_flag && (Millis()-release_deb_tmr)>=200) {
		release_deb_tmr=Millis();
		stop_flag=0;
		ClearFlag(&enc_flags,ENC_AF_CLICK);
	}
*/