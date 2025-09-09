#pragma once
#include <Arduino.h>

void sensorBegin();
float sensorReadTemp();
float sensorReadHum();
int   sensorReadSoil();
