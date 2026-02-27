#include "motor.h"
#include <iostream>
#include "functions.h"
#include "header.h"
#include "hardware/gpio.h"
#include "pico/stdio.h"


int main() {
    init();
    stdio_init_all();
    gpio_set_irq_enabled_with_callback(CLK, GPIO_IRQ_EDGE_FALL, true, &encoderHandler);
    Motor motor;
    motor.init();
    queue_init(&events, sizeof(uint), 10);
    int steps = 0;

    while (true) {
        for (int i = 0; i < 20; i++) {
            motor.stepOpen();
            steps += removeEvent();
            std::cout << steps << std::endl;
        }
    }
}

