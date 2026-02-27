//
// Created by teppo on 26.2.2026.
//

#include "Button.h"

Button::Button(int sw_pin) :
sw(sw_pin, true, true, true)
{
}

//checks if the switch/button is pressed/toggles it
void Button::toggle_check()
{
    bool sw_state = sw.read();

}
