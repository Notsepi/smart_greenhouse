#include <DHT.h>
#include "Config.h"

#ifndef SENSORS_H
#define SENSORS_H

class Sensors
{
private:
    DHT dht;
public:
    Sensors();
    void begin();
    float readTemperature();
    float readHumidity();
    int readSoilMoisture();
};


#endif