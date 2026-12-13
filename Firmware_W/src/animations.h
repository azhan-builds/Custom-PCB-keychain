#pragma once
#include <Arduino.h>
#include "leds.h"

void animationsBegin();
void animationsUpdate();
void animationsPlay(uint8_t index);
void animationsNext();
void animationsSetAutoLoop(bool on);
void animationsSetHold(bool on);
uint8_t animationsCurrent();
uint8_t animationsCount();
void animationsFlash(Color c);

