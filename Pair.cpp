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

void Pair::logic()
{
    if (sw0.read() && sw2.read())
    {
        //move to calibration
    }
    else
    {
        // do nothing
    }
}
