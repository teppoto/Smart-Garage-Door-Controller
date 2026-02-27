//
// Created by teppo on 26.2.2026.
//

#ifndef GARAGE_DOOR_PAIR_H
#define GARAGE_DOOR_PAIR_H
#include "GPIOPin.h"


class Pair
{
public:
    Pair(int first_sw_pin, int second_sw_pin);
    void logic();

private:
    GPIOPin sw0;
    GPIOPin sw2;
};


#endif //GARAGE_DOOR_PAIR_H