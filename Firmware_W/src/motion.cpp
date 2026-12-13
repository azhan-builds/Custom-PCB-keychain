#include <Wire.h>
#include "motion.h"
#include "config.h"
#include "effects.h"

const uint8_t REG_WHO_AM_I = 0x0F;
const uint8_t REG_CTRL1 = 0x20;
const uint8_t REG_CTRL3 = 0x22;
const uint8_t REG_CTRL4 = 0x23;
const uint8_t REG_OUT_X_L = 0x28;
const uint8_t REG_CLICK_CFG = 0x38;
const uint8_t REG_CLICK_SRC = 0x39;
const uint8_t REG_CLICK_THS = 0x3A;
const uint8_t REG_TIME_LIMIT = 0x3B;
const uint8_t REG_TIME_LATENCY = 0x3C;
const uint8_t REG_TIME_WINDOW = 0x3D;
const int16_t SHAKE_MG = 2000;
const uint8_t SHAKE_JOLTS = 4;
const uint16_t SHAKE_WINDOW_MS =800;
const uint16_t QUIET_AFTER_MS = 3000;
const uint8_t READ_EVERY_MS = 20;

bool motionOk =false;
int16_t accelX =0;
int16_t accelY = 0;
int16_t accelZ = 0;
uint32_t lastRead =0;
uint32_t lastEvent = 0;
uint32_t firstJolt = 0;
uint8_t jolts = 0;

void writeRegister(uint8_t reg, uint8_t value){
    Wire.beginTransmission(ACCEL_ADDR);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}
uint8_t readRegister(uint8_t reg){
    Wire.beginTransmission(ACCEL_ADDR);
    Wire.write(reg);
    Wire.endTransmission();
    Wire.requestFrom(ACCEL_ADDR, 1);
    return Wire.read();
}

void readAccel(){
    Wire.beginTransmission(ACCEL_ADDR);
    Wire.write(REG_OUT_X_L | 0x80);
    Wire.endTransmission();
    Wire.requestFrom(ACCEL_ADDR, 6);
    uint8_t xLow = Wire.read();
    uint8_t xHigh = Wire.read();
    uint8_t yLow = Wire.read();
    uint8_t yHigh = Wire.read();
    uint8_t zLow = Wire.read();
    uint8_t zHigh = Wire.read();
    int16_t x= (int16_t)(((uint16_t)xHigh<<8)|xLow);
    int16_t y = (int16_t)(((uint16_t)yHigh << 8)|yLow);
    int16_t z = (int16_t)(((uint16_t)zHigh << 8)|zLow);
    accelX = x/8;
    accelY = y/8;
    accelZ = z/8;
}

void motionBegin(){
    pinMode(ACCEL_INT_PIN, INPUT);
    Wire.begin();
    if (readRegister(REG_WHO_AM_I) != 0x33){
        motionOk = false;
        return;
    }
    motionOk = true;
    writeRegister(REG_CTRL1, 0x57);
    writeRegister(REG_CTRL4, 0x98);
    writeRegister(REG_CLICK_CFG, 0x2A);
    writeRegister(REG_CLICK_THS, 0x94);
    writeRegister(REG_TIME_LIMIT, 0x08);
    writeRegister(REG_TIME_LATENCY, 0x08);
    writeRegister(REG_TIME_WINDOW, 0x30);
    writeRegister(REG_CTRL3, 0x80);
}

MotionEvent motionUpdate(){
    if (!motionOk){
        return MOTION_NONE;
    }
    uint32_t now=millis();
    if (digitalRead(ACCEL_INT_PIN) ==HIGH){
        uint8_t tap =readRegister(REG_CLICK_SRC);
        bool doubleTap = tap & 0x20;
        if (doubleTap && now - lastEvent >QUIET_AFTER_MS){
            lastEvent =now;
            return MOTION_DOUBLE_TAP;
        }
    }
    if (now-lastRead < READ_EVERY_MS){
        return MOTION_NONE;
    }
    lastRead =now;
    readAccel();
    int32_t tilt= (int32_t)accelX * 127/1000*TILT_DIRECTION;
    if (tilt>127){
        tilt =127;
    }
    if (tilt < -127){
        tilt =-127;
    }
    tiltX =tilt;
    bool jolt = abs(accelX) > SHAKE_MG || abs(accelY) > SHAKE_MG || abs(accelZ) > SHAKE_MG;

    if (jolt){
        if (now -firstJolt > SHAKE_WINDOW_MS){
            firstJolt =now;
            jolts = 0;
        }
        jolts++;
        if (jolts >= SHAKE_JOLTS && now-lastEvent > QUIET_AFTER_MS){
        jolts = 0;
        lastEvent =now;
        return MOTION_SHAKE;
        }
    }
    return MOTION_NONE;
}