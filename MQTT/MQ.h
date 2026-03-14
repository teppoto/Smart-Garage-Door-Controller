#ifndef GARAGE_DOOR_MQ_H
#define GARAGE_DOOR_MQ_H

#include <MQTTClient.h>
#include "Countdown.h"
#include "IPStack.h"

class MQ {
public:
    MQ(IPStack ipstack, MQTT::Client<IPStack, Countdown> client,  MQTTPacket_connectData data)
    : ipstack(ipstack), client(client), data(data) {};
    void send_status();
private:
    IPStack ipstack;
    MQTT::Client<IPStack, Countdown> client;
    MQTTPacket_connectData data;
};


#endif //GARAGE_DOOR_MQ_H