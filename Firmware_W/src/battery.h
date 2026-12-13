#pragma once
#include <Arduino.h>

void batteryBegin();
void batteryUpdate();
uint16_t batteryVoltage();
uint8_t batteryLevel();
bool batteryCharging();