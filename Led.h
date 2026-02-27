//
// Created by teppo on 26.2.2026.
//

#ifndef GARAGE_DOOR_LED_H
#define GARAGE_DOOR_LED_H
#include "GPIOPin.h"
#define LED3 22
#define LED2 21
#define LED1 20

class Led
{
public:
    Led(int led_pin);
    bool toggle(bool value);
    void blink();
private:
    GPIOPin led;
};


#endif //GARAGE_DOOR_LED_H