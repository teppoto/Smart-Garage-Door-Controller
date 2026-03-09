#include "EEPROM.h"

#include <cstring>
#include <pico/types.h>
#include <hardware/i2c.h>

#include "hardware/gpio.h"

EEPROM::EEPROM(uint port_nr, uint8_t default_address, uint sda_pin, uint scl_pin, uint speed) : DEFAULT_ADDRESS(default_address) {
    if (port_nr == 0) {
        i2c = i2c0;
    }
    else {
        i2c = i2c1;
    }

    i2c_init(i2c, speed); // speed = baudrate
    gpio_set_function(scl_pin, GPIO_FUNC_I2C);
    gpio_set_function(sda_pin, GPIO_FUNC_I2C);
    gpio_pull_up(scl_pin);
    gpio_pull_up(sda_pin);
}

bool EEPROM::i2c_write(uint16_t mem_address, uint8_t *data) const {
    size_t bytes = 1;

    uint8_t status[bytes+2];
    status[0] = mem_address >> 8;
    status[1] = mem_address & 0xFF;

    memcpy(status+2, data, bytes);
    bool value = i2c_write_blocking(i2c, DEFAULT_ADDRESS, status, bytes+2, false);
    sleep_ms(MAX_CYCLE);
    return value;
}

bool EEPROM::i2c_read(uint16_t mem_address, uint8_t *data) const {
    size_t bytes = 1;
    int addr_len = 2;
    uint8_t status[bytes+2];
    status[0] = mem_address >> 8;
    status[1] = mem_address & 0xFF;

    i2c_write_blocking(i2c, DEFAULT_ADDRESS, status, addr_len, true);
    bool value = i2c_read_blocking(i2c, DEFAULT_ADDRESS, data, bytes, false);
    return value;
}
