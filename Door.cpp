//
// Created by teppo on 28.2.2026.
//
#include "Door.h"
#include "ConcreteDoorStates.h"

Door::Door()
{
    currentState = &Waiting::getInstance();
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
