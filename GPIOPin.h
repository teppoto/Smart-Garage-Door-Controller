//
// Created by teppo on 29.1.2026.
//

#ifndef LAB5_GPIOPIN_H
#define LAB5_GPIOPIN_H
#include <cstdint>
#include <iostream>
#include "hardware/gpio.h"
#include <pico/time.h>
#include "pico/stdlib.h"
#define SW2 7
#define SW1 8
#define SW0 9
#define LED3 22
#define LED2 21
#define LED1 20

class GPIOPin
{
public:
    GPIOPin(int pin, bool input = true, bool pullup = true, bool invert = false);
    GPIOPin(const GPIOPin &) = delete;
    ~GPIOPin();
    bool read();
    void write(bool value);
    explicit operator bool();
private:
    int pin;
    bool input;
    static uint32_t pins_in_use;
    bool dormant;
};


#endif //LAB5_GPIOPIN_H