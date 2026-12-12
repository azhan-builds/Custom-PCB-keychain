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


void animationsUpdate(){
    uint32_t now = millis();
    if (now - lastFrame < FRAME_MS){
        return;
    }
    lastFrame = now;
    uint32_t ms = now-startTime;
    if (autoLoop && !hold && ms>= animations[current].duration){
        animationsNext();
        ms = 0;
    }
    animations[current].draw(ms);
    ledsShow();
}