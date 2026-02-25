//
// Created by olive on 2/25/2026.
//
#include "motor.h"


int main() {
    Motor motor;
    motor.init();
    while (true) {
        motor.stepOpen(); // when the motor itself is at the top and encoder down
        motor.stepClose();
        motor.stop();
    }
}