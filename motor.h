//
// Created by olive on 2/23/2026.
//

#ifndef CPP_PROJECT_MOTOR_H
#define CPP_PROJECT_MOTOR_H


class Motor {
private:
    int phase;
    const int step[8][4];
public:
    Motor();
    void init();
    void stepForward();
    void stepBackward();
    void turn();
};


#endif //CPP_PROJECT_MOTOR_H