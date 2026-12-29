#include <Arduino.h>
#include <WiFi.h>
#include <esp_system.h>

// Optional local configuration. Never commit Wi-Fi credentials.
#if __has_include("wifi_local.h")
#include "wifi_local.h"
#else
constexpr char WIFI_NAME[] = "";
constexpr char WIFI_PASS[] = "";
#endif

uint32_t lastSample = 0;
uint32_t sequence = 0;
uint32_t bootId = 0;

void setup() {
    Serial.begin(115200);
    bootId = esp_random();
    if (WIFI_NAME[0]) {
        WiFi.persistent(false);
        WiFi.mode(WIFI_STA);
        WiFi.setAutoReconnect(true);
        WiFi.begin(WIFI_NAME, WIFI_PASS);
    }
}

void loop() {
    const uint32_t now = millis();
    // Unsigned subtraction keeps the interval valid across millis() rollover.
    if (now - lastSample >= 2000U) {
        lastSample = now;
        const bool online = WIFI_NAME[0] && WiFi.status() == WL_CONNECTED;
        Serial.printf("{\"boot\":%lu,\"seq\":%lu,\"uptime_ms\":%lu,"
                      "\"heap_bytes\":%lu,\"online\":%s,\"rssi_dbm\":",
                      (unsigned long)bootId, (unsigned long)sequence++,
                      (unsigned long)now, (unsigned long)ESP.getFreeHeap(),
                      online ? "true" : "false");
        if (online) Serial.print(WiFi.RSSI());
        else Serial.print("null");
        Serial.println("}");
    }
    delay(5);
}
