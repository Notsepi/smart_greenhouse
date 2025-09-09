#pragma once
#include <Arduino.h>

void gpsBegin(uint8_t rxPin, uint8_t txPin, uint32_t baud=9600);
void gpsLoop();
bool gpsHasFix();
double gpsLat();
double gpsLng();
double gpsAlt();
