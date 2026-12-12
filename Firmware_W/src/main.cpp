#include <Arduino.h>
#include "config.h"
#include "leds.h"
#include "animations.h"

void setup() {
    ledsBegin();
    animationsBegin();
}

void loop() {
    animationsUpdate();
}
