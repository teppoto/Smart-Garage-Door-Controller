//
// Created by teppo on 28.2.2026.
//

#include "ConcreteDoorStates.h"


//Waiting state
void Waiting::toggle(Door* door)
{
    door->setState(Calibration::getInstance());
}

DoorState& Waiting::getInstance()
{
    static Waiting singleton;
    return singleton;
}


//Calibration state
void Calibration::toggle(Door* door)
{
    door->setState(Operation::getInstance());
}

DoorState& Calibration::getInstance()
{
    static Calibration singleton;
    return singleton;
}



//Operation state
void Operation::toggle(Door* door)
{

}

DoorState& Operation::getInstance()
{
    static Operation singleton;
    return singleton;
}


//Error state
void Error::toggle(Door* door)
{

}
