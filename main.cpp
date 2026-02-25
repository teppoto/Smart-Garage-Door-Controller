//
// Created by olive on 2/25/2026.
//
#include "motor.h"


int main() {
    Motor motor;
    motor.init();
    while (true) {
        motor.stepForward();
        motor.stop();
    }
}