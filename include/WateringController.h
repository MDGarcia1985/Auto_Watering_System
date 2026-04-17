#ifndef WATERING_CONTROLLER_H
#define WATERING_CONTROLLER_H

// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include <Arduino.h>

#include "ManualWaterButton.h"
#include "MoistureSensor.h"
#include "StatusLeds.h"
#include "ValveActuator.h"

/*
 * WateringController — top-level state machine for the watering system.
 *
 * State flow:
 *   BootDelay → Idle → WateringAuto → Cooldown → Idle ...
 *                    └→ WateringManual → Idle (no cooldown after manual)
 *
 * The manual button can interrupt an automatic watering cycle and extend it
 * under manual duration rules. The button is also honoured during Cooldown,
 * bypassing the remaining cooldown wait.
 *
 * All timing is based on millis() and is therefore non-blocking. update()
 * must be called on every loop() iteration for timing to remain accurate.
 */
class WateringController {
public:
    enum class State {
        BootDelay,
        Idle,
        WateringAuto,
        WateringManual,
        Cooldown
    };

    struct Config {
        unsigned long bootDelayMs;             // How long to wait after power-up before entering Idle.
        unsigned long autoWaterDurationMs;     // How long an automatic moisture-triggered watering cycle runs.
        unsigned long manualWaterDurationMs;   // How long a button-triggered watering cycle runs.
        unsigned long cooldownMs;              // Minimum time between the end of an auto cycle and the next auto trigger.
        unsigned long moistureCheckIntervalMs; // How often the moisture sensor is sampled while Idle.
        int dryThreshold;                      // ADC reading that marks the soil as dry enough to water.
        bool dryWhenGreaterOrEqual;            // True if higher ADC values mean drier soil (resistive sensor).
                                               // False if lower ADC values mean drier soil (capacitive sensor).
    };

    WateringController(
        ManualWaterButton& button,
        MoistureSensor& sensor,
        StatusLeds& leds,
        ValveActuator& valve,
        const Config& cfg);

    void begin();
    void update();

private:
    void updateBootDelay(unsigned long now);
    void updateIdle(unsigned long now);
    void updateWatering(unsigned long now, bool manualMode);
    void updateCooldown(unsigned long now);
    void startWatering(unsigned long now, bool manual);
    void stopWatering(unsigned long now);
    bool isDry(int moistureValue) const;
    void updateOutputs();
    void printMoistureDebug(unsigned long now, int moistureValue);

    ManualWaterButton& button_;
    MoistureSensor& sensor_;
    StatusLeds& leds_;
    ValveActuator& valve_;
    Config cfg_;

    State state_ = State::BootDelay;
    unsigned long bootStartTime_ = 0;
    unsigned long wateringStartTime_ = 0;
    unsigned long lastWaterEndTime_ = 0;
    unsigned long lastMoistureCheckTime_ = 0;
    int lastMoistureValue_ = 0;
};

#endif
