#include "NetworkManager.h"
#include "RelayController.h"
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>

RelayController relay;

void NetworkManager::connectWiFi() {
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    Serial.print("Connecting to WiFi...");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("Connected!");
}

void NetworkManager::sendData(float temp, float hum, int soil, bool r1, bool r2) {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        WiFiClient client;
        
        http.begin(client, SERVER_URL);
        http.addHeader("Content-Type", "application/json");

        String payload = "{\"temperature\":" + String(temp) +
                         ",\"humidity\":" + String(hum) +
                         ",\"soil\":" + String(soil) +
                         ",\"relay1\":" + String(r1) +
                         ",\"relay2\":" + String(r2) + "}";

        int httpResponseCode = http.POST(payload);
        Serial.println("HTTP Response: " + String(httpResponseCode));
        http.end();
    } else {
        Serial.println("WiFi not connected");
    }
}
void NetworkManager::getCommand() {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        WiFiClient client;

        http.begin(client, COMMAND_URL);
        int httpCode = http.GET();

        if (httpCode == HTTP_CODE_OK) {
            String payload = http.getString();
            StaticJsonDocument<200> doc;
            DeserializationError error = deserializeJson(doc, payload);

            if (!error){
                // int fanCmd = doc["fan"];
                // int lampCmd = doc["lamp"];
                bool fanOn = doc["fan"] == 1;
                bool lampOn = doc["lamp"] == 1;

                relay.setRelay(1, fanOn);
                relay.setRelay(2, lampOn);


        }else {
          Serial.print("JSON parse error: ");
          Serial.println(error.c_str());
          }
      }else {
         Serial.print("Get command failed, code: ");
         Serial.println(httpCode);
        }


        http.end();
    }
}

