//
// Created by olive on 2/23/2026.
//

#include "motor.h"
#include "header.h"
#include "hardware/gpio.h"
#include "pico/time.h"
Motor::Motor() = default;

void Motor::turn() const {
    gpio_put(IN1, step[phase][0]);
    gpio_put(IN2, step[phase][1]);
    gpio_put(IN3, step[phase][2]);
    gpio_put(IN4, step[phase][3]);
    sleep_ms(MOTOR_SPEED);
}
void Motor::init() {
    gpio_init(IN1);
    gpio_init(IN2);
    gpio_init(IN3);
    gpio_init(IN4);

    gpio_set_dir(IN1, GPIO_OUT);
    gpio_set_dir(IN2, GPIO_OUT);
    gpio_set_dir(IN3, GPIO_OUT);
    gpio_set_dir(IN4, GPIO_OUT);
}

void Motor::stepClose() {
    if (phase == 0) phase = 7;
    else phase--;
    turn();
}

void Motor::stepOpen() {
    if (phase == 7) phase = 0;
    else phase++;
    turn();
}

// funcs to work like motor.open(); so no need to loop in main TODO

void Motor::stop() {
    gpio_put(IN1, false);
    gpio_put(IN2, false);
    gpio_put(IN3, false);
    gpio_put(IN4, false);
}


