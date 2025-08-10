#include "RelayController.h"
#include <Arduino.h>
#include "Config.h"


RelayController::RelayController()
    : relay1State(false), relay2State(false) {}

void RelayController::begin() {
    pinMode(RELAY1_PIN, OUTPUT);
    pinMode(RELAY2_PIN, OUTPUT);
    setRelay(1, false);
    setRelay(2, false);
}

void RelayController::setRelay(uint8_t relayNumber, bool state) {
    if (relayNumber == 1) {
        relay1State = state;
        digitalWrite(RELAY1_PIN, state ? LOW : HIGH); // LOW = ON
    } else if (relayNumber == 2) {
        relay2State = state;
        digitalWrite(RELAY2_PIN, state ? LOW : HIGH);
    }
}

bool RelayController::getRelayState(uint8_t relayNumber) {
    if (relayNumber == 1) {
        return digitalRead(RELAY1_PIN)? false : true;
    }

    else if (relayNumber == 2) {
        return digitalRead(RELAY2_PIN)? false : true;
    }
    else{
    return false;
    }
}
