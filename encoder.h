#ifndef GARAGE_DOOR_ENCODER_H
#define GARAGE_DOOR_ENCODER_H
#include "pico/util/queue.h"
#include "hardware/gpio.h"

class Encoder {
private:
    queue_t events;
public:
    void init();
    void irqHandler();
    int getCount();
};

extern Encoder encoder;
void encoderHandler(uint gpio, uint32_t event);

#endif //GARAGE_DOOR_ENCODER_H