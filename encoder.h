#ifndef GARAGE_DOOR_ENCODER_H
#define GARAGE_DOOR_ENCODER_H
#include "pico/util/queue.h"
#include "hardware/gpio.h"
inline volatile absolute_time_t last_data;
class Encoder {
private:
    queue_t events;
    absolute_time_t last_pulse;
public:
    void init();
    void irqHandler();
    int getCount();
    absolute_time_t getTime() {return last_pulse;}
    void resetTime() {last_pulse = make_timeout_time_ms(2000);}
};

extern Encoder encoder;
void encoderHandler(uint gpio, uint32_t event);

#endif //GARAGE_DOOR_ENCODER_H