//
// Created by teppo on 26.2.2026.
//

#include "Button.h"

Button::Button(int sw_pin) :
sw(sw_pin, true, true, true)
{
}

//checks if the switch/button is pressed/toggles it
bool Button::toggle_check()
{
    bool sw_state = sw.read();
    bool old_prev_state = sw_prev_state;
    sw_prev_state = sw_state;
    if (sw_state && !old_prev_state)
    {
        sleep_ms(10);
        return true;
    }
    else
    {
        return false;
    }
}
