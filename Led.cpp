//
// Created by teppo on 26.2.2026.
//

#include "Led.h"

Led::Led(int led_pin) :
led(led_pin, false, false, false)
{
}


bool Led::toggle(bool value)
{
    led.write(value);
}

void Led::blink()
{
    led.write(true);
    sleep_ms(250);
    led.write(false);
    sleep_ms(250);
}
