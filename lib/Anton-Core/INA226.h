#ifndef _INA226_h
#define _INA226_h


/*
Конструктор:
    INA226 ina226 (Сопротивление шунта, Максимальный ожидаемый ток, Адрес на шине I2c)

    INA226 ina226;						// Стандартные значения для модуля INA226 (0.1 Ом, 0.8 А, адрес 0x40) - подойдет для одного модуля
    INA226 ina226 (0x41);				// Шунт и макс. ток по умолчанию, адрес 0x41 - подойдет для нескольких модулей
    INA226 ina226 (0.05f);				// Шунт 0.05 Ом, макс. ток и адрес по умолчанию (0.8 А, 0x40) - Допиленный модуль или голая м/с
    INA226 ina226 (0.05f, 1.5f);		// Шунт 0.05 Ома, макс. ожидаемый ток 1.5 А, адрес по умолчанию (0x40) - Допиленный модуль или голая м/с
    INA226 ina226 (0.05f, 1.5f, 0x41);	// Шунт 0.05 Ома, макс. ожидаемый ток 1.5 А, адрес 0x41  - Допиленные модули или голые м/с

Методы:
        bool begin();							    // Инициализация модуля и проверка присутствия, вернет false если INA226 не найдена
        bool begin(SCL, SDA);						// Инициализация модуля для ESP8266/ESP32
    void sleep(true / false);				    // Включение и выключение режима низкого энергопотребления, в зависимости от аргумента
    void setAveraging(avg);					    // Установка количества усреднений измерений (см. таблицу ниже)
    void setSampleTime(ch, time);			    // Установка времени выборки напряжения и тока (INA226_VBUS / INA226_VSHUNT), по умолчанию INA226_CONV_1100US

    float getShuntVoltage(); 				    // Прочитать напряжение на шунте
    float getVoltage();	 					    // Прочитать напряжение
    float getCurrent();  					    // Прочитать ток
    float getPower(); 						    // Прочитать мощность

    uint16_t getCalibration();	 			    // Прочитать калибровочное значение (после старта рассчитывается автоматически)
    void setCalibration(calibration value);	    // Записать калибровочное значение 	(можно хранить его в EEPROM)
    void adjCalibration(calibration offset);    // Подкрутить калибровочное значение на указанное значение (можно менять на ходу)

    Версия 1.0 от 31.10.2021
*/

//I2C SETTINGS
///////////////////////////////////////////////////////
//Address
#define INA226_I2C_ADDRESS 0x40
////////////////////////////////////////////////////////
//SCL_FREQ=CPU_CLOCK_FREQ/(16+2*(TWBR)*(Prescaler)
//TWBR = ((F_CPU / TWI_FREQ) - 16) / 2;
///////////////////////////////////////
#define I2C_TWBR_VALUE 12 //400kHz
//#define I2C_TWBR_VALUE 72 //100kHz
////////////////////////////////////////////////////////
#define I2C_SCL_1() PORTC|=1<<PC5;
#define I2C_SDA_1() PORTC|=1<<PC4;
#define I2C_MRW_ST_MASK_START_OK 0x08
#define I2C_MW_ST_MASK_SLAW_ACK 0x18
#define I2C_MW_ST_MASK_DATA_ACK 0x28
#define	I2C_MR_ST_MASK_SLAR_ACK 0x40
#define I2C_MR_ST_MASK_DATA_ACK 0x50
////////////////////////////////////////////////////////

/* Public-определения (константы) */
#define INA226_VBUS true     // Канал АЦП, измеряющий напряжение шины (0-36в)
#define INA226_VSHUNT false  // Канал АЦП, измеряющий напряжение на шунте

#define INA226_CONV_140US 0b000  // Время выборки (накопления сигнала для оцифровки)
#define INA226_CONV_204US 0b001
#define INA226_CONV_332US 0b010
#define INA226_CONV_588US 0b011
#define INA226_CONV_1100US 0b100
#define INA226_CONV_2116US 0b101
#define INA226_CONV_4156US 0b110
#define INA226_CONV_8244US 0b111

#define INA226_AVG_X1 0b000  // Встроенное усреднение (пропорционально увеличивает время оцифровки)
#define INA226_AVG_X4 0b001
#define INA226_AVG_X16 0b010
#define INA226_AVG_X64 0b011
#define INA226_AVG_X128 0b100
#define INA226_AVG_X256 0b101
#define INA226_AVG_X512 0b110
#define INA226_AVG_X1024 0b111

/* Private-определения (адреса) */
#define INA226_CFG_REG_ADDR 0x00
#define INA226_SHUNT_REG_ADDR 0x01
#define INA226_VBUS_REG_ADDR 0x02
#define INA226_POWER_REG_ADDR 0x03
#define INA226_CUR_REG_ADDR 0x04
#define INA226_CAL_REG_ADDR 0x05

