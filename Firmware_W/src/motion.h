#pragma once
#include <Arduino.h>

enum MotionEvent{
    MOTION_NONE,
    MOTION_SHAKE,
    MOTION_DOUBLE_TAP
};
void motionBegin();
MotionEvent motionUpdate();