#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include "Config.h"

class NetworkManager
{
public:
  // NetworkManager();
  void connectWiFi();
  void sendData(float temp, float hum, int soil, bool r1, bool r2);
  void getCommand();
};

#endif