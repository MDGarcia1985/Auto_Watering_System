#ifndef STATUS_LEDS_H
#define STATUS_LEDS_H

// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include <Arduino.h>

/*
 * StatusLeds — two-LED visual indicator for system state.
 *
 * Red on / green off → idle or cooldown (system is not watering).
 * Green on / red off → watering active (valve is open).
 *
 * Both LEDs are driven directly from Arduino output pins through 330 ohm
 * series resistors. Do not remove the resistors; the pins cannot safely sink
 * or source LED current without current limiting.
 */
class StatusLeds {
public:
    StatusLeds(uint8_t redPin, uint8_t greenPin);

    void begin();
    void showIdle();
    void showWatering();

private:
    uint8_t redPin_;
    uint8_t greenPin_;
};

#endif
