//
// Created by teppo on 26.2.2026.
//

#include "Pair.h"

Pair::Pair(int first_sw_pin, int second_sw_pin)
    :
sw0(first_sw_pin, true, true, true),
sw2(second_sw_pin, true, true, true)
{
}

//checks if two switches/buttons are pressed at the same time, return true if they are and false if not
bool Pair::check()
{
    if (sw0.read() && sw2.read())
    {
        return true;
    }
    else
    {
        return false;
    }
}
