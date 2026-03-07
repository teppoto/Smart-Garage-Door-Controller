//
// Created by teppo on 26.2.2026.
//

#ifndef GARAGE_DOOR_BUTTON_H
#define GARAGE_DOOR_BUTTON_H
#include "GPIOPin.h"
#define SW0 9
#define SW1 8
#define SW2 7


class Button
{
public:
    Button(int sw_pin);
    bool toggle_check();
private:
    GPIOPin sw;
    bool sw_prev_state = false;
};


#endif //GARAGE_DOOR_BUTTON_H