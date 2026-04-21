#include "mqtt_service.h"
#include <WiFi.h>
WiFiClient espClient;
PubSubClient client(espClient);

void mqtt_init(MQTT_CALLBACK_SIGNATURE) {
    client.setServer("10.191.55.201", 1883);
    client.setCallback(callback);
}
void mqtt_run() {
    if (!client.connected()) {
        String id = "ESP32-" + String(WiFi.macAddress());
        if (client.connect(id.c_str(), "Nhandz", "test1")) client.subscribe("home/room/set/#");
    }
    client.loop();
}
void mqtt_publish(const char* topic, String payload) {
    if (client.connected()) client.publish(topic, payload.c_str());
}