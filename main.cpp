#include "motor.h"
#include <iostream>

#include "encoder.h"
#include "functions.h"
#include "header.h"
#include "hardware/gpio.h"
#include "pico/stdio.h"


int main() {
    stdio_init_all();
    init_hw(); //init motor, encoder, limit switch
    gpio_set_irq_enabled_with_callback(CLK, GPIO_IRQ_EDGE_FALL, true, &encoderHandler);

    //int steps = motor.calib();
    //std::cout << steps << std::endl;
    motor.closeTo(65);
}