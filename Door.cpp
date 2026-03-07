//
// Created by teppo on 28.2.2026.
//
#include "Door.h"
#include "ConcreteDoorStates.h"
#include "header.h"

Door::Door() : led1(LED1), led2(LED2), led3(LED3)
{
    motor.init();
    encoder.init();
    gpio_init(UPPER_LIMIT_SW);
    gpio_pull_up(UPPER_LIMIT_SW);
    gpio_init(LOWER_LIMIT_SW);
    gpio_pull_up(LOWER_LIMIT_SW);

    position = DoorPosition::Closed;
    previousPosition = DoorPosition::Closed;
    currentState = &Waiting::getInstance();
    currentState->enter(this);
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
