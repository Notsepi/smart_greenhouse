#include "control.h"
#include "sensors.h"
#include "relay.h"
#include "Config.h"


void controlBegin() {
 
}

bool controlEvaluate() {
  bool changed = false;
  float t = sensorReadTemp();
  if (!isnan(t)) {
    // fan hysteresis
    if (t >= TEMP_ON_ABOVE && !relayGetState(RELAY_ID_FAN)) {
      relaySet(RELAY_ID_FAN, true);
      changed = true;
    } else if (t <= TEMP_OFF_BELOW && relayGetState(RELAY_ID_FAN)) {
      relaySet(RELAY_ID_FAN, false);
      changed = true;
    }
  }
  // soil watering logic
  int soil = sensorReadSoil();
  if (soil > 0) {
    if (soil < SOIL_DRY_THRESHOLD && !relayGetState(RELAY_ID_PUMP)) {
      // soil is dry -> start pump and open valve
      relaySet(RELAY_ID_PUMP, true);
      relaySet(RELAY_ID_VALVE, true);
      changed = true;
    } else if (soil > SOIL_WET_THRESHOLD && relayGetState(RELAY_ID_PUMP)) {
      // soil wet enough -> stop pump and close valve
      relaySet(RELAY_ID_PUMP, false);
      relaySet(RELAY_ID_VALVE, false);
      changed = true;
    }
  }
  return changed;
}
