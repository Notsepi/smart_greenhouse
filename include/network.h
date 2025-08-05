#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

#ifndef NETWORK_H
#define NETWORK_H


const char* ssid = "";
const char* wifi_password = "";

void connectWiFi() {
      //WiFi connection
  WiFi.begin(ssid,wifi_password);
  Serial.print("connecting...");
  while (WiFi.status() != WL_CONNECTED){
   delay(500);
   Serial.print(".");
  }
  Serial.println("\nconnected :)");
}

#endif