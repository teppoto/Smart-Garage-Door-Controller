//
// Created by teppo on 28.2.2026.
//

#ifndef GARAGE_DOOR_DOOR_H
#define GARAGE_DOOR_DOOR_H
#include "DoorState.h"

class DoorState;

class Door
{
public:
    Door();
    inline DoorState* getCurrentState() const { return currentState; }
    void toggle();
    void setState(DoorState& newState);
    void startCalibration() { currentState->startCalibration(this); }

private:
    DoorState* currentState;

};


#endif //GARAGE_DOOR_DOOR_H