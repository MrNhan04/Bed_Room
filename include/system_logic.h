#ifndef SYSTEM_LOGIC_H
#define SYSTEM_LOGIC_H
#include <Arduino.h>

// Topic định nghĩa lại đầy đủ
#define TOPIC_TEMP        "home/room/temperature"
#define TOPIC_LIGHT_STATE "home/room/lightstate"
#define TOPIC_ROOM_LIGHT  "home/room/light"
#define TOPIC_LAMP        "home/room/lamp"
#define TOPIC_FAN         "home/room/fan"
#define TOPIC_MANUAL      "home/room/manual"
#define TOPIC_SLEEP_START "home/room/sleepstart"
#define TOPIC_SLEEP_END   "home/room/sleepend"

void system_init();
void system_start_tasks();
void mqtt_callback(char* topic, byte* payload, unsigned int length);
void publish_all_data(); 

#endif