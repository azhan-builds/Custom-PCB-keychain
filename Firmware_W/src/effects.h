#pragma once
#include <Arduino.h>

void drawComet(uint32_t ms);
void drawBounce(uint32_t ms);
void drawMirror(uint32_t ms);
void drawBreathe(uint32_t ms);
void drawHeartbeat(uint32_t ms);
void drawTwinkle(uint32_t ms);
void drawSolidGlow(uint32_t ms);
void drawRainbow(uint32_t ms);
void drawCandle(uint32_t ms);
void drawWave(uint32_t ms);
void drawWrite(uint32_t ms);
void drawLiquid(uint32_t ms);
void drawFill(uint32_t ms);
void drawMorse(uint32_t ms);
void showFillLevel(uint8_t count);
extern int8_t tiltX;
void showBatteryLevel(uint8_t level);
void drawCharging(uint32_t ms);
void drawFull(uint32_t ms);
void drawSparkle(uint32_t ms);
uint32_t morseLength();