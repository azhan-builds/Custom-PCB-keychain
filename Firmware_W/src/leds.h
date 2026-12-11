#pragma once
#include <Arduino.h>
#include "config.h"

struct Rgb{ uint8_t r; uint8_t g; uint8_t b;};

extern Rgb frame[NUM_LEDS];
extern const uint8_t LED_X[]