class INA226 {
   public:
    INA226(const float r_shunt = 0.1f, const float i_max = 0.8f, const uint8_t address = 0x40)
        : _r_shunt(r_shunt), _i_max(i_max), _iic_address(address) {}

    INA226(const uint8_t address)
        : _r_shunt(0.1f), _i_max(0.8f), _iic_address(address) {}

    // Инициализация и проверка
    bool begin(int __attribute__((unused)) sda = 0, int __attribute__((unused)) scl = 0) {
        I2C_Init();
        if (!testConnection()) return false;  // Проверка присутствия
        calibrate();                          // расчёт калибровочного значения и инициализация
        return true;                          // Вернуть true если все ок
    }

    // Установка / снятие режима сна
    void sleep(bool state) {
        uint16_t cfg_register = I2C_Read(INA226_CFG_REG_ADDR) & ~(0b111);        // Прочитать конф. регистр и стереть биты режима
        I2C_Write(INA226_CFG_REG_ADDR, cfg_register | (state ? 0b000 : 0b111));  // Записать новое значение конф. регистра с выбранным режимом
    }

    // Подстройка калибровочного значения
    void adjCalibration(int16_t adj) {
        setCalibration(getCalibration() + adj);  // Читаем и модифицируем значение
        _cal_value = _cal_value + adj;           // Обновляем внутреннюю переменную
    }

    // Установка калибровочного значения
    void setCalibration(uint16_t cal) {
        I2C_Write(INA226_CAL_REG_ADDR, cal);  // Пишем значение в регистр калибровки
        _cal_value = cal;                         // Обновляем внутреннюю переменную
    }

    // Чтение калибровочного значения
    uint16_t getCalibration(void) {
        _cal_value = I2C_Read(INA226_CAL_REG_ADDR);  // Обновляем внутреннюю переменну
        return _cal_value;                               // Возвращаем значение
    }

    // Установка встроенного усреднения выборок
    void setAveraging(uint8_t avg) {
        uint16_t cfg_register = I2C_Read(INA226_CFG_REG_ADDR) & ~(0b111 << 9);  // Читаем конф. регистр, сбросив биты AVG2-0
        I2C_Write(INA226_CFG_REG_ADDR, cfg_register | avg << 9);                // Пишем новое значение конф. регистр
    }

    // Установка разрешения для выбранного канала
    void setSampleTime(bool ch, uint8_t mode) {
        uint16_t cfg_register = I2C_Read(INA226_CFG_REG_ADDR);  // Читаем конф. регистр
        cfg_register &= ~((0b111) << (ch ? 6 : 3));                 // Сбрасываем нужную пачку бит, в зависимости от канала
        cfg_register |= mode << (ch ? 6 : 3);                       // Пишем нужную пачку бит, в зависимости от канала
        I2C_Write(INA226_CFG_REG_ADDR, cfg_register);           // Пишем новое значение конф. регистра
    }

    // Чтение напряжения на шунте
    float getShuntVoltage(void) {
        setCalibration(_cal_value);                           // Принудительное обновление калибровки (на случай внезапного ребута INA219)
        int16_t value = I2C_Read(INA226_SHUNT_REG_ADDR);  // Чтение регистра напряжения шунта
        return value * 0.0000025f;                            // LSB = 2.5uV = 0.0000025V, умножаем и возвращаем
    }

    // Чтение напряжения
    float getVoltage(void) {
        uint16_t value = I2C_Read(INA226_VBUS_REG_ADDR);  // Чтение регистра напряжения
        return value * 0.00125f;                              // LSB = 1.25mV = 0.00125V, Сдвигаем значение до 12 бит и умножаем
    }

    // Чтение тока
    float getCurrent(void) {
        setCalibration(_cal_value);                         // Принудительное обновление калибровки (на случай внезапного ребута INA219)
        int16_t value = I2C_Read(INA226_CUR_REG_ADDR);  // Чтение регистра тока
        float f_value = value * _current_lsb; // LSB рассчитывается на основе макс. ожидаемого тока, умножаем и возвращаем
        if (f_value<0) f_value*=-1;
        return f_value;                        
    }

    // Чтение мощности
    float getPower(void) {
        setCalibration(_cal_value);                            // Принудительное обновление калибровки (на случай внезапного ребута INA219)
        uint16_t value = I2C_Read(INA226_POWER_REG_ADDR);  // Чтение регистра мощности
        return (uint16_t)(value * _power_lsb);                             // LSB в 25 раз больше LSB для тока, умножаем возвращаем
    }

    struct {
		unsigned start_error:1;
		unsigned slaw_no_ack:1;
		unsigned data_w_no_ack:1;
		unsigned slar_no_ack:1;
		unsigned data_r_no_ack:1;
	} i2c_flag;

