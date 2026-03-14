#include "MQ.h"

#include "../DoorState.h"

/*void MQ::send_status() {
    int err = 0;

    if (!client.isConnected()) {
        printf("Not connected...\n");
        do {
            err = client->connect(data);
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
}
*/