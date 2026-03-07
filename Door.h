//
// Created by teppo on 28.2.2026.
//

#ifndef GARAGE_DOOR_DOOR_H
#define GARAGE_DOOR_DOOR_H
#include "DoorState.h"
#include "encoder.h"
#include "Led.h"
#include "motor.h"

enum class DoorPosition
{
    Open,
    Closed,
    Stopped,
    Opening,
    Closing
};

class DoorState;

class Door
{
public:
    Door();
    DoorState* getCurrentState() const { return currentState; }
    void toggle();
    void setState(DoorState& newState);
    void startCalibration();

    int calibrate() {return motor.calib(); }
    //int closeDoor() {return motor.close(); }
    //int openDoor() {return motor.open(); }
    void stepOpen() {motor.stepOpen(); }
    void stepClose() {motor.stepClose(); }
    void stopDoor() {motor.stop(); }

    int getSteps() const {return steps; } //jos tarvii johonkin steps
    void setSteps(const int newSteps) {steps = newSteps; } //jos pitää asettaa steps
    void setCalibration(bool success) {isCalibrated = success; }

    DoorPosition getPosition() const {return position; }
    DoorPosition getPrevPosition() const {return previousPosition; }
    void setPosition(const DoorPosition newPosition) {position = newPosition; }
    void setPrevPosition(const DoorPosition newPrevPosition) {previousPosition = newPrevPosition; }

    void toggleLed1(bool value) {led1.toggle(value); }
    void toggleLed2(bool value) {led2.toggle(value); }
    void toggleLed3(bool value) {led3.toggle(value); }
    void blinkLed3() {led3.blink(); }

private:
    DoorState* currentState;
    Led led1;//lediä pitää ehkä muokata niin että antaa metodille pin ja bool
    Led led2;
    Led led3;
    Motor motor;
    Encoder encoder;
    DoorPosition position; //pitää lisätä getDoorPosition tyylinen funktio ja enum jne.
    DoorPosition previousPosition;
    int steps;
    bool isCalibrated = false;

    //myös joku calibration state muuttuja tai askelten tallennus

};


#endif //GARAGE_DOOR_DOOR_H