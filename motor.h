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
    void stepOpen();
    void stepClose();
    int open();
    int close();
    void stop();
    void turn() const;
    int calib();
    void openTo(int encoderSteps);
    void closeTo(int encoderSteps);
};
extern Motor motor;

#endif //CPP_PROJECT_MOTOR_H