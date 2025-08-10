#ifndef RELAYCONTROLLER_H
#define RELAYCONTROLLER_H

#include <Arduino.h>
#include "Config.h"
#define RELAY_FAN D5
#define RELAY_LAMP D6

class RelayController
{
private:
   bool relay1State;
   bool relay2State;
public:
   RelayController();
   void begin();
   void setRelay(uint8_t relayNumber, bool state);
   bool getRelayState(uint8_t relayNumber);
};

#endif