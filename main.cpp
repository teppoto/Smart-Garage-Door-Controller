#include "Pair.h"
#include <iostream>

#include "Button.h"
#include "ConcreteDoorStates.h"
#include "Countdown.h"
#include "Door.h"
#include "encoder.h"
#include "header.h"

#include "hardware/gpio.h"
#include "pico/stdio.h"

#include <MQTTClient.h>
#include "IPStack.h"
#include "MQ.h"

/*void messageArrived(MQTT::MessageData &md) {
    MQTT::Message &message = md.message;

    printf("Message arrived: qos %d, retained %d, dup %d, packetid %d\n",
           message.qos, message.retained, message.dup, message.id);
    printf("Payload %s\n", (char *) message.payload);


}

void MGTT_connect(IPStack ipstack, MQTT::Client<IPStack, Countdown> client,  MQTTPacket_connectData *data);
void send_status(MQTT::Client<IPStack, Countdown> client, MQTTPacket_connectData data);
*/

int main() {
    stdio_init_all();
    encoder.init();
    Pair pair(SW0, SW2);
    Button sw1(SW1);
    Door door;


    int steps = 0;
    int last_steps = 0;

    /*IPStack ipstack("MP-IOT", "ID2vOcYrWi");
    auto client = MQTT::Client<IPStack, Countdown>(ipstack);
    MQTTPacket_connectData data = MQTTPacket_connectData_initializer;
    MQ mq(ipstack, client, data);
    MGTT_connect(ipstack, client, &data);
    */

    while (true) {
        if (pair.check()) {
            door.startCalibration();
        }
        if (sw1.toggle_check()) {
            door.toggle();
            steps = 0;
        }
        if (door.getPosition() == DoorPosition::Closing) {
            if (gpio_get(LOWER_LIMIT_SW) == 1) {
                door.stepClose();
                last_steps = -1;
                steps += encoder.getCount();

                if (time_reached(encoder.getTime()))
                {
                    std::cout << encoder.getTime() << std::endl;
                    last_steps = steps;
                    steps += encoder.getCount();
                    if (last_steps == steps) {
                        door.setState(Error::getInstance());
                    }
                }
            } else {
                door.setPosition(DoorPosition::Closed);
                door.setPrevPosition(DoorPosition::Closing);
            }
        } else if (door.getPosition() == DoorPosition::Opening) {
            if (gpio_get(UPPER_LIMIT_SW) == 1) {
                door.stepOpen();
                last_steps = 0;
                steps += encoder.getCount();

                if (time_reached(encoder.getTime()))
                {
                    std::cout << encoder.getTime() << std::endl;
                    last_steps = steps;
                    steps += encoder.getCount();
                    if (last_steps == steps) {
                        door.setState(Error::getInstance());
                    }
                }
            } else {
                door.setPosition(DoorPosition::Open);
                door.setPrevPosition(DoorPosition::Opening);
            }
        }
        if (door.getError()) {
            door.blinkLed3();
            door.blinkLed1();
        }
    }
}

/*void MGTT_connect(IPStack ipstack, MQTT::Client<IPStack, Countdown> client, MQTTPacket_connectData *data) {
    int err = 0;

    err = ipstack.connect("10.161.6.55", 1883);
    if (err != 0) {
        std::cout << "IPStack connecting err: " << err << std::endl;
    }
    std::cout << "MQTT connecting\n";
    *data = MQTTPacket_connectData_initializer;
    data->MQTTVersion = 3;
    data->clientID.cstring = (char *) "otso";
    err = client.connect(data);
    if (err != 0) {
        std::cout << "Client connecting err: " << err << std::endl;
    } else {
        std::cout << "MQTT connected\n";
    }
    err = client.subscribe("garage/door/command", MQTT::QOS1, messageArrived);
    if (err != 0) {
        std::cout << "Sub err: " << err << std::endl;
    }
}

void send_status(MQTT::Client<IPStack, Countdown> client, MQTTPacket_connectData data) {
    int err = 0;

    if (!client.isConnected()) {
        printf("Not connected...\n");
        do {
            err = client.connect(data);
        } while (err != 0);
    }
    char buf[100];
    MQTT::Message message;
    message.retained = false;
    message.dup = false;
    message.payload = (void *) buf;
    sprintf(buf, "Door state: Open");
    message.qos = MQTT::QOS1;
    message.payloadlen = strlen(buf) + 1;
    client.publish("garage/door/status", message);
}*/