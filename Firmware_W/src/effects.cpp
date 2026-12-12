#include "effects.h"
#include "leds.h"

const Color GOLD = {255,150,20};
const Color ROSE = {255,70,120};
const Color LAVENDER = {170,110,255};

void drawComet(uint32_t ms){
    ledsFade(200);
    uint8_t step = (ms/100) % (NUM_LEDS+3);
    if (step<NUM_LEDS){
        uint8_t led=NUM_LEDS -1-step;
        frame[led] = ROSE;
    }
}

void drawBounce(uint32_t ms){
    ledsFade(190);
    uint8_t step = (ms/90)%16;
    uint8_t led;
    if (step<NUM_LEDS){
        led=step;
    } else {
        led = 16-step;
    }
    frame[led] = LAVENDER;
}

void drawMirror(uint32_t ms){
    uint32_t t=ms%3000;
    ledsClear();
    uint8_t lit = t/300 +1;
    if (lit>5){
        lit=5;
    }
    uint8_t level = 255;
    if (t>2200){
        level = 255-(t-2200)*255/800;
    }
    for (uint8_t k = 0; k<lit; k++){
        Color c = mixColors(ROSE, GOLD, k*63);
        c = dimColor(c, level);
        frame[k] = c;
        frame[NUM_LEDS - 1-k] = c;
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