#include <Arduino.h>
#include "config.h"
#include "leds.h"
#include "animations.h"
#include "button.h"

const uint8_t BRIGHTNESS_LEVELS[3] = {BRIGHT_LOW, BRIGHT_MID, BRIGHT_HIGH};
uint8_t brightnessIndex = 1;

void setup() {
    ledsBegin();
    ledsSetBrightness(BRIGHTNESS_LEVELS[brightnessIndex]);
    buttonBegin();
    animationsBegin();
}

void loop() {
    ButtonEvent press = buttonUpdate();
    if (press == BUTTON_SINGLE){
        animationsNext();
        animationsSetHold(true);
    }
    if (press == BUTTON_DOUBLE){
        brightnessIndex = (brightnessIndex+1) %3;
        ledsSetBrightness(BRIGHTNESS_LEVELS[brightnessIndex]);
    }

    animationsUpdate();
}
