#pragma once
#include <Arduino.h>
#include <PubSubClient.h>

void networkBegin();
void networkLoop();
bool networkPublish(const String &topic, const String &payload, bool retain=false);
void networkSetCallback(MQTT_CALLBACK_SIGNATURE);
bool networkConnected();
