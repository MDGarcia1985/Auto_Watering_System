#ifndef BUTTON_DEBOUNCE_H
#define BUTTON_DEBOUNCE_H

// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include <Arduino.h>

/*
 * ButtonDebounce — software integrator debounce filter.
 *
 * Each call to update() increments or decrements an accumulator depending on
 * whether the raw input is asserted. The button is considered pressed only
 * after the accumulator reaches integ_on, and released only after it falls to
 * integ_off. The gap between those two thresholds is intentional hysteresis:
 * it prevents rapid toggling near the transition point.
 *
 * This filter is designed to run on top of an already hardware-conditioned
 * signal (74HC14 Schmitt inverter + RC network), so the thresholds can be
 * kept small. If used on a raw mechanical contact, larger values are needed.
 */
class ButtonDebounce {
public:
    struct Config {
        Config(uint8_t max = 4, uint8_t on = 3, uint8_t off = 1)
            : integ_max(max), integ_on(on), integ_off(off) {
        }

        uint8_t integ_max; // Accumulator ceiling — caps how high the counter can climb.
        uint8_t integ_on;  // Threshold the accumulator must reach before the button is considered pressed.
        uint8_t integ_off; // Threshold the accumulator must fall to before the button is considered released.
    };

    ButtonDebounce();
    explicit ButtonDebounce(const Config& cfg);

    void update(bool raw_down);
    void updateActiveLow(bool pin_level_high);
    void updateActiveHigh(bool pin_level_high);

    bool pressed() const;
    bool released() const;
    bool down() const;
    bool up() const;

    void reset(bool start_down = false);

private:
    struct IntegratorState {
        uint8_t acc; // Running accumulator value.
    };

    // EngineState is a union so that alternative debounce algorithms (e.g. a
    // timestamp-based filter) can be swapped in later without changing the
    // public interface. Only the integrator variant is currently used.
    union EngineState {
        IntegratorState integrator;
        EngineState();
    } eng_;

    Config cfg_;
    bool state_ = false;
    bool pressed_ = false;
    bool released_ = false;
};

#endif
