//
// Created by olive on 2/23/2026.
//

#ifndef CPP_PROJECT_MOTOR_H
#define CPP_PROJECT_MOTOR_H


class Motor {
private:
    int phase = 0;
    int step[8][4] = {
        {1, 0, 0, 0},
        {1, 1, 0, 0},
        {0, 1, 0, 0},
        {0, 1, 1, 0},
        {0, 0, 1, 0},
        {0, 0, 1, 1},
        {0, 0, 0, 1},
        {1, 0, 0, 1}
    };

public:
    Motor();
    void init();
    void stepForward();
    void stepBackward();
    void stop();
    void turn() const;
};



#endif //CPP_PROJECT_MOTOR_H