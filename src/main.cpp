// Auto Watering System
// Copyright (c) 2026 Michael Garcia
// michael@mandedesign.studio | https://mandedesign.studio
// License: MIT (See LICENSE)

#include <Arduino.h>

#include "ButtonDebounce.h"
#include "ManualWaterButton.h"
#include "MoistureSensor.h"
#include "StatusLeds.h"
#include "ValveActuator.h"
#include "WateringController.h"

/*
 * main.cpp — hardware wiring and configuration for the auto watering system.
 *
 * This file owns all pin assignments and timing constants. Nothing outside
 * this file should reference raw pin numbers or magic duration values.
 * Module objects are constructed here and handed to WateringController, which
 * owns the runtime logic.
 */

namespace {

#if defined(AWS_TARGET_UNO_PROTOTYPE)
constexpr uint8_t BUTTON_PIN    = 2;   // D2: driven from 74HC14 Schmitt inverter output.
constexpr uint8_t RED_LED_PIN   = 3;   // D3: idle/error indicator, 330 ohm series resistor.
constexpr uint8_t GREEN_LED_PIN = 4;   // D4: watering-active indicator, 330 ohm series resistor.
constexpr uint8_t VALVE_PIN     = 6;   // D6: prototype servo signal for bench testing.
constexpr uint8_t MOISTURE_PIN  = A0;  // A0: analog soil moisture reading.

const ValveActuator::Config VALVE_CFG = {
    VALVE_PIN,
    ValveActuator::DriverType::ServoOutput,
    true,
    0,
    90
};
#elif defined(AWS_TARGET_XIAO_ESP32C3_PRODUCTION)
// Use raw GPIO numbers for the ESP32-C3 production target so the mapping stays
// stable even if a framework update changes or omits Arduino Dn/An aliases.
constexpr uint8_t BUTTON_PIN    = 4;   // XIAO D2 / GPIO4: 74HC14 Schmitt inverter output.
constexpr uint8_t RED_LED_PIN   = 6;   // XIAO D4 / GPIO6: idle/error indicator.
constexpr uint8_t GREEN_LED_PIN = 7;   // XIAO D5 / GPIO7: watering-active indicator.
constexpr uint8_t VALVE_PIN     = 10;  // XIAO D10 / GPIO10: MOSFET gate drive.
constexpr uint8_t MOISTURE_PIN  = 3;   // XIAO A1 / GPIO3: analog soil moisture input.

const ValveActuator::Config VALVE_CFG = {
    VALVE_PIN,
    ValveActuator::DriverType::DigitalOutput,
    true,
    0,
    0
};
#else
#error Unsupported hardware target. Define a PlatformIO build flag for the board variant.
#endif

// Debounce integrator settings. The signal is already hardware-conditioned by
// the 74HC14, so small counts are sufficient. integ_max=4, integ_on=3, integ_off=1.
const ButtonDebounce::Config BUTTON_CFG = {
    4,
    3,
    1
};


const WateringController::Config WATERING_CFG = {
    5000,    //bootDelayMs
    4000,    //autoWaterDurationMs
    5000,    //manualWaterDurationMs
    15000,   //cooldownMs
    500,     //moistureCheckIntervalMs
    450,     //dryThreshold
    /*
     *  dryWhenGreaterOrEqual=true
     *  Set this based on how your sensor behaves:
     *   true  = higher analog value means drier soil
     *   false = lower analog value means drier soil
     *
     *   For most capacitive v1.2 sensors:
     *   dry ≈ higher value, wet ≈ lower value
     */
    true
};

// activeLow = false because the 74HC14 inverts the pull-up/button signal,
// delivering an active-high pulse to the MCU pin.
ManualWaterButton button(BUTTON_PIN, false, BUTTON_CFG);
MoistureSensor sensor(MOISTURE_PIN);
StatusLeds leds(RED_LED_PIN, GREEN_LED_PIN);
ValveActuator valve(VALVE_CFG);
WateringController systemController(button, sensor, leds, valve, WATERING_CFG);

}  // namespace

void setup() {
    Serial.begin(9600);
    // Wait for the USB serial port to enumerate before printing boot messages.
    // On a standard Uno this resolves immediately; on Leonardo-class boards it
    // can take up to a second.
    while (!Serial) {
    }

    button.begin();
    sensor.begin();
    leds.begin();
    valve.begin();
    systemController.begin();
}

void loop() {
    systemController.update();
}
