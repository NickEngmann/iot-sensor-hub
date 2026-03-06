// IoT Sensor Hub — Main Entry Point
// ESP32-S3 Environmental Monitoring with BLE

#ifndef NATIVE_BUILD
#include <Arduino.h>
#endif

// TODO: Include HAL interfaces and state machine

void setup() {
    #ifndef NATIVE_BUILD
    Serial.begin(115200);
    Serial.println("IoT Sensor Hub starting...");
    #endif
}

void loop() {
    // TODO: Implement main state machine
    #ifndef NATIVE_BUILD
    delay(1000);
    #endif
}
