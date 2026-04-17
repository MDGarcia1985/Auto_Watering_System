// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include "WateringController.h"

WateringController::WateringController(
    ManualWaterButton& button,
    MoistureSensor& sensor,
    StatusLeds& leds,
    ValveActuator& valve,
    const Config& cfg)
    : button_(button), sensor_(sensor), leds_(leds), valve_(valve), cfg_(cfg) {
}

void WateringController::begin() {
    bootStartTime_ = millis();
    lastMoistureCheckTime_ = millis();
    state_ = State::BootDelay;

    leds_.showIdle();
    valve_.close();

    Serial.println("=== Watering System Booting ===");
}

void WateringController::update() {
    unsigned long now = millis();

    button_.update();

    switch (state_) {
        case State::BootDelay:
            updateBootDelay(now);
            break;
        case State::Idle:
            updateIdle(now);
            break;
        case State::WateringAuto:
            updateWatering(now, false);
            break;
        case State::WateringManual:
            updateWatering(now, true);
            break;
        case State::Cooldown:
            updateCooldown(now);
            break;
    }

    updateOutputs();
}

void WateringController::updateBootDelay(unsigned long now) {
    if (now - bootStartTime_ >= cfg_.bootDelayMs) {
        state_ = State::Idle;
        Serial.println("Boot delay complete -> Entering Idle");
    }
}

void WateringController::updateIdle(unsigned long now) {
    if (button_.wasPressed()) {
        startWatering(now, true);
        return;
    }

    if (now - lastMoistureCheckTime_ >= cfg_.moistureCheckIntervalMs) {
        lastMoistureCheckTime_ = now;
        lastMoistureValue_ = sensor_.read();

        printMoistureDebug(now, lastMoistureValue_);

        if (isDry(lastMoistureValue_)) {
            startWatering(now, false);
        }
    }
}

void WateringController::updateWatering(unsigned long now, bool manualMode) {
    // Allow the manual button to upgrade an automatic cycle to a manual one.
    // This resets the watering timer so the full manual duration is granted
    // from the moment the button is pressed, not from when auto watering began.
    if (!manualMode && button_.wasPressed()) {
        state_ = State::WateringManual;
        wateringStartTime_ = now;
        Serial.println("Manual override during auto watering");
        return;
    }

    unsigned long runTime = manualMode
        ? cfg_.manualWaterDurationMs
        : cfg_.autoWaterDurationMs;

    if (now - wateringStartTime_ >= runTime) {
        stopWatering(now);
    }
}

void WateringController::updateCooldown(unsigned long now) {
    if (button_.wasPressed()) {
        startWatering(now, true);
        return;
    }

    if (now - lastWaterEndTime_ >= cfg_.cooldownMs) {
        state_ = State::Idle;
        Serial.println("Cooldown finished -> Back to Idle");
    }
}

void WateringController::startWatering(unsigned long now, bool manual) {
    wateringStartTime_ = now;
    state_ = manual ? State::WateringManual : State::WateringAuto;
    Serial.println(manual ? "Manual watering started" : "Automatic watering started");
}

void WateringController::stopWatering(unsigned long now) {
    lastWaterEndTime_ = now;
    state_ = State::Cooldown;
    Serial.println("Watering cycle ended -> Cooldown started");
}

bool WateringController::isDry(int moistureValue) const {
    // The comparison direction is configurable because resistive and capacitive
    // sensors have opposite output polarities. Resistive sensors read higher
    // when dry; capacitive sensors read lower when dry.
    if (cfg_.dryWhenGreaterOrEqual) {
        return moistureValue >= cfg_.dryThreshold;
    }

    return moistureValue <= cfg_.dryThreshold;
}

void WateringController::updateOutputs() {
    // Outputs are driven from state rather than from individual transition
    // points so there is one authoritative place that defines what each state
    // looks like on the hardware. This prevents outputs from drifting out of
    // sync if a new transition path is added later.
    switch (state_) {
        case State::BootDelay:
        case State::Idle:
        case State::Cooldown:
            leds_.showIdle();
            valve_.close();
            break;

        case State::WateringAuto:
        case State::WateringManual:
            leds_.showWatering();
            valve_.open();
            break;
    }
}

void WateringController::printMoistureDebug(unsigned long now, int moistureValue) {
    Serial.print("Time: ");
    Serial.print(now);
    Serial.print(" | Moisture: ");
    Serial.print(moistureValue);
    Serial.print(" | Threshold: ");
    Serial.print(cfg_.dryThreshold);
    Serial.print(" | Dry: ");
    Serial.println(isDry(moistureValue) ? "YES" : "NO");
}
