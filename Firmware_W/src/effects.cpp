#include "effects.h"
#include "leds.h"

const Color GOLD = {255,150,20};
const Color ROSE = {255,70,120};

void drawComet(uint32_t ms){
    ledsFade(200);
    uint8_t step = (ms/100) % (NUM_LEDS+3);
    if (step<NUM_LEDS){
        uint8_t led=NUM_LEDS -1-step;
        frame[led] = ROSE;
    }
}

void drawBreathe(uint32_t ms){
    uint8_t level= wave(ms, 4000);
    uint8_t drift= wave(ms, 12000);
    Color c = mixColors(GOLD, ROSE, drift);
    ledsFill(dimColor(c, level));
}

void drawSolidGlow(uint32_t ms){
    ledsFill(GOLD);
}