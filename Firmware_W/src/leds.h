#pragma once
#include <Arduino.h>
#include "config.h"

struct Color{
    uint8_t r;
    uint8_t g;
    uint8_t b;
};
extern Color frame[NUM_LEDS];
extern const uint8_t LED_X[NUM_LEDS];
extern const uint8_t LED_Y[NUM_LEDS];

void ledsBegin();
void ledsShow();
void ledsSetBrightness(uint8_t level);
void ledsClear();
void ledsFill(Color c);
void ledsFade(uint8_t keep);

Color dimColor(Color c, uint8_t amount);
Color mixColors(Color a, Color b, uint8_t t);
Color rainbow(uint8_t pos);

uint8_t wave(uint32_t ms, uint32_t period);