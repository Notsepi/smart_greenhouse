#include "sensors.h"
#include <DHT.h>
#include "Config.h"

static DHT dht(PIN_DHT, DHT22);

void sensorBegin() { dht.begin(); }

float sensorReadTemp() { return dht.readTemperature(); }
float sensorReadHum()  { return dht.readHumidity(); }
int   sensorReadSoil() { return analogRead(PIN_SOIL); }
