// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include "MoistureSensor.h"

MoistureSensor::MoistureSensor(uint8_t pin) : pin_(pin) {
}

void MoistureSensor::begin() {
    pinMode(pin_, INPUT);
}

int MoistureSensor::read() const {
    return analogRead(pin_);
}
