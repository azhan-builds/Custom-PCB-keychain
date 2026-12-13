#include "effects.h"
#include "leds.h"
#include "secret.h"
#include "battery.h"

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
const Color AQUA = {40,230,255};
const Color GREEN = {40,255,80};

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

void drawWrite(uint32_t ms){
    uint32_t t= ms%4000;
    uint8_t level = 255;
    if (t>3000){
        level = 255-(t-3000) * 255/1000;
    }
    ledsClear();
    for (uint8_t k=0; k<NUM_LEDS; k++){
        uint32_t start = k*200;
        if (t<start){
            break;
        }
        uint32_t since = t-start;
        uint8_t ink = 255;
        if (since < 200){
            ink=since*255/200;
        }
        uint8_t led = NUM_LEDS - 1-k;
        frame[led] = dimColor(dimColor(GOLD, ink), level);
    }
}

void showFillLevel(uint8_t count){
    ledsClear();
    for (uint8_t k=0; k<count && k < NUM_LEDS; k++){
        uint8_t led = NUM_LEDS - 1 - k;
        frame[led] = mixColors(GOLD, ROSE, k*31);
    }
}

void drawFill(uint32_t ms){
    uint32_t t=ms%4000;
    uint8_t count;
    if (t<1800){
        count =t/200;
    } else if (t<2200){
        count = NUM_LEDS;
    } else {
        count = NUM_LEDS - (t-2200)/200;
    }
    showFillLevel(count);
}


const uint16_t SIGNAL_MS = 400;
const uint16_t GAP_MS=200;
const uint16_t SPACE_MS = 600;
const uint16_t SLASH_MS = 400;
uint16_t morseCharTime(char c){
    if (c== '.' || c == '-'){
        return SIGNAL_MS + GAP_MS;
    }
    if (c==' '){
        return SPACE_MS;
    }
    if (c=='/'){
        return SLASH_MS;
    }
    return 0;
}
uint32_t morseLength(){
    uint32_t total =1500;
    for (uint8_t i=0; MORSE_MESSAGE[i] !=0; i++){
        total = total+ morseCharTime(MORSE_MESSAGE[i]);
    }
    return total;
}

void drawMorse(uint32_t ms){
    uint32_t t = ms%morseLength();
    ledsClear();
    for (uint8_t i=0; MORSE_MESSAGE[i] !=0; i++){
        char c = MORSE_MESSAGE[i];
        uint16_t length = morseCharTime(c);
        if (t<length){
            if ((c=='.' || c=='-')&& t < SIGNAL_MS){
                Color color=ROSE;
                if (c == '-'){
                    color = WARM_WHITE;
                }
                ledsFill(dimColor(color, wave(t, SIGNAL_MS)));
            }
            return;
        }
        t=t-length;
    }
}

int8_t tiltX = 0;
int16_t waterX = 128;
void drawLiquid(uint32_t ms){
    int16_t target = 128+tiltX;
    waterX = waterX + (target - waterX)/8;
    for (uint8_t i=0; i<NUM_LEDS; i++){
        int16_t distance = abs(LED_X[i] - waterX);
        int16_t level = 255-distance*2;
        if (level<0){
            level=0;
        }
        frame[i] = dimColor(AQUA, level);
    }
}

void showBatteryLevel(uint8_t level){
    for (uint8_t count=1; count<=level; count++){
        showFillLevel(count);
        ledsShow();
        delay(150);
    }

    delay(1000);
    for (uint8_t i=0; i<25; i++){
        ledsFade(200);
        ledsShow();
        delay(20);
    }
    ledsClear();
    ledsShow();
}

void drawCharging(uint32_t ms){
    uint8_t level= batteryLevel();
    ledsClear();
    for (uint8_t k=0; k<level; k++){
        frame[NUM_LEDS - 1 -k] = dimColor(GOLD, 100);
    }
    uint8_t next = level;
    if (next >= NUM_LEDS){
        next = NUM_LEDS-1;

    }
    frame[NUM_LEDS-1-next] = dimColor(GOLD, wave(ms, 1500));
}

void drawFull(uint32_t ms){
    uint8_t level = 60 + (uint16_t) wave(ms, 3000)* 195/255;
    ledsFill(dimColor(GREEN, level));
}

void drawSparkle(uint32_t ms){
    ledsFade(180);
    if (ms < 1000){
        frame[random(NUM_LEDS)] = WARM_WHITE;
        frame[random(NUM_LEDS)] = GOLD;
    }
}