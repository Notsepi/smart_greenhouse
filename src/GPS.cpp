#include "gps.h"
#include <TinyGPSPlus.h>
#include <SoftwareSerial.h>

static TinyGPSPlus gps;
static SoftwareSerial *ss = nullptr;
static double _lat=0, _lng=0, _alt=0;
static bool _fix=false;

void gpsBegin(uint8_t rxPin, uint8_t txPin, uint32_t baud) {
  if (ss) delete ss;
  ss = new SoftwareSerial(rxPin, txPin);
  ss->begin(baud);
}

void gpsLoop() {
  if (!ss) return;
  while (ss->available()) {
    gps.encode(ss->read());
    if (gps.location.isUpdated()) {
      _lat = gps.location.lat();
      _lng = gps.location.lng();
      _fix = gps.location.isValid();
    }
    if (gps.altitude.isUpdated()) {
      _alt = gps.altitude.meters();
    }
  }
}

bool gpsHasFix() { return _fix; }
double gpsLat() { return _lat; }
double gpsLng() { return _lng; }
double gpsAlt() { return _alt; }
