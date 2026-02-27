//
// Created by teppo on 26.2.2026.
//

#include "Button.h"

Button::Button(int sw_pin) :
sw(sw_pin, true, true, true)
{
}

//some sort of toggle