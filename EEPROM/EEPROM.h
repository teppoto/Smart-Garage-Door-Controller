#ifndef CPP_PROJECT_EEPROM_H
#define CPP_PROJECT_EEPROM_H

#include <cstdint>
#include <string>

#include "hardware/i2c.h"
#include "pico/types.h"

class EEPROM {
	explicit EEPROM(uint port_nr, uint8_t default_address, uint sda_pin, uint scl_pin, uint speed);
private:
	i2c_inst *i2c;
	const uint16_t DEFAULT_ADDRESS; //EEPROM device address
	const int MAX_CYCLE = 10; //ms
public:
	bool write(uint16_t mem_address, uint8_t *data, std::size_t bytes) const;
	bool read(uint16_t mem_address, uint8_t *data, std::size_t bytes) const;
};


#endif //CPP_PROJECT_EEPROM_H