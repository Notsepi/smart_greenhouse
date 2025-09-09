#pragma once
#include <Arduino.h>

//WiFi
inline const char* WIFI_SSID = "";
inline const char* WIFI_PASS = "";

//MQTT Broker
inline const char* MQTT_HOST = "";
inline const uint16_t MQTT_PORT = 1883;
inline const char* DEVICE_ID = "greenhouse-01";
inline const char* MQTT_USER = nullptr;
inline const char* MQTT_PASS = nullptr;

//Pins
#define PIN_DHT        D4
#define PIN_SOIL       A0

#define RELAY_FAN_PIN    D5
#define RELAY_LAMP_PIN   D6
#define RELAY_PUMP_PIN   D7
#define RELAY_VALVE_PIN  D8

//intervals (ms)
inline const unsigned long INTERVAL_TEMP_MS = 60UL * 1000UL;   // 1 min
inline const unsigned long INTERVAL_HUM_MS  = 60UL * 1000UL;   // 1 min
inline const unsigned long INTERVAL_SOIL_MS = 60UL * 60UL * 1000UL; // 1 hour
inline const unsigned long INTERVAL_GPS_MS  = 5UL * 60UL * 1000UL;  // 5 min

//thresholds and hysteresis
inline const float TEMP_ON_ABOVE  = 30.0f;  
inline const float TEMP_OFF_BELOW = 28.0f;  

inline const int SOIL_DRY_THRESHOLD = 300; 
inline const int SOIL_WET_THRESHOLD = 400; 


