#include "network.h"
#include <ESP8266WiFi.h>
#include "Config.h"
#include "Topics.h"

static WiFiClient wifiClient;
static PubSubClient mqtt(wifiClient);
static MQTT_CALLBACK_SIGNATURE; // placeholder for type compatibility, actual set by networkSetCallback

void connectWiFi() {
  Serial.println("Connecting WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("WiFi connecting");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (millis() - start > 20000) break; // timeout after 20s
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("WiFi connected, IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi connect timeout");
  }
}

void connectMQTT() {
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setBufferSize(1024);

  while (!mqtt.connected()) {
    Serial.print("MQTT connecting...");

    // LWT پارامترها اینجا داده میشن
    if (mqtt.connect(
          DEVICE_ID,
          MQTT_USER, MQTT_PASS,
          lwtTopic().c_str(),  // Last Will Topic
          0,                   // QoS
          true,                // Retain
          "offline"            // Last Will Message
        )) 
    {
      Serial.println("connected");

      // وقتی وصل شدیم اعلام کنیم آنلاینیم
      mqtt.publish(lwtTopic().c_str(), "online", true);

      // دستورات رو سابسکرایب کن
      mqtt.subscribe(cmdSetTopic().c_str(), 1);
    } else {
      Serial.print("failed, rc=");
      Serial.println(mqtt.state());
      delay(1500);
    }
  }
}

void networkBegin() {
  connectWiFi();
  connectMQTT();
}

void networkLoop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected()) connectMQTT();
  mqtt.loop();
}

bool networkPublish(const String &topic, const String &payload, bool retain) {
  if (!mqtt.connected()) return false;
  return mqtt.publish(topic.c_str(), payload.c_str(), retain);
}

void networkSetCallback(MQTT_CALLBACK_SIGNATURE) {
  mqtt.setCallback(callback);
}

bool networkConnected() {
  return mqtt.connected();
}
