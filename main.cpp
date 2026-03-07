//
// Created by olive on 2/25/2026.
//
#include "motor.h"
#include "Led.h"
#include "Pair.h"
#include <iostream>

#include "Button.h"
#include "Door.h"
#include "encoder.h"
#include "functions.h"
#include "header.h"
#include "hardware/gpio.h"
#include "pico/stdio.h"


int main()
{
    //Motor motor;
    //motor.init();
    Pair pair(SW0, SW2);
    Door door;
    Button sw1(SW1);
    stdio_init_all();

    while (true)
    {
        if (pair.check())
        {
            door.startCalibration();
        }
        if (sw1.toggle_check())
        {
            door.toggle();
        }
        if (door.getPosition() == DoorPosition::Closing)
        {
            if (gpio_get(LOWER_LIMIT_SW) == 1)
            {
                door.stepClose();
            }
            else
            {
                door.setPosition(DoorPosition::Closed);
                door.setPrevPosition(DoorPosition::Closing);
            }
        }
        else if (door.getPosition() == DoorPosition::Opening)
        {
            if (gpio_get(UPPER_LIMIT_SW) == 1)
            {
                door.stepOpen();
            }
            else
            {
                door.setPosition(DoorPosition::Open);
                door.setPrevPosition(DoorPosition::Opening);
            }
        }
    }
    /*stdio_init_all();
    init_hw(); //init motor, encoder, limit switch
    gpio_set_irq_enabled_with_callback(CLK, GPIO_IRQ_EDGE_FALL, true, &encoderHandler);

    //int steps = motor.calib();
    //std::cout << steps << std::endl;
    motor.closeTo(65);*/
}