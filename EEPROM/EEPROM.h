#ifndef CPP_PROJECT_EEPROM_H
#define CPP_PROJECT_EEPROM_H

#include <cstdint>
#include "hardware/i2c.h"
#include "pico/types.h"

class EEPROM {
public:
	explicit EEPROM(uint port_nr, uint8_t default_address, uint sda_pin, uint scl_pin, uint speed);
	~EEPROM();
	bool i2c_write(uint16_t mem_address, uint8_t *data) const;
	bool i2c_read(uint16_t mem_address, uint8_t *data) const;
private:
	i2c_inst *i2c;
	const uint16_t DEFAULT_ADDRESS; //EEPROM device address
	const int MAX_CYCLE = 10; //ms
};


#endif //CPP_PROJECT_EEPROM_H