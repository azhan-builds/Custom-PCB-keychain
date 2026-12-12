#pragma once
#include <Arduino.h>

void animationsBegin();
void animationsUpdate();
void animationsPlay(uint8_t index);
void animationsNext();
void animationsSetAutoLoop(bool on);
void animationsSetHold(bool on);

