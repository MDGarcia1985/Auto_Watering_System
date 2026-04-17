#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h>

#include "ButtonDebounce.h"
#include "ManualWaterButton.h"
#include "MoistureSensor.h"
#include "StatusLeds.h"
#include "ValveActuator.h"
#include "WateringController.h"

extern const uint8_t BUTTON_PIN;
extern const uint8_t RED_LED_PIN;
extern const uint8_t GREEN_LED_PIN;
extern const uint8_t VALVE_PIN;
extern const uint8_t MOISTURE_PIN;

extern const int VALVE_CLOSED_ANGLE;
extern const int VALVE_OPEN_ANGLE;

extern const ButtonDebounce::Config buttonCfg;
extern const WateringController::Config wateringCfg;

extern ManualWaterButton button;
extern MoistureSensor sensor;
extern StatusLeds leds;
extern ValveActuator valve;
extern WateringController systemController;

void setup();
void loop();

#endif