    const float _r_shunt = 0.0;         // Сопротивление шунта
    const float _i_max = 0.0;           // Макс. ожидаемый ток
    const uint8_t _iic_address = 0x00;  // Адрес на шине I2c

    float _current_lsb = 0.0;  // LSB для тока
    float _power_lsb = 0.0;    // LSB для мощности
    uint16_t _cal_value = 0;   // Калибровочное значение


    // Проверка присутствия
    bool testConnection(void) {
        return I2C_Check();
    }


    // Процедура расчёта калибровочного значения и инициализации
    void calibrate(void) {
        I2C_Write(INA226_CFG_REG_ADDR, 0x8000);  // Принудительный сброс

        _current_lsb = _i_max / 32768.0f;                          // расчёт LSB для тока (см. доку INA219)
        _power_lsb = _current_lsb * 25.0f;                         // расчёт LSB для мощности (см. доку INA219)
        _cal_value = (uint16_t)(0.00512f / (_current_lsb * _r_shunt));  // расчёт калибровочного значения (см. доку INA219)

        setCalibration(_cal_value);  // Записываем стандартное калибровочное значение
    }


	uint8_t I2C_Scan(void) {
		uint8_t result_address;
		for (uint8_t i=0;i<=127;i++) {
		TWCR=(1<<TWINT)|(1<<TWSTA)|(1<<TWEN); //send start condition
		while (!(TWCR&(1<<TWINT))); //wait for TWINT flag (Start cond has been tranmitted)

		///////////////////////address + W
		TWDR=i<<1; //W/R bit is 0 to whrite
		TWCR=(1<<TWINT)|(1<<TWEN); //start of address transmission
		while (!(TWCR&(1<<TWINT)));
		if ((TWSR&0xF8)==I2C_MW_ST_MASK_SLAW_ACK) result_address=i;
		TWCR=(1<<TWINT)|(1<<TWEN)|(1<<TWSTO);
		if (result_address!=0) break;
		}
		return result_address;
	}
	
	uint8_t I2C_Errors(void) {
		uint8_t errors_flags;
		errors_flags|=i2c_flag.start_error;
		errors_flags|=i2c_flag.slaw_no_ack<<1;
		errors_flags|=i2c_flag.data_w_no_ack<<2;
		errors_flags|=i2c_flag.slar_no_ack<<3;
		errors_flags|=i2c_flag.data_r_no_ack<<4;
		i2c_flag.start_error=0;
		i2c_flag.slaw_no_ack=0;
		i2c_flag.data_w_no_ack=0;
		i2c_flag.slar_no_ack=0;
		i2c_flag.data_r_no_ack=0;
		return errors_flags;
	}

	bool I2C_Check(void) {
		bool result_flag;
		TWCR=(1<<TWINT)|(1<<TWSTA)|(1<<TWEN); //send start condition
		while (!(TWCR&(1<<TWINT))); //wait for TWINT flag (Start cond has been tranmitted)

		///////////////////////address + W
		TWDR=INA226_I2C_ADDRESS<<1; //W/R bit is 0 to whrite
		TWCR=(1<<TWINT)|(1<<TWEN); //start of address transmission
		while (!(TWCR&(1<<TWINT))); 
		if ((TWSR&0xF8)==I2C_MW_ST_MASK_SLAW_ACK) {
			result_flag=1;
		}
		TWCR=(1<<TWINT)|(1<<TWEN)|(1<<TWSTO);
		return result_flag;
	}

//Private
//////////////////////////////////////////////////////////////////////////////
	void I2C_Init() {
		I2C_SCL_1(); //pullup
		I2C_SDA_1(); //pullup
		TWSR&=~(1<<TWPS0)|(1<<TWPS1); //Prescaler x1 (30 418 - 889 000) Hz
		TWBR=I2C_TWBR_VALUE;//I2C freq
		}
	
