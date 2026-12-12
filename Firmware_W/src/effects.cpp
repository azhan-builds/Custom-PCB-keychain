#include "effects.h"
#include "leds.h"

const Color GOLD = {255,150,20};
const Color ROSE = {255,70,120};
const Color LAVENDER = {170,110,255};
const Color DEEP_RED = {255,0,15};
const Color WARM_WHITE = {255,240,220};
const Color ICE_BLUE = {150,200,255};
const Color EMBER = {255,50,0};
const Color FLAME= {255,140,20};
const Color TEAL = {0,200,160};
const Color OCEAN_BLUE = {0,80,255};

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

uint8_t beat(uint32_t t, uint32_t start, uint8_t peak){
    if (t<start){
        return 0;
    }
    uint32_t d= t-start;
    if (d < 60){
        return peak*d/60;
    }
    if (d<260){
        return peak - peak * (d-60)/200;
    }
    return 0;
}

void drawHeartbeat(uint32_t ms){
    uint32_t t= ms%1100;
    uint8_t first= beat(t, 0, 255);
    uint8_t second = beat(t,250, 170);
    uint8_t level = max(first, second);
    ledsFill(dimColor(DEEP_RED, level));
}

void drawTwinkle(uint32_t ms){
    ledsFade(235);
    if (random(12) == 0){
        uint8_t led = random(NUM_LEDS);
        if (random(2) ==0) {
            frame[led] = WARM_WHITE;
        } else {
            frame[led] = ICE_BLUE;
        }
    }
}

void drawSolidGlow(uint32_t ms){
    ledsFill(GOLD);
}

void drawRainbow(uint32_t ms){
    uint8_t start = ms/20;
    for (uint8_t i=0; i<NUM_LEDS; i++){
        frame[i] = rainbow(start+i*28);
    }
}


uint8_t candleLevel[NUM_LEDS];
void drawCandle(uint32_t ms){
    for (uint8_t i=0; i<NUM_LEDS; i++){
        uint8_t target = random(100,256);
        candleLevel[i]= (candleLevel[i] * 3+target)/4;
        Color c = mixColors(EMBER, FLAME, candleLevel[i]);
        frame[i] = dimColor(c, candleLevel[i]);
    }
}

void drawWave(uint32_t ms){
    for (uint8_t i=0; i< NUM_LEDS; i++){
        uint32_t offset = (255 - LED_Y[i]) *4;
        uint8_t level = 40 + (uint16_t)wave(ms + offset, 2000) * 215 / 255;
        Color c = mixColors(TEAL, OCEAN_BLUE, LED_Y[i]);
        frame[i] = dimColor(c, level);
    }
}