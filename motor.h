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
    int currentSteps = 0;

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
    void resetSteps() {currentSteps = 0;}
    void openOnce(int maxSteps);
    void closeOnce(int maxSteps);
};

#endif //CPP_PROJECT_MOTOR_H