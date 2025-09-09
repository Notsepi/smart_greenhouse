#pragma once
#include "Config.h"
#include <String.h>

inline String baseTopic() { return String("greenhouse/") + DEVICE_ID; }
inline String telemetryTopic() { return baseTopic() + "/telemetry"; }       
inline String actuatorsTopic() { return baseTopic() + "/actuators"; }      
inline String cmdSetTopic() { return baseTopic() + "/cmd/set"; }          
inline String cmdAckTopic() { return baseTopic() + "/cmd/ack"; }        
inline String lwtTopic() { return baseTopic() + "/status"; }             
