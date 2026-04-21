#include <Arduino.h>
#include "wifi_service.h"
#include "mqtt_service.h"
#include "system_logic.h"

void setup() {
    Serial.begin(115200);
    wifi_init();              
    mqtt_init(mqtt_callback); 
    system_init();            
    system_start_tasks();     
}

void loop() {
    mqtt_run();        
}       
