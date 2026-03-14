//
// Created by teppo on 28.2.2026.
//

#include "ConcreteDoorStates.h"

//Waiting state
void Waiting::enter(Door* door)
{
    door->toggleLed1(true);
    door->toggleLed3(true);
}

void Waiting::startCalibration(Door* door)
{
    door->setState(Calibration::getInstance());
}

DoorState& Waiting::getInstance()
{
    static Waiting singleton;
    return singleton;
}

void Waiting::exit(Door* door)
{
    door->toggleLed1(false);
    door->toggleLed3(false);
}

void Waiting::toggle(Door* door)
{

}

//Calibration state
void Calibration::enter(Door* door) //Upon entering Calibration state, door is calibrated
{
    uint8_t state_value = 1;

    door->toggleLed3(true);
    door->i2c_write(0x00, &state_value);
    int result = door->calibrate();
    state_value = 0;
    door->i2c_write(0x00, &state_value);
    std::cout << "calib res: " << result << std::endl;
    door->setSteps(result);
    //door->resetSteps();
    door->setState(Operation::getInstance());
}

DoorState& Calibration::getInstance()
{
    static Calibration singleton;
    return singleton;
}

void Calibration::exit(Door* door)
{
    uint8_t state_value = 0;
    door->i2c_write(0x00, &state_value);
    door->toggleLed3(false);
}

void Calibration::startCalibration(Door* door)
{

}

void Calibration::toggle(Door* door)
{

}

//Operation state
void Operation::enter(Door* door)
{
    door->toggleLed2(true);
    door->setCalibration(true);
}

void Operation::toggle(Door* door) //has the functionality to close, open and stop the door
{
    if (door->getPosition() == DoorPosition::Closed)
    {
        //door->setLastStepTime(time_us_64());
        encoder.resetTime();
        door->setPosition(DoorPosition::Opening);
    }
    else if (door->getPosition() == DoorPosition::Open)
    {
        //door->setLastStepTime(time_us_64());
        encoder.resetTime();
        door->setPosition(DoorPosition::Closing);
    }
    else if (door->getPosition() == DoorPosition::Opening || door->getPosition() == DoorPosition::Closing)
    {
        door->setPrevPosition(door->getPosition());
        door->setPosition(DoorPosition::Stopped);
    }
    else if (door->getPosition() == DoorPosition::Stopped)
    {
        encoder.resetTime();
        if (door->getPrevPosition() == DoorPosition::Opening)
        {
            door->setPosition(DoorPosition::Closing);
        }
        else if (door->getPrevPosition() == DoorPosition::Closing)
        {
            door->setPosition(DoorPosition::Opening);
        }
    }
}

DoorState& Operation::getInstance()
{
    static Operation singleton;
    return singleton;
}

void Operation::exit(Door* door)
{
    door->toggleLed2(false);
}

void Operation::startCalibration(Door* door)
{

}

//Error state
void Error::enter(Door* door)
{
    door->setCalibration(false);
    door->setError(true);
    uint8_t state_value = 1;
    door->i2c_write(0x00, &state_value);
    door->stopDoor();
    door->setPosition(DoorPosition::Stopped);
}

void Error::startCalibration(Door* door)
{
    door->setState(Calibration::getInstance());
}

DoorState& Error::getInstance()
{
    static Error singleton;
    return singleton;
}

void Error::exit(Door* door)
{
    door->setError(false);
    door->toggleLed3(false);
    door->toggleLed1(false);
}

void Error::toggle(Door* door)
{

}
