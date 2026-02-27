#include "header.h"
#include "functions.h"
    void init() {

    // ROTARY INIT
    gpio_init(CLK);
    gpio_init(SB);
    gpio_set_dir(CLK, GPIO_IN);
    gpio_set_dir(SB, GPIO_IN);
}

void encoderHandler(uint gpio, uint32_t event) {
    uint data = gpio_get(SB);
    queue_try_add(&events, &data);
}

int removeEvent() {
        int value_queue = 1;
        int rotary_count = 0;
        while (queue_try_remove(&events, &value_queue)) {
            rotary_count++;
    }
        return rotary_count;
}
