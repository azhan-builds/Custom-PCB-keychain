#include <Arduino.h>
#include "config.h"
#include "leds.h"
#include "animations.h"
#include "button.h"
#include "settings.h"
#include "battery.h"
#include "effects.h"
#include "motion.h"

const uint8_t BRIGHTNESS_LEVELS[3] = {BRIGHT_LOW, BRIGHT_MID, BRIGHT_HIGH};
uint8_t brightnessIndex = 1;
bool loopOn =true;
const Color LOOP_ON_FLASH = {255,150,20};
const Color LOOP_OFF_FLASH = {255,255,255};
const uint16_t NEARLY_EMPTY_MV = 3300;
const uint16_t PROBABLY_FULL_MV =4150;
const uint32_t FULL_GLOW_MS = 60000;
bool wasCharging = false;
bool showingCharging = false;
bool showingFull = false;
uint32_t fullStart = 0;
bool lowBattery = false;
const uint32_t SPARKLE_MS =1500;
bool showingSparkle = false;
bool showingMorse = false;
uint32_t motionStart = 0;

void setup() {
    ledsBegin();
    buttonBegin();
    motionBegin();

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

    bool charging = batteryCharging();
    if (charging && !wasCharging){
        showingCharging = true;
        showingFull=false;
        animationsSetOverride(drawCharging);
        if (lowBattery){
            lowBattery = false;
            ledsSetBrightness(BRIGHTNESS_LEVELS[brightnessIndex]);
            animationsSetHold(false);
        }
    }

    if (!charging && wasCharging){
        showingCharging = false;
        if (batteryVoltage() >= PROBABLY_FULL_MV){
            showingFull = true;
            fullStart =millis();
            animationsSetOverride(drawFull);
        } else{
            animationsSetOverride(nullptr);
        }
    }
    wasCharging = charging;
    if (showingFull && millis() - fullStart > FULL_GLOW_MS){
        showingFull =false;
        animationsSetOverride(nullptr);
    }
    if (!charging && !lowBattery && batteryVoltage() < NEARLY_EMPTY_MV){
        lowBattery =true;
        showingFull =false;
        animationsSetOverride(nullptr);
        ledsSetBrightness(BRIGHT_LOW);
        animationsPlayComet();
        animationsSetHold(true);
    }

    ButtonEvent press = buttonUpdate();
    if (lowBattery){
        press= BUTTON_NONE;
    }

    MotionEvent motion = motionUpdate();
    bool busy = lowBattery || showingCharging || showingFull;
    if (motion==MOTION_SHAKE && !busy){
        showingSparkle =true;
        showingMorse =false;
        motionStart = millis();
        animationsSetOverride(drawSparkle);
    }
    if (motion == MOTION_DOUBLE_TAP && !busy){
        showingMorse =true;
        showingSparkle = false;
        motionStart = millis();
        animationsSetOverride(drawMorse);
    }
    if (showingSparkle && millis() -motionStart > SPARKLE_MS){
        showingSparkle = false;
        if (!busy){
            animationsSetOverride(nullptr);
        }
    }
    if (showingMorse && millis() -motionStart > morseLength()){
        showingMorse = false;
        if (!busy){
            animationsSetOverride(nullptr);
        }
    }

    if (press==BUTTON_SINGLE){
        if (showingCharging|| showingFull){
            showingCharging =false;
            showingFull = false;
            animationsSetOverride(nullptr);
        } else{
            animationsNext();
            if (loopOn){
                animationsSetHold(true);
            } else{
                saveAnimation(animationsCurrent());
            }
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
