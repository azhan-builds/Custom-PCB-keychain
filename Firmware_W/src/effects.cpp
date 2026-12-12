#include "effects.h"
#include "leds.h"

const Color GOLD = {255,150,20};
void drawSolidGlow(uint32_t ms){
    ledsFill(GOLD);
}