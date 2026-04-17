#ifndef VALVE_ACTUATOR_H
#define VALVE_ACTUATOR_H

// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include <Arduino.h>

#if defined(AWS_VALVE_DRIVER_SERVO)
#include <Servo.h>
#endif

/*
 * ValveActuator controls a single irrigation valve output.
 *
 * The controller talks to the valve in terms of open() and close() only.
 * The electrical implementation is selected per build target:
 * - Uno prototype: servo output used on the bench test platform
 * - Production hardware: digital output that drives the MOSFET gate for the
 *   12V micro DC solenoid valve
 *
 * Keeping the interface small makes it straightforward to instantiate multiple
 * ValveActuator objects later when the project grows into a queued, multi-zone
 * system coordinated by a higher-level scheduler.
 */
class ValveActuator {
public:
    enum class DriverType : uint8_t {
        DigitalOutput,
        ServoOutput
    };

    struct Config {
        Config(uint8_t pin,
               DriverType driverType,
               bool activeHigh = true,
               int closedAngle = 0,
               int openAngle   = 90)
            : pin(pin)
            , driverType(driverType)
            , activeHigh(activeHigh)
            , closedAngle(closedAngle)
            , openAngle(openAngle) {
        }

        uint8_t pin;
        DriverType driverType;
        bool activeHigh;
        int closedAngle;
        int openAngle;
    };

    explicit ValveActuator(const Config& cfg);

    void begin();
    void open();
    void close();
    bool isOpen() const;

private:
    Config cfg_;
    bool isOpen_ = false;

#if defined(AWS_VALVE_DRIVER_SERVO)
    Servo servo_;
#endif
};

#endif
