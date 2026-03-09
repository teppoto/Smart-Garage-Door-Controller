#include "encoder.h"

#include <iostream>

#include "header.h"


Encoder encoder;
int Encoder::getCount() {
    int value_queue;int rotary_count = 0;
    while (queue_try_remove(&events, &value_queue)) {
        rotary_count++;
    }
    return rotary_count;
}

void Encoder::irqHandler() {
    uint data = gpio_get(SB);
    last_pulse = make_timeout_time_ms(2000);
    queue_try_add(&events, &data);
}

void Encoder::init() {
    // ROTARY INIT
    gpio_init(CLK);
    gpio_init(SB);
    gpio_set_dir(CLK, GPIO_IN);
    gpio_set_dir(SB, GPIO_IN);
    queue_init(&events, sizeof(uint), 128);
    gpio_set_irq_enabled_with_callback(CLK, GPIO_IRQ_EDGE_FALL, true, &encoderHandler);
}

void encoderHandler(uint gpio, uint32_t event) {
    encoder.irqHandler();
}