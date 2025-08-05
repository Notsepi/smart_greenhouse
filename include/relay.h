#ifndef RELAY_H
#define RELAY_H

#include <Arduino.h>

#define RELAY_FAN D5
#define RELAY_LAMP D6

void initRelays(){
  //Relay setting (active low)
  //fan
  pinMode(RELAY_FAN, OUTPUT);
  digitalWrite(RELAY_FAN, HIGH);
  
  //lamp
  pinMode(RELAY_LAMP, OUTPUT);
  digitalWrite(RELAY_LAMP, HIGH);
}
 void controlFan(bool on){
    digitalWrite(RELAY_FAN, on == 1 ? LOW : HIGH);
 }

 void controlLamp(bool on){
    digitalWrite(RELAY_LAMP, on == 1 ? LOW : HIGH);
 }

#endif