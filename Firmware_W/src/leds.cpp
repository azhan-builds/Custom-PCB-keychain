#include <tinyNeoPixel_Static.h>
#include "leds.h"

Color frame[NUM_LEDS];
uint8_t pixelBuffer[NUM_LEDS *3];
tinyNeoPixel strip(NUM_LEDS, LED_DATA_PIN, NEO_GRB, pixelBuffer);
uint8_t brightness = BRIGHT_MID;
const uint8_t LED_X[NUM_LEDS] = {255, 223, 192, 160, 128, 95, 64,32,0};
const uint8_t LED_Y[NUM_LEDS] ={0, 127, 255, 152, 50, 152, 255, 127, 0};

void ledsBegin(){
    pinMode(LED_DATA_PIN, OUTPUT);
    ledsClear();
    ledsShow();
}
uint8_t correct(uint8_t value){
    uint8_t smooth = tinyNeoPixel::gamma8(value);
    return ((uint16_t)smooth* brightness)/255;
}

void ledsShow(){
    for (int i = 0; i<NUM_LEDS; i++){
        uint8_t r = correct(frame[i].r);
        uint8_t g = correct(frame[i].g);
        uint8_t b = correct(frame[i].b);
        strip.setPixelColor(i, r, g, b);
    }
    strip.show();
}
void ledsSetBrightness(uint8_t level){
    brightness = level;
}

void ledsClear(){
    Color black = {0,0,0};
    ledsFill(black);
}
void ledsFill(Color c){
    for (int i=0; i<NUM_LEDS; i++){
        frame[i]=c;
    }
}
void ledsFade(uint8_t keep){
    for (int i=0; i< NUM_LEDS; i++){
        frame[i]= dimColor(frame[i], keep);
    }
}

Color dimColor(Color c, uint8_t amount){
    Color result;
    result.r = ((uint16_t)c.r*amount)/255;
    result.g = ((uint16_t)c.g * amount)/255;
    result.b = ((uint16_t)c.b * amount)/255;
    return result;
}
Color mixColors(Color a, Color b, uint8_t t){
    Color result;
    result.r = ((uint16_t)a.r * (255-t) + (uint16_t)b.r*t) /255;
    result.g = ((uint16_t)a.g * (255-t) + (uint16_t)b.g * t)/255;
    result.b = ((uint16_t)a.b * (255-t) + (uint16_t)b.b * t)/255;
    return result;
}

Color rainbow(uint8_t pos){
    Color result;
    if (pos<85){
        result.r = 255-pos*3;
        result.g = pos * 3;
        result.b = 0;
    } else if (pos < 170){
        pos = pos - 85;
        result.r = 0;
        result.g = 255-pos*3;
        result.b = pos * 3;
    } else {
        pos = pos -170;
        result.r = pos*3;
        result.g = 0;
        result.b = 255 - pos * 3;
    }
    return result;
}

uint8_t wave(uint32_t ms, uint32_t period){
    uint8_t pos = (ms % period) * 256/period;
    return tinyNeoPixel::sine8(pos + 192);
}