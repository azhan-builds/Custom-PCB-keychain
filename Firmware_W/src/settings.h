#pragma once
#include <Arduino.h>

uint8_t loadBrightness();
void saveBrightness(uint8_t index);
bool loadLoop();
void saveLoop(bool on);
uint8_t loadAnimation();
void saveAnimation(uint8_t index);