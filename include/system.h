#include <Arduino.h>
#include "sensor.h"
#include "relay.h"
#include "network.h"
#include "remote.h"

#ifndef SYSTEM_H
#define SYSTEM_H

void setupSystem() {
    Serial.begin(115200);
    initSensors();
    initRelays();
    connectWiFi();
}

#endif