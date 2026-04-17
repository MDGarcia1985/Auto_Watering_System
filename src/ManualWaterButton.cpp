// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include "ManualWaterButton.h"

ManualWaterButton::ManualWaterButton(
    uint8_t pin,
    bool activeLow,
    const ButtonDebounce::Config& cfg)
    : pin_(pin), activeLow_(activeLow), debounce_(cfg) {
}

void ManualWaterButton::begin() {
    pinMode(pin_, INPUT);
}

void ManualWaterButton::update() {
    bool raw = digitalRead(pin_);
    if (activeLow_) {
        debounce_.updateActiveLow(raw);
    } else {
        debounce_.updateActiveHigh(raw);
    }
}

bool ManualWaterButton::wasPressed() {
    // Consume the press event and reset the debouncer to the held-down state.
    // This prevents the same physical press from being reported more than once
    // even if wasPressed() is called multiple times before the button releases.
    if (debounce_.pressed()) {
        debounce_.reset(true);
        return true;
    }

    return false;
}
