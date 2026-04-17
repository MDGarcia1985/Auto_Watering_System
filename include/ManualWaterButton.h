#ifndef MANUAL_WATER_BUTTON_H
#define MANUAL_WATER_BUTTON_H

// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include <Arduino.h>

#include "ButtonDebounce.h"

/*
 * ManualWaterButton — thin wrapper around a digital input and ButtonDebounce.
 *
 * Handles pin polarity so the rest of the system never needs to reason about
 * whether the hardware signal is active-high or active-low. The activeLow
 * flag should match the physical wiring: the debounce front-end on this board
 * uses a pull-up and a Schmitt inverter, so the signal arriving at the Arduino
 * pin is active-high (activeLow = false).
 */
class ManualWaterButton {
public:
    ManualWaterButton(uint8_t pin, bool activeLow, const ButtonDebounce::Config& cfg = {});

    void begin();
    void update();
    bool wasPressed();

private:
    uint8_t pin_;
    bool activeLow_;
    ButtonDebounce debounce_;
};

#endif
