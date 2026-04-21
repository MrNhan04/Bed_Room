#include "system_logic.h"
#include "mqtt_service.h"
#include <DHT.h>
#include <ld2410.h>

DHT dht(4, DHT22);
ld2410 radar;
bool manualMode = false;
float temperature = 0;
int lightValue = 0;
String lightState = "";
int hourNow = 0, minuteNow = 0;
int fanSpeed = 0;
int sleepStartHour = 23, sleepEndHour = 7;
unsigned long moveStart = 0, stillStart = 0, lastPresence = 0;

void system_init() {
    dht.begin();
    Serial2.begin(256000, SERIAL_8N1, 16, 17);
    radar.begin(Serial2);
    pinMode(21, OUTPUT); pinMode(18, OUTPUT); pinMode(23, OUTPUT);
    digitalWrite(23, HIGH);
    ledcSetup(0, 5000, 8); ledcAttachPin(19, 0);
}

void mqtt_callback(char* topic, byte* payload, unsigned int length) {
    String msg = ""; for (int i = 0; i < length; i++) msg += (char)payload[i];
    String t = String(topic);
    Serial.print("MQTT nhan ["); Serial.print(t); Serial.print("]: "); Serial.println(msg);

    if (t.endsWith("manual")) manualMode = msg.toInt();
    else if (t.endsWith("sleepstart")) sleepStartHour = msg.toInt();
    else if (t.endsWith("sleepend")) sleepEndHour = msg.toInt();
    else if (manualMode) {
        if (t.endsWith("light")) digitalWrite(21, msg.toInt());
        else if (t.endsWith("lamp")) digitalWrite(18, msg.toInt());
        else if (t.endsWith("fan")) { fanSpeed = msg.toInt(); ledcWrite(0, fanSpeed); }
    }
}

void logic_task(void* p) {
    for (;;) {
        temperature = dht.readTemperature();
        lightValue = analogRead(34);
        lightState = (lightValue > 2000) ? "TOI" : "SANG";
        radar.read();
        struct tm ti;
        if (getLocalTime(&ti)) { hourNow = ti.tm_hour; minuteNow = ti.tm_min; }

        if (!manualMode) {
            bool presence = radar.movingTargetDetected() || radar.stationaryTargetDetected();
            if (presence) lastPresence = millis();

            if (millis() - lastPresence > 1000) {
                Serial.println("Khong co nguoi");
                moveStart = 0; stillStart = 0;
                digitalWrite(21, LOW); digitalWrite(18, LOW);
                fanSpeed = 0; ledcWrite(0, 0);
            } else {
                if (lightState == "SANG") {
                    digitalWrite(21, LOW); digitalWrite(18, LOW);
                    fanSpeed = 255; ledcWrite(0, 255);
                } else {
                    int now = hourNow * 60 + minuteNow;
                    int start = sleepStartHour * 60, end = sleepEndHour * 60;
                    bool isSleep = (start < end) ? (now >= start && now < end) : (now >= start || now < end);

                    if (!isSleep) {
                        Serial.println("Chua phai gio ngu");
                        digitalWrite(21, HIGH); digitalWrite(18, LOW);
                    } else {
                        Serial.println("Da den gio ngu");
                        digitalWrite(21, LOW); digitalWrite(18, HIGH);
                    }
                    // Fan by temp
                    if (temperature > 35) fanSpeed = 255;
                    else if (temperature < 32) fanSpeed = 180;
                    else fanSpeed = 120;
                    ledcWrite(0, fanSpeed);
                }
            }
        }

        // Publish & Serial Debug y hệt bản gốc
        mqtt_publish(TOPIC_TEMP, String(temperature));
        mqtt_publish(TOPIC_FAN, String(fanSpeed));
        mqtt_publish(TOPIC_MANUAL, String(manualMode));

        Serial.println("----- DEVICE STATE -----");
        Serial.printf("Temp: %.1f | Light: %d (%s) | Time: %02d:%02d\n", temperature, lightValue, lightState.c_str(), hourNow, minuteNow);
        Serial.printf("Room Light: %d | Lamp: %d | Fan: %d | Manual: %d\n", digitalRead(21), digitalRead(18), fanSpeed, manualMode);
        Serial.println("------------------------");
        Serial.print("Sleep:      "); 
        Serial.print(sleepStartHour);
        Serial.print("h - "); 
        Serial.print(sleepEndHour);
        Serial.println("h");
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void system_start_tasks() {
    xTaskCreate(logic_task, "Logic", 8192, NULL, 1, NULL);
}