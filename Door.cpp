//
// Created by teppo on 28.2.2026.
//
#include "Door.h"
#include "ConcreteDoorStates.h"
#include "header.h"

Door::Door() : EEPROM(0, 0x50, 16, 17, 100000), led1(LED1), led2(LED2), led3(LED3) {
    motor.init();
    encoder.init();
    gpio_init(UPPER_LIMIT_SW);
    gpio_pull_up(UPPER_LIMIT_SW);
    gpio_init(LOWER_LIMIT_SW);
    gpio_pull_up(LOWER_LIMIT_SW);

    uint8_t value = 0;
    std::cout << "Started!!\n";

    i2c_read(0x00, &value);
    if (value == 1) {
        position = DoorPosition::Closed;
        previousPosition = DoorPosition::Closed;
        currentState = &Calibration::getInstance();
        currentState->enter(this);
    }
    else {
        i2c_read(0x01, &value);
        if (value == 1) {
            i2c_read(0x02, &value);
            position = static_cast<DoorPosition>(value);
            i2c_read(0x03, &value);
            previousPosition = static_cast<DoorPosition>(value);
            currentState = &Operation::getInstance();
            currentState->enter(this);
        }
        else {
            position = DoorPosition::Closed;
            previousPosition = DoorPosition::Closed;
            currentState = &Waiting::getInstance();
            currentState->enter(this);
        }
    }

}

void Door::setState(DoorState& newState)
{
    currentState->exit(this);
    currentState = &newState;
    currentState->enter(this);
}

void Door::toggle()
{
    currentState->toggle(this);
}

void Door::startCalibration()
{
    currentState->startCalibration(this);
}