	void I2C_Write(uint8_t reg,uint16_t data) {
		uint8_t high_byte=data>>8;
		uint8_t low_byte=data;
		///////////////////////start
		TWCR=(1<<TWINT)|(1<<TWSTA)|(1<<TWEN); //send start condition
		while (!(TWCR&(1<<TWINT))); //wait for TWINT flag (Start cond has been tranmitted)
		if ((TWSR&0xF8)!=I2C_MRW_ST_MASK_START_OK) {
			i2c_flag.start_error=1;
		}
		///////////////////////address + W
		TWDR=INA226_I2C_ADDRESS<<1; //W/R bit is 0 to whrite
		TWCR=(1<<TWINT)|(1<<TWEN); //start of address transmission
		while (!(TWCR&(1<<TWINT))); 
		if ((TWSR&0xF8)!=I2C_MW_ST_MASK_SLAW_ACK) {
			i2c_flag.slaw_no_ack=1;
		}
		///////////////////////1st byte
		TWDR=reg; //register load to data register
		TWCR=(1<<TWINT)|(1<<TWEN); //data transmit start
		while (!(TWCR&(1<<TWINT))); 
		if ((TWSR&0xF8)!=I2C_MW_ST_MASK_DATA_ACK) {
			i2c_flag.data_w_no_ack=1;
		}
		//////////////////////2nd byte
		TWDR=high_byte; //data load to data register
		TWCR=(1<<TWINT)|(1<<TWEN); //data transmit start
		while (!(TWCR&(1<<TWINT))); 
		if ((TWSR&0xF8)!=I2C_MW_ST_MASK_DATA_ACK) {
			i2c_flag.data_w_no_ack=1;
		}
		//////////////////////3rd byte
		TWDR=low_byte; //data load to data register
		TWCR=(1<<TWINT)|(1<<TWEN); //data transmit start
		while (!(TWCR&(1<<TWINT))); 
		if ((TWSR&0xF8)!=I2C_MW_ST_MASK_DATA_ACK) {
			i2c_flag.data_w_no_ack=1;
		}
		//////////////////////stop
		TWCR=(1<<TWINT)|(1<<TWEN)|(1<<TWSTO);
	}
	
	uint16_t I2C_Read(uint8_t reg) {
		uint8_t low_byte,high_byte;
		///////////////////////start
		TWCR=(1<<TWINT)|(1<<TWSTA)|(1<<TWEN); //send start condition
		while (!(TWCR&(1<<TWINT))); //wait for TWINT flag (Start cond has been tranmitted)
		if ((TWSR&0xF8)!=I2C_MRW_ST_MASK_START_OK) {
			i2c_flag.start_error=1;
		}
		///////////////////////address + W
		TWDR=INA226_I2C_ADDRESS<<1; //W/R bit is 0 to whrite
		TWCR=(1<<TWINT)|(1<<TWEN); //start of address transmission
		while (!(TWCR&(1<<TWINT))); 
		if ((TWSR&0xF8)!=I2C_MW_ST_MASK_SLAW_ACK) {
			i2c_flag.slaw_no_ack=1;
		}
		///////////////////////1st byte
		TWDR=reg; //register load to data register
		TWCR=(1<<TWINT)|(1<<TWEN); //data transmit start
		while (!(TWCR&(1<<TWINT))); 
		if ((TWSR&0xF8)!=I2C_MW_ST_MASK_DATA_ACK) {
			i2c_flag.data_w_no_ack=1;
		}
		//////////////////////stop
		TWCR=(1<<TWINT)|(1<<TWEN)|(1<<TWSTO);

		DelayNOP(); //otherwise you will receive I2C start error

		 ///////////////////////start
		TWCR=(1<<TWINT)|(1<<TWSTA)|(1<<TWEN); //send start condition
		while (!(TWCR&(1<<TWINT))); //wait for TWINT flag (Start cond has been tranmitted)
		if ((TWSR&0xF8)!=I2C_MRW_ST_MASK_START_OK) {
			i2c_flag.start_error=1;
		} 
		///////////////////////address + R
		TWDR=(INA226_I2C_ADDRESS<<1)|1; //W/R bit is 1 to read
		TWCR=(1<<TWINT)|(1<<TWEN); //start of address transmission
		while (!(TWCR&(1<<TWINT))); 
		if ((TWSR&0xF8)!=I2C_MR_ST_MASK_SLAR_ACK) {
			i2c_flag.slaw_no_ack=1;
		}

		//////////////////////1st byte data
		TWCR=(1<<TWEN)|(1<<TWINT)|(1<<TWEA);
		while (!(TWCR&(1<<TWINT)));
		if ((TWSR&0xF8)!=I2C_MR_ST_MASK_DATA_ACK) { //data reception flag
			i2c_flag.data_r_no_ack=1;
		}
		high_byte=TWDR;
		//////////////////////2nd byte data
		TWCR=(1<<TWEN)|(1<<TWINT)|(1<<TWEA);;
		while (!(TWCR&(1<<TWINT)));
		if ((TWSR&0xF8)!=I2C_MR_ST_MASK_DATA_ACK) { //data reception flag
			i2c_flag.data_r_no_ack=1;
		}
		low_byte=TWDR;
		//////////////////////stop
		TWCR=(1<<TWINT)|(1<<TWEN)|(1<<TWSTO);
		return low_byte|(high_byte<<8);
	}

	void DelayNOP(void){
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
		asm volatile( "nop\n\t" ::);
	}
////////////////////////////////////////////////////////////////////////////////
};
#endif
