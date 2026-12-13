#include "battery.h"
#include "config.h"

const uint16_t EMPTY_MV = 3400;
const uint16_t FULL_MV = 4150;
const uint16_t CHECK_EVERY_MS =1000;
uint16_t batteryMv = 3700;
uint32_t lastCheck =0;

uint16_t readBatteryMv(){
    uint32_t total =0;
    for (uint8_t i=0; i<8; i++){
        total= total + analogRead(BAT_SENSE_PIN);
    }
    uint32_t raw =total/8;
    return raw*2500/1023*2;
}

void batteryBegin(){
    pinMode(CHG_STAT_PIN, INPUT_PULLUP);
    analogReference(INTERNAL2V5);
    analogSampleDuration(31);
    analogRead(BAT_SENSE_PIN);
    batteryMv = readBatteryMv();
}

void batteryUpdate(){
    uint32_t now=millis();
    if (now - lastCheck < CHECK_EVERY_MS){
        return;
    }
    lastCheck=now;
    batteryMv = (batteryMv*3+ readBatteryMv())/4;
}
uint16_t batteryVoltage(){
    return batteryMv;
}


uint8_t batteryLevel(){
    if (batteryMv <= EMPTY_MV){
        return 1;
    }
    if (batteryMv >= FULL_MV){
        return NUM_LEDS;
    }
    return 1+(uint32_t)(batteryMv - EMPTY_MV)*(NUM_LEDS-1)/(FULL_MV - EMPTY_MV);
}
bool batteryCharging(){
    return digitalRead(CHG_STAT_PIN)==LOW;
}