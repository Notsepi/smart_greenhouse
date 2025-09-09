#include "relay.h"
#include "Config.h"
#include <ArduinoJson.h>

static bool fanState = false;
static bool lampState = false;
static bool pumpState = false;
static bool valveState = false;

static void applyRelayPin(uint8_t pin, bool state) {
  // Active LOW 
  digitalWrite(pin, state ? LOW : HIGH);
}

void relayBegin() {
  pinMode(RELAY_FAN_PIN, OUTPUT);
  pinMode(RELAY_LAMP_PIN, OUTPUT);
  pinMode(RELAY_PUMP_PIN, OUTPUT);
  pinMode(RELAY_VALVE_PIN, OUTPUT);

  
  fanState = lampState = pumpState = valveState = false;
  applyRelayPin(RELAY_FAN_PIN, fanState);
  applyRelayPin(RELAY_LAMP_PIN, lampState);
  applyRelayPin(RELAY_PUMP_PIN, pumpState);
  applyRelayPin(RELAY_VALVE_PIN, valveState);
}

void relaySet(RelayId id, bool on) {
  if (id == RELAY_ID_FAN) { fanState = on; applyRelayPin(RELAY_FAN_PIN, on); }
  else if (id == RELAY_ID_LAMP) { lampState = on; applyRelayPin(RELAY_LAMP_PIN, on); }
  else if (id == RELAY_ID_PUMP) { pumpState = on; applyRelayPin(RELAY_PUMP_PIN, on); }
  else if (id == RELAY_ID_VALVE) { valveState = on; applyRelayPin(RELAY_VALVE_PIN, on); }
}

bool relayGetState(RelayId id) {
  if (id == RELAY_ID_FAN) return fanState;
  if (id == RELAY_ID_LAMP) return lampState;
  if (id == RELAY_ID_PUMP) return pumpState;
  if (id == RELAY_ID_VALVE) return valveState;
  return false;
}

String relayJsonState() {
  // {"fan":1,"lamp":0,"pump":0,"valve":0}
  String s = "{";
  s += "\"fan\":";  s += (fanState ? 1 : 0); s += ",";
  s += "\"lamp\":"; s += (lampState ? 1 : 0); s += ",";
  s += "\"pump\":"; s += (pumpState ? 1 : 0); s += ",";
  s += "\"valve\":"; s += (valveState ? 1 : 0);
  s += "}";
  return s;
}

bool relayUpdateFromJson(const String &jsonStr) {
  StaticJsonDocument<192> doc;
  DeserializationError err = deserializeJson(doc, jsonStr);
  if (err) {
    Serial.print(F("relayUpdateFromJson parse error: "));
    Serial.println(err.f_str());
    return false;
  }
  if (doc.containsKey("fan"))  relaySet(RELAY_ID_FAN,  doc["fan"]);
  if (doc.containsKey("lamp")) relaySet(RELAY_ID_LAMP, doc["lamp"]);
  if (doc.containsKey("pump")) relaySet(RELAY_ID_PUMP, doc["pump"]);
  if (doc.containsKey("valve")) relaySet(RELAY_ID_VALVE, doc["valve"]);
  return true;
}
