#include <Arduino.h>
#include "Sensors.h"
#include "RelayController.h"
#include "NetworkManager.h"

Sensors sensors;
RelayController relays;
NetworkManager network;


void setup() {
    Serial.begin(115200);
    sensors.begin();
    relays.begin();
    network.connectWiFi();
}

void loop() {
    float temp = sensors.readTemperature();
    float hum  = sensors.readHumidity();
    int soil   = sensors.readSoilMoisture();
    network.getCommand();
    network.sendData(temp, hum, soil, relays.getRelayState(1), relays.getRelayState(2) );
    delay(30000);
}