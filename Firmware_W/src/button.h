#pragma once
#include <Arduino.h>

enum ButtonEvent{
    BUTTON_NONE,
    BUTTON_SINGLE,
    BUTTON_DOUBLE,
    BUTTON_TRIPLE,
    BUTTON_HOLD_1S,
    BUTTON_HOLD_3S,
};

void buttonBegin();
ButtonEvent buttonUpdate();