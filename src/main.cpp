#include <Arduino.h>
#include <ArduinoJson.h>
#include "Config.h"
#include "Topics.h"
#include "sensors.h"
#include "relay.h"
#include "network.h"
#include "control.h"
#include "gps.h"

// timers
static unsigned long lastTemp = 0, lastHum = 0, lastSoil = 0, lastGps = 0;

// forward callback
void onMqttMessage(char* topic, byte* payload, unsigned int length) {
  String t(topic);
  String msg;
  msg.reserve(length + 1);
  for (unsigned int i=0;i<length;i++) msg += (char)payload[i];
Serial.println("MQTT Message received on topic: " + String(topic));
    Serial.println("Payload: " + msg);
  Serial.println("MQTT <- " + t + " : " + msg);

  if (t == cmdSetTopic()) {
    // apply command JSON to relays
    bool ok = relayUpdateFromJson(msg);
    if (ok) {
      // ack and publish actuator status (retain)
      networkPublish(cmdAckTopic(), "{\"ok\":1}", false);
      networkPublish(actuatorsTopic(), relayJsonState(), true);
    } else {
      networkPublish(cmdAckTopic(), "{\"ok\":0,\"err\":\"json\"}", false);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);

  sensorBegin();
  relayBegin();
  controlBegin();

  networkSetCallback(onMqttMessage);
  networkBegin();

  // GPS pins RX TX bound
  gpsBegin(D0, D1, 115200);

  // publish initial actuator state (retain)
  networkPublish(actuatorsTopic(), relayJsonState(), true);
}

void publishTelemetryKeyValue(const char* key, const String &value) {
  StaticJsonDocument<256> doc;
  doc[key] = value;
  String out; serializeJson(doc, out);
  networkPublish(telemetryTopic(), out, false);
}

void loop() {
  networkLoop();
  gpsLoop();

  unsigned long now = millis();

  // temperature every INTERVAL_TEMP_MS
  if (now - lastTemp >= INTERVAL_TEMP_MS) {
    lastTemp = now;
    float t = sensorReadTemp();
    if (!isnan(t)) {
      StaticJsonDocument<192> doc;
      doc["temperature"] = t;
      String out; serializeJson(doc, out);
      networkPublish(telemetryTopic(), out, false);
      Serial.println("Sent temp: " + String(t));
    }
  }

  // humidity every INTERVAL_HUM_MS
  if (now - lastHum >= INTERVAL_HUM_MS) {
    lastHum = now;
    float h = sensorReadHum();
    if (!isnan(h)) {
      StaticJsonDocument<192> doc;
      doc["humidity"] = h;
      String out; serializeJson(doc, out);
      networkPublish(telemetryTopic(), out, false);
      Serial.println("Sent hum: " + String(h));
    }
  }

  // soil every INTERVAL_SOIL_MS
  if (now - lastSoil >= INTERVAL_SOIL_MS) {
    lastSoil = now;
    int soil = sensorReadSoil();
    StaticJsonDocument<192> doc;
    doc["soil"] = soil;
    String out; serializeJson(doc, out);
    networkPublish(telemetryTopic(), out, false);
    Serial.println("Sent soil: " + String(soil));
  }

  // GPS every INTERVAL_GPS_MS
  if (now - lastGps >= INTERVAL_GPS_MS) {
    lastGps = now;
    if (gpsHasFix()) {
      StaticJsonDocument<256> doc;
      doc["lat"] = gpsLat();
      doc["lng"] = gpsLng();
      doc["alt"] = gpsAlt();
      String out; serializeJson(doc, out);
      networkPublish(telemetryTopic(), out, false);
      Serial.println("Sent GPS");
    } else {
      Serial.println("No GPS fix");
    }
  }

  // control logic (local auto action)
  if (controlEvaluate()) {
    networkPublish(actuatorsTopic(), relayJsonState(), true);
    Serial.println("Local control changed actuators and published state.");
  }

  
  delay(50);
}
