#include <Arduino.h>
#include "config.h"
#include "leds.h"
#include "animations.h"
#include "button.h"
#include "settings.h"
#include "battery.h"
#include "effects.h"

const uint8_t BRIGHTNESS_LEVELS[3] = {BRIGHT_LOW, BRIGHT_MID, BRIGHT_HIGH};
uint8_t brightnessIndex = 1;
bool loopOn =true;
const Color LOOP_ON_FLASH = {255,150,20};
const Color LOOP_OFF_FLASH = {255,255,255};

void setup() {
    ledsBegin();
    buttonBegin();

    brightnessIndex = loadBrightness();
    ledsSetBrightness(BRIGHTNESS_LEVELS[brightnessIndex]);
    loopOn = loadLoop();
    animationsSetAutoLoop(loopOn);
    
    batteryBegin();
    showBatteryLevel(batteryLevel());

    animationsBegin();
    if (!loopOn){
        animationsPlay(loadAnimation());
    }
}

void loop() {
    batteryUpdate();
    ButtonEvent press = buttonUpdate();
    if (press == BUTTON_SINGLE){
        animationsNext();
        if (loopOn){
            animationsSetHold(true);
        } else{
            saveAnimation(animationsCurrent());
        }
    }

    if (press == BUTTON_DOUBLE){
        brightnessIndex = (brightnessIndex+1) %3;
        ledsSetBrightness(BRIGHTNESS_LEVELS[brightnessIndex]);
        saveBrightness(brightnessIndex);
    }

    if (press == BUTTON_TRIPLE){
        showBatteryLevel(batteryLevel());
    }
    
    if (press==BUTTON_HOLD_1S){
        loopOn = !loopOn;
        animationsSetAutoLoop(loopOn);
        animationsSetHold(false);
        saveLoop(loopOn);
        if (loopOn){
            animationsFlash(LOOP_ON_FLASH);
        } else{
            saveAnimation(animationsCurrent());
            animationsFlash(LOOP_OFF_FLASH);
        }
    }

    animationsUpdate();
}
