#include "Sensors.h"

Sensors::Sensors() : dht (DHT_PIN, DHT_TYPE){}

void Sensors::begin(){
    dht.begin();
}

float Sensors::readTemperature(){
    return dht.readTemperature();
}

float Sensors::readHumidity(){
    return dht.readHumidity();
}

int Sensors::readSoilMoisture(){
    return analogRead(SOIL_PIN);
}
