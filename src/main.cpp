#include <Arduino.h>
#include "system.h"

int time_period = 30;

void setup() {
  // put your setup code here, to run once:
  setupSystem();
}

void loop() {
  // put your main code here, to run repeatedly:
  sendSensorData();
  handleCommands();
  delay(time_period*1000);
}
