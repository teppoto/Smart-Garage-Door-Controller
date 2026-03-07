//
// Created by teppo on 28.2.2026.
//

#ifndef GARAGE_DOOR_CONCRETEDOORSTATES_H
#define GARAGE_DOOR_CONCRETEDOORSTATES_H
#include "DoorState.h"
#include "Door.h"

class Waiting : public DoorState
{
public:
    void enter(Door* door) override;
    void toggle(Door* door) override;
    void exit(Door* door) override;
    void startCalibration(Door* door) override;
    static DoorState& getInstance();

private:

};

class Calibration : public DoorState
{
public:
    void enter(Door* door) override;
    void toggle(Door* door) override;
    void exit(Door* door) override;
    void startCalibration(Door* door) override;
    static DoorState& getInstance();
private:


};

class Operation : public DoorState
{
public:
    void enter(Door* door) override;
    void toggle(Door* door) override;
    void exit(Door* door) override;
    void startCalibration(Door* door) override;
    static DoorState& getInstance();
private:

};

class Error : public DoorState
{
public:
    void enter(Door* door) override;
    void toggle(Door* door) override;
    void exit(Door* door) override;
    void startCalibration(Door* door) override;
    static DoorState& getInstance();
private:

};

#endif //GARAGE_DOOR_CONCRETEDOORSTATES_H