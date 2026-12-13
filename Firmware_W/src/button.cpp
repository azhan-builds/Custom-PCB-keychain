#include "button.h"
#include "config.h"

const uint16_t DEBOUNCE_MS = 30;
const uint16_t MULTI_PRESS_MS= 400;
const uint16_t HOLD_1S_MS = 1000;
const uint16_t HOLD_3S_MS = 3000;
bool isDown= false;
uint32_t lastChange = 0;
uint32_t pressStart = 0;
uint32_t lastRelease =0;
uint8_t clicks = 0;
bool holdDone=false;

void buttonBegin(){
    pinMode(BUTTON_PIN, INPUT_PULLUP);
}

ButtonEvent buttonUpdate(){
    uint32_t now = millis();
    bool pressed = (digitalRead(BUTTON_PIN)==LOW);
    if (pressed !=isDown && now-lastChange > DEBOUNCE_MS){
        isDown =  pressed;
        lastChange = now;
        if (isDown){
            pressStart=now;
            holdDone=false;
        } else{
            uint32_t held = now-pressStart;
            if (holdDone){
        } else if (held>= HOLD_1S_MS){
            clicks=0;
            return BUTTON_HOLD_1S;
        } else{
            clicks++;
            lastRelease=now;
        }
    } 
}

if (isDown && !holdDone && now-pressStart >= HOLD_3S_MS){
    holdDone =true;
    clicks=0;
    return BUTTON_HOLD_3S;
}


if (!isDown && clicks>0 && now-lastRelease >MULTI_PRESS_MS){
    uint8_t count=clicks;
    clicks =0;
    if (count ==1){
        return BUTTON_SINGLE;
    }
    if (count==2){
        return BUTTON_DOUBLE;
    }
    return BUTTON_TRIPLE;
}
return BUTTON_NONE;
}