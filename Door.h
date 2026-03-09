//
// Created by teppo on 28.2.2026.
//

#ifndef GARAGE_DOOR_DOOR_H
#define GARAGE_DOOR_DOOR_H
#include "DoorState.h"
#include "encoder.h"
#include "Led.h"
#include "motor.h"
#include "EEPROM/EEPROM.h"

enum class DoorPosition
{
    Open,
    Closed,
    Stopped,
    Opening,
    Closing
};

class DoorState;

class Door: public EEPROM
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
    void setError(bool error) {isError = error; }
    bool getError() {return isError; }

    DoorPosition getPosition() const {return position; }
    DoorPosition getPrevPosition() const {return previousPosition; }
    void setPosition(const DoorPosition newPosition) {
        uint8_t status_value = static_cast<int>(newPosition);
        std::cout << "W data: " << status_value << std::endl;
        i2c_write(0x02, &status_value);
        position = newPosition;
    }
    void setPrevPosition(const DoorPosition newPrevPosition) {
        auto status_value = static_cast<uint8_t>(newPrevPosition);
        i2c_write(0x03, &status_value);
        previousPosition = newPrevPosition;
    }

    void toggleLed1(bool value) {led1.toggle(value); }
    void toggleLed2(bool value) {led2.toggle(value); }
    void toggleLed3(bool value) {led3.toggle(value); }
    void blinkLed3() {led3.blink(); }
    void blinkLed1() {led1.blink(); }

    void setLastStepTime(int newTime) {lastStepTime = newTime; }
    int getLastStepTime() {return lastStepTime; }
    /*int getEncoderCount() {return encoder.getCount(); }
    int getLastEncoderCount() {return lastEncoderCount; }
    void setLastEncoderCount(int count) {lastEncoderCount = count; }
    int getTotalEncoderCount() {return totalEncoderCount; }
    void setTotalEncoderCount(int totalcount, int count) {totalEncoderCount = totalcount+count; }
    void resetTotalEncoderCount() {totalEncoderCount = 0; }*/

private:
    DoorState* currentState;
    Led led1;
    Led led2;
    Led led3;
    Motor motor;
    //Encoder encoder;
    DoorPosition position;
    DoorPosition previousPosition;
    int steps;
    bool isCalibrated = false;
    bool isError = false;
    //int lastEncoderCount = 0;
    //int totalEncoderCount = 0;
    uint64_t lastStepTime = 0; //jos tarvitsee aikaa tietää closing/opening vaiheissa
};


#endif //GARAGE_DOOR_DOOR_H