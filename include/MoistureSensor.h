#ifndef MOISTURE_SENSOR_H
#define MOISTURE_SENSOR_H

// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include <Arduino.h>

/*
 * MoistureSensor — thin wrapper around a single analog moisture input.
 *
 * The sensor outputs an analog voltage that the Arduino ADC converts to a
 * 0–1023 integer. Higher values indicate drier soil on the sensor used here
 * (resistive type: more resistance when dry → higher voltage → higher ADC
 * reading). The WateringController::Config::dryWhenGreaterOrEqual flag must
 * be set to match this polarity. If a different sensor with inverted output
 * is substituted, flip that flag rather than changing this class.
 */
class MoistureSensor {
public:
    explicit MoistureSensor(uint8_t pin);

    void begin();
    int read() const;

private:
    uint8_t pin_;
};

#endif
