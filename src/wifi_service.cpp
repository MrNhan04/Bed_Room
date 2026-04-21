#include "wifi_service.h"
void wifi_init() {
    WiFi.begin("nhandz", "12345678");
    while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
    configTime(25200, 0, "pool.ntp.org");
    Serial.println("\nWiFi Connected & NTP Sync!");
}