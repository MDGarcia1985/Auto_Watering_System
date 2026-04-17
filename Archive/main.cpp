#include "main.h"

const uint8_t BUTTON_PIN = 2;
const uint8_t RED_LED_PIN = 3;
const uint8_t GREEN_LED_PIN = 4;
const uint8_t VALVE_PIN = 6;
const uint8_t MOISTURE_PIN = A0;

const int VALVE_CLOSED_ANGLE = 0;
const int VALVE_OPEN_ANGLE = 90;

const ButtonDebounce::Config buttonCfg = {
    4,
    3,
    1
};

const WateringController::Config wateringCfg = {
    5000,
    4000,
    5000,
    15000,
    500,
    600,
    true
};

ManualWaterButton button(BUTTON_PIN, false, buttonCfg);
MoistureSensor sensor(MOISTURE_PIN);
StatusLeds leds(RED_LED_PIN, GREEN_LED_PIN);
ValveActuator valve(VALVE_PIN, VALVE_CLOSED_ANGLE, VALVE_OPEN_ANGLE);
WateringController systemController(button, sensor, leds, valve, wateringCfg);

void setup() {
    Serial.begin(9600);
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
