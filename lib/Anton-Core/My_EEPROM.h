#ifndef My_EEPROM_h
#define My_EEPROM_h

void EEPROM_Write(uint8_t address, uint8_t data) {

    while (EECR&(1<<EEPE)); //wait for prev write completion
    EEAR=address;
    EEDR=data;
    EECR|=(1<<EEMPE);   //master write enable
    EECR|=(1<<EEPE);    //write enable

}

uint8_t EEPROM_Read(uint8_t address) {

    while (EECR&(1<<EEPE)); //wait for prev write completion
    EEAR=address;
    EECR|=(1<<EERE);    //start EEPROM reading
    return EEDR;

}



#endif