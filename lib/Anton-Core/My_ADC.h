#ifndef My_ADC_h
#define My_ADC_h

#define READ_10_BIT
//#define READ_8_BIT


//Init
////////////////////////////////////////////////////////////////////////
#ifdef READ_10_BIT
void ADC_Init(void) {
ADCSRA=(1<<ADEN)|(1<<ADPS2)|(ADPS1)|(ADPS0); //ADC enable, x128 prescaler
}
#endif

#ifdef READ_8_BIT
void ADC_Init(void) {
ADCSRA=(1<<ADEN)|(1<<ADLAR)|(1<<ADPS2)|(ADPS1)|(ADPS0); //ADC enable, x128 prescaler
}
#endif
/////////////////////////////////////////////////////////////////////////



//Read
////////////////////////////////////////////////////////////////////////
#ifdef READ_10_BIT
uint16_t ADC_Read(uint8_t channel)
{
	uint8_t low, high;
	ADMUX = (1 << REFS0) | (channel & 0x07);
	ADCSRA |= (1 << ADSC);
	while (ADCSRA & (1 << ADSC));
	low  = ADCL;
	high = ADCH;
	return (high << 8) | low;
}
#endif

#ifdef READ_8_BIT
uint8_t ADC_Read (uint8_t channel) {
  ADMUX |= (1 << REFS0) | channel; // channel 0-7 ADC
  ADCSRA |= (1 << ADSC);
  while (ADCSRA & (1 << ADSC));
  return ADCH;
}
#endif
////////////////////////////////////////////////////////////////////////

/*//NTC measurement function
 float NTC_Read(uint16_t adc_meas) {
  float tr = 1023.0 / adc_meas - 1;
  tr = NTC_SERIAL_RESISTOR / tr;
  float temperature = tr / NTC_RESISTANCE; // (R/Ro)
  temperature = log(temperature); // ln(R/Ro)
  temperature /= NTC_B_FACTOR; // 1/B * ln(R/Ro)
  temperature += 1.0 / (NTC_NOMINAL_T + 273.15); // + (1/To)
  temperature = 1.0 / temperature; // Invert
  temperature -= 273.15;
  return temperature;
} */

#endif