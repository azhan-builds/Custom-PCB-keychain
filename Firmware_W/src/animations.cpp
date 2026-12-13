#include "animations.h"
#include "effects.h"
#include "leds.h"

struct Animation{
    void (*draw)(uint32_t ms);
    uint32_t duration;
};
Animation animations[] = {
    {drawComet, 10000},
    {drawBounce, 10000},
    {drawMirror, 9000},
    {drawBreathe, 12000},
    {drawHeartbeat, 10000},
    {drawTwinkle, 15000},
    {drawSolidGlow, 10000},
    {drawRainbow, 15000},
    {drawCandle, 20000},
    {drawWave, 12000},
    {drawWrite, 8000},
    {drawLiquid, 20000},
    {drawFill, 8000},
    {drawMorse, 22100},
};

const uint8_t NUM_ANIMATIONS = sizeof(animations) / sizeof(animations[0]);
uint8_t current = 0;
uint32_t startTime = 0;
uint32_t lastFrame = 0;
bool autoLoop = true;
bool hold = false;
const uint16_t FLASH_MS=500;
Color flashColor = {0,0,0};
uint32_t flashStart = 0;
bool flashing= false;
void (*overrideDraw)(uint32_t ms)=nullptr;
uint32_t overrideStart =0;
void animationsBegin(){
    animationsPlay(0);
}

void animationsPlay(uint8_t index){
    current= index%NUM_ANIMATIONS;
    startTime = millis();
    ledsClear();
}

void animationsNext(){
    animationsPlay(current+1);
}
void animationsSetAutoLoop(bool on){
    autoLoop =on;
}
void animationsSetHold(bool on){
    hold= on;
}

uint8_t animationsCurrent(){
    return current;
}
uint8_t animationsCount(){
    return NUM_ANIMATIONS;
}
void animationsFlash(Color c){
    flashColor = c;
    flashStart = millis();
    flashing=true;
}

void animationsSetOverride(void(*draw)(uint32_t ms)){
    overrideDraw = draw;
    overrideStart=millis();
    ledsClear();
}
void animationsPlayComet(){
    for (uint8_t i=0; i<NUM_ANIMATIONS; i++){
        if (animations[i].draw==drawComet){
            animationsPlay(i);
            return;
        }
    }
}

void animationsUpdate(){
    uint32_t now = millis();
    if (now - lastFrame < FRAME_MS){
        return;
    }
    lastFrame = now;
    if (flashing){
        uint32_t since= now-flashStart;
        if (since < FLASH_MS){
            uint8_t level= 255-since*255/FLASH_MS;
            ledsFill(dimColor(flashColor, level));
            ledsShow();
            return;
        }
        flashing=false;
        ledsClear();
    }
    if (overrideDraw!=nullptr){
        overrideDraw(now - overrideStart);
        ledsShow();
        return;
    }
    uint32_t ms = now-startTime;
    if (autoLoop && !hold && ms>= animations[current].duration){
        animationsNext();
        ms = 0;
    }
    animations[current].draw(ms);
    ledsShow();
}