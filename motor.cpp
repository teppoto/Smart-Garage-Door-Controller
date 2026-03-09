#include "motor.h"
#include <iostream>
#include "encoder.h"
#include "header.h"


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

/*void Motor::closeTo(int encoderSteps) {
    encoder.getCount();
    int traveled = 0;
    while (traveled < encoderSteps) {
        stepClose();
        traveled += encoder.getCount();
    }
    stop();
}

void Motor::openTo(int encoderSteps) {
    encoder.getCount();
    int traveled = 0;
    while (traveled < encoderSteps) {
        stepOpen();
        traveled += encoder.getCount();
    }
    stop();
}*/



void Motor::stop() {
    gpio_put(IN1, false);
    gpio_put(IN2, false);
    gpio_put(IN3, false);
    gpio_put(IN4, false);
}

int Motor::open() {
    // open until limit switch
    int steps = 0;
    while (gpio_get(UPPER_LIMIT_SW) != 0) {
        stepOpen();
    }
    steps += encoder.getCount();
    stop();
    return steps;
}

int Motor::close() {
    int steps = 0;
    while (gpio_get(LOWER_LIMIT_SW) != 0) {
        stepClose();
    }
    steps += encoder.getCount();
    stop();
    return steps;

}

int Motor::calib() {
    int steps = 0;
    open();
    steps = close();
    return steps;
}


void Motor::openOnce(int maxSteps) {
    if (currentSteps >= maxSteps || gpio_get(UPPER_LIMIT_SW) == 0) {
        stop();
        return;
    }
    stepOpen();
    currentSteps += encoder.getCount();
}

void Motor::closeOnce(int maxSteps) {
    if (currentSteps <= 0 || gpio_get(LOWER_LIMIT_SW) == 0) {
        stop();
        return;
    }
    stepClose();
    currentSteps -= encoder.getCount();
}






