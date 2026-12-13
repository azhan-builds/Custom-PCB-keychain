#include <EEPROM.h>
#include "settings.h"
#include "animations.h"

const uint8_t ADDR_BRIGHTNESS =0;
const uint8_t ADDR_LOOP = 1;
const uint8_t ADDR_ANIMATION = 2;

uint8_t loadBrightness(){
    uint8_t value = EEPROM.read(ADDR_BRIGHTNESS);
    if (value>2){
        value=1;
    }
    return value;
}
void saveBrightness(uint8_t index){
    EEPROM.update(ADDR_BRIGHTNESS, index);
}
bool loadLoop(){
    uint8_t value= EEPROM.read(ADDR_LOOP);
    return value !=0;
}
void saveLoop(bool on){
    if (on){
        EEPROM.update(ADDR_LOOP, 1);
    } else{
        EEPROM.update(ADDR_LOOP, 0);
    }
}

uint8_t loadAnimation(){
    uint8_t value =EEPROM.read(ADDR_ANIMATION);
    if (value>=animationsCount()){
        value = 0;
    }
    return value;
}

void saveAnimation(uint8_t index){
    EEPROM.update(ADDR_ANIMATION, index);
}