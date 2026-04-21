#ifndef MQTT_SERVICE_H
#define MQTT_SERVICE_H
#include <PubSubClient.h>
void mqtt_init(MQTT_CALLBACK_SIGNATURE);
void mqtt_run();
void mqtt_publish(const char* topic, String payload);
#endif