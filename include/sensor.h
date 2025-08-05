#include <DHT.h>

#ifndef SENSOR_H
#define SENSOR_H


#define DHTPIN D4
#define DHTTYPE DHT22
#define SOIL_PIN A0

DHT dht(DHTPIN, DHTTYPE);

void initSensors() {
    dht.begin();
}

float readTemperature() {
    return dht.readTemperature();
}

float readHumidity() {
    return dht.readHumidity();
}

int readSoil() {
    return analogRead(SOIL_PIN);
}

#endif