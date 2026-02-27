//
// Created by teppo on 29.1.2026.
//

#include "GPIOPin.h"

uint32_t GPIOPin::pins_in_use = 0;

GPIOPin::GPIOPin(int pin, bool input, bool pullup, bool invert)
{
    this->pin = pin;
    this->input = input;

    gpio_init(pin);

    if (pullup)
    {
        gpio_pull_up(pin);
    }

    if (input)
    {
        gpio_set_dir(pin, GPIO_IN);
        if (invert)
        {
            gpio_set_inover(pin, GPIO_OVERRIDE_INVERT);
        }
    } else
    {
        gpio_set_dir(pin, GPIO_OUT);
        if (invert)
        {
            gpio_set_outover(pin, GPIO_OVERRIDE_INVERT);
        }
    }

    if (pins_in_use & (1u << pin))
    {
        dormant = true;
    }
    else
    {
        dormant = false;
        pins_in_use |= 1u << pin;
    }
}

GPIOPin::~GPIOPin()
{
    if (!dormant)
    {
        pins_in_use &= ~(1u << pin);
    }
}

bool GPIOPin::read()
{
    if (!dormant)
    {
        return gpio_get(pin);
    }
    else
    {
        return false;
    }
}

void GPIOPin::write(bool value)
{
    if (!input)
    {
        gpio_put(pin, value);
    }
    else
    {
    }

}

GPIOPin::operator bool()
{
    if (!dormant)
    {
        return true;
    }
    else
    {
        return false;
    }
}
