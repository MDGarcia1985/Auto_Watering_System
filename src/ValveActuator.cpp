// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include "ValveActuator.h"

ValveActuator::ValveActuator(const Config& cfg) : cfg_(cfg) {
}

void ValveActuator::begin() {
    if (cfg_.driverType == DriverType::ServoOutput) {
#if defined(AWS_VALVE_DRIVER_SERVO)
        servo_.attach(cfg_.pin);
#else
        pinMode(cfg_.pin, OUTPUT);
#endif
    } else {
        pinMode(cfg_.pin, OUTPUT);
    }

    close();
}

void ValveActuator::open() {
    if (cfg_.driverType == DriverType::ServoOutput) {
#if defined(AWS_VALVE_DRIVER_SERVO)
        servo_.write(cfg_.openAngle);
#else
        digitalWrite(cfg_.pin, cfg_.activeHigh ? HIGH : LOW);
#endif
    } else {
        digitalWrite(cfg_.pin, cfg_.activeHigh ? HIGH : LOW);
    }

    isOpen_ = true;
}

void ValveActuator::close() {
    if (cfg_.driverType == DriverType::ServoOutput) {
#if defined(AWS_VALVE_DRIVER_SERVO)
        servo_.write(cfg_.closedAngle);
#else
        digitalWrite(cfg_.pin, cfg_.activeHigh ? LOW : HIGH);
#endif
    } else {
        digitalWrite(cfg_.pin, cfg_.activeHigh ? LOW : HIGH);
    }

    isOpen_ = false;
}

bool ValveActuator::isOpen() const {
    return isOpen_;
}
