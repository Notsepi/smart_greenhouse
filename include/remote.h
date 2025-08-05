#include <Arduino.h>
#include "sensor.h"
#include "relay.h"
#include "network.h"
#include <ArduinoJson.h>

#ifndef REMOTE_H
#define REMOTE_H

// server settings
const char* serverName = "";
const char* commandURL = "";

void sendSensorData(){
    if (WiFi.status() != WL_CONNECTED) return;
    
    float humidity = readHumidity();
    float temperature = readTemperature();
    int soilValue = readSoil();


    //json format
    String postData = "{";
    postData += "\"temperature\":" + String(temperature,2) + ",";
    postData += "\"humidity\":" + String(humidity,2) + ",";
    postData += "\"soil_moisture\":" + String(soilValue);
    postData += "}";

    //data sender
    Serial.println("send data:");
    Serial.println(postData);

    HTTPClient http;
    WiFiClient client;
    http.begin(client, serverName);
    http.addHeader("Content-type", "application/json");
    int httpResponseCode = http.POST(postData);

    Serial.print("server response code: ");
    Serial.println(httpResponseCode);

    http.end();
}


void handleCommands(){
    if (WiFi.status() != WL_CONNECTED) return;

    HTTPClient http;
    WiFiClient client;

     http.begin(client, commandURL);
    int httpcode = http.GET();

    if (httpcode == 200){
      String Response = http.getString();
      Serial.println("Received command: "+ Response);
      //both StaticJsonDocument<200> and JsonDocument will work
      //StaticJsonDocument<200> doc;
      JsonDocument doc;
      DeserializationError error = deserializeJson(doc, Response);
      if (!error){
        controlFan(doc["fan"]);
        controlLamp(doc["lamp"]);
        }else {
          Serial.print("JSON parse error: ");
          Serial.println(error.c_str());
          }
      }else {
         Serial.print("Get command failed, code: ");
         Serial.println(httpcode);
        }
     http.end(); 
}



#endif