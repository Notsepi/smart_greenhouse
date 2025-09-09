#pragma once
#include <Arduino.h>
#include <String.h>

enum RelayId {
  RELAY_ID_FAN = 1,
  RELAY_ID_LAMP = 2,
  RELAY_ID_PUMP = 3,
  RELAY_ID_VALVE = 4
};

void relayBegin();
void relaySet(RelayId id, bool on);
bool relayGetState(RelayId id);
String relayJsonState();        // {"fan":1,"lamp":0,"pump":0,"valve":0}
bool relayUpdateFromJson(const String &jsonStr); 
