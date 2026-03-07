//
// Created by teppo on 28.2.2026.
//

#ifndef GARAGE_DOOR_DOORSTATE_H
#define GARAGE_DOOR_DOORSTATE_H

class Door;

class DoorState
{
public:
    virtual void enter(Door* door) = 0; //decides what is done when entering a state
    virtual void toggle(Door* door) = 0; //decides what is done during a state
    virtual void exit(Door* door) = 0; //decides what is done when exiting a state
    virtual void startCalibration(Door* door) = 0; //not sure if needed here
    virtual ~DoorState() {}
};


#endif //GARAGE_DOOR_DOORSTATE_H