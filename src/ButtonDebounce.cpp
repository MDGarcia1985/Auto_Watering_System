// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include "ButtonDebounce.h"

// Union member default-initialises the integrator accumulator to zero.
ButtonDebounce::EngineState::EngineState() : integrator{} {
}

ButtonDebounce::ButtonDebounce() : ButtonDebounce(Config()) {
}

ButtonDebounce::ButtonDebounce(const Config& cfg) : cfg_(cfg) {
    reset(false);
}

void ButtonDebounce::update(bool raw_down) {
    // Clear edge flags at the start of every call so they are only true for
    // the single update() cycle in which the transition occurred.
    pressed_ = false;
    released_ = false;

    // Increment toward integ_max while the input is asserted, decrement
    // toward zero while it is not. The ceiling and floor prevent overflow.
    if (raw_down) {
        if (eng_.integrator.acc < cfg_.integ_max) {
            eng_.integrator.acc++;
        }
    } else {
        if (eng_.integrator.acc > 0u) {
            eng_.integrator.acc--;
        }
    }

    // Hysteresis: press and release use different thresholds so a signal
    // hovering near the boundary does not cause repeated toggling.
    if (!state_ && eng_.integrator.acc >= cfg_.integ_on) {
        state_ = true;
        pressed_ = true;
    } else if (state_ && eng_.integrator.acc <= cfg_.integ_off) {
        state_ = false;
        released_ = true;
    }
}

void ButtonDebounce::updateActiveLow(bool pin_level_high) {
    update(!pin_level_high);
}

void ButtonDebounce::updateActiveHigh(bool pin_level_high) {
    update(pin_level_high);
}

bool ButtonDebounce::pressed() const {
    return pressed_;
}

bool ButtonDebounce::released() const {
    return released_;
}

bool ButtonDebounce::down() const {
    return state_;
}

bool ButtonDebounce::up() const {
    return !state_;
}

void ButtonDebounce::reset(bool start_down) {
    state_ = start_down;
    pressed_ = false;
    released_ = false;
    // Pre-load the accumulator to match the starting state so the first
    // update() call does not immediately fire a spurious edge event.
    eng_.integrator.acc = state_ ? cfg_.integ_max : 0u;
}