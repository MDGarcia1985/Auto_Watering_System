// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include "StatusLeds.h"

StatusLeds::StatusLeds(uint8_t redPin, uint8_t greenPin)
    : redPin_(redPin), greenPin_(greenPin) {
}

void StatusLeds::begin() {
    pinMode(redPin_, OUTPUT);
    pinMode(greenPin_, OUTPUT);
    showIdle();
}

void StatusLeds::showIdle() {
    digitalWrite(redPin_, HIGH);
    digitalWrite(greenPin_, LOW);
}

void StatusLeds::showWatering() {
    digitalWrite(redPin_, LOW);
    digitalWrite(greenPin_, HIGH);
}
