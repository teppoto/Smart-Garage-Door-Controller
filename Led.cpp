//
// Created by teppo on 26.2.2026.
//

#include "Led.h"

Led::Led(int led_pin) :
led(led_pin, false, false, false)
{
}


void Led::toggle(bool value)
{
    led.write(value);
}

void Led::blink()
{
    if (time_us_64() - lastBlink >= 500000)
    {
        ledState = !ledState;
        led.write(ledState);
        lastBlink = time_us_64();
    }
}