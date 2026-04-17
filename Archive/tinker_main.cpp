/*
    Auto Watering System - TinkerCAD First Version
    ------------------------------------------------
    Hardware map:
    D2  = manual water button input
    D3  = red LED (idle / not watering)
    D4  = green LED (watering active)
    D6  = servo output (stand-in for valve)
    A0  = capacitive moisture sensor v1.2 analog output

    Design goals:
    - Non-blocking automatic watering
    - Manual button watering overrides auto logic
    - Boot delay after main power is switched on
    - Plain, readable structure for first integration testing
*/

#include <Servo.h>

/* -------------------- Pin Definitions -------------------- */

const int BUTTON_PIN       = 2;
const int RED_LED_PIN      = 3;
const int GREEN_LED_PIN    = 4;
const int ACTUATOR_PIN     = 6;
const int MOISTURE_PIN     = A0;

/* -------------------- Servo Settings -------------------- */
/*
    I use a servo as a stand-in for the real valve.

    CLOSED_ANGLE is the "valve off" position.
    OPEN_ANGLE is the "valve on" position.

*/
const int CLOSED_ANGLE = 0;
const int OPEN_ANGLE   = 90;

/* -------------------- Boot Delay -------------------- */
/*
    This is the startup wait time after power is first applied.

    Why this exists:
    - lets power settle
    - avoids acting immediately on noisy startup readings
    - gives the sensor a moment to stabilize

    5000 = 5 seconds
*/
const unsigned long BOOT_DELAY_MS = 5000;

/* -------------------- Moisture Control -------------------- */
/*
    DRY_THRESHOLD is the moisture decision point.

    You will need to tune this number using the Serial Monitor live readings.
    For many analog sensors:
    - lower numbers may mean wetter
    - higher numbers may mean drier

    Because sensor behavior varies, do not assume this value is final.
    Open Serial Monitor in TinkerCAD or your IDE and watch the sensor values.
    Later, a display and potentiameter can dinamically adjust the watering threashold.
*/
const int DRY_THRESHOLD = 600;

/*
    How long the automatic watering should run each time.
    This is non-blocking, meaning the rest of the program keeps running.
*/
const unsigned long AUTO_WATER_DURATION_MS = 4000;

/*
    How long the manual watering should run each time the button is pressed.
*/
const unsigned long MANUAL_WATER_DURATION_MS = 5000;

/*
    Cooldown time after a watering cycle ends.
    This prevents rapid repeating if the sensor is still near the threshold.
*/
const unsigned long WATER_COOLDOWN_MS = 15000;

/*
    How often to check the moisture sensor.
    We do not need to read it every single loop pass.
*/
const unsigned long MOISTURE_CHECK_INTERVAL_MS = 500;

/* -------------------- Debounce Settings -------------------- */
/*
    Even though I use a hardware debounce conditioning,
    this gives software redundancy.

    DEBOUNCE_MS is the amount of time the button signal must remain stable
    before the program accepts the change as real.

    Because I use a RC network with diode feeding a CD40106 inverting Schmitt trigger, the timing is tiny.
    I'm only trying to catch stray noise that may get introduced to the circuit.
*/
const unsigned long DEBOUNCE_MS = 5;

/*
    Set this to true if your button line reads LOW when pressed.
    Set this to false if your button line reads HIGH when pressed.

    Since my button path is RC + pullup + 74HC14 (NOT inverter), the final logic level
    is HIGH whent the button is pressed.

    Start with false. If the button acts backwards, change it to true.
*/
const bool BUTTON_ACTIVE_LOW = false;

/* -------------------- State Variables -------------------- */

Servo valveServo;

/*
    bootComplete:
    false while the startup delay is still running
    true once normal operation is allowed
*/
bool bootComplete = false;

/*
    wateringActive:
    true while a watering cycle is running
*/
bool wateringActive = false;

/*
    manualOverrideActive:
    true only when the current watering cycle came from the button
    This lets manual action take priority over auto logic.
*/
bool manualOverrideActive = false;

/*
    wateringStartTime:
    stores the millis() time when watering started
*/
unsigned long wateringStartTime = 0;

/*
    lastWaterEndTime:
    stores when the most recent watering cycle ended
    used for cooldown timing
*/
unsigned long lastWaterEndTime = 0;

/*
    lastMoistureCheckTime:
    controls how often we sample the moisture sensor
*/
unsigned long lastMoistureCheckTime = 0;

/*
    bootStartTime:
    stores when the Arduino first started
*/
unsigned long bootStartTime = 0;

/* -------------------- Button Debounce Variables -------------------- */
/*
    rawButtonReading:
    the immediate pin read before debounce logic

    stableButtonState:
    the accepted, debounced button state

    lastButtonReading:
    the previous raw reading

    lastDebounceTime:
    the last moment the raw reading changed
*/
bool rawButtonReading = false;
bool stableButtonState = false;
bool lastButtonReading = false;
unsigned long lastDebounceTime = 0;

/*
    buttonPressedEvent:
    becomes true for one loop pass when a new valid button press happens
    This is called an "edge event". It means:
    "the button was just pressed now"
    not "the button is being held forever"
*/
bool buttonPressedEvent = false;

/* -------------------- Function Declarations -------------------- */

void updateBootDelay(unsigned long now);
void updateButton(unsigned long now);
bool readButtonPressedRaw();
void updateMoistureAndAutoLogic(unsigned long now);
void startWatering(bool manualRequest, unsigned long now);
void stopWatering(unsigned long now);
bool isCooldownComplete(unsigned long now);
void updateWateringState(unsigned long now);
void updateOutputs();
void printDebug(unsigned long now, int moistureValue);

/* -------------------- Setup -------------------- */

void setup()
{
    pinMode(BUTTON_PIN, INPUT);
    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(GREEN_LED_PIN, OUTPUT);

    valveServo.attach(ACTUATOR_PIN);
    valveServo.write(CLOSED_ANGLE);

    Serial.begin(9600);

    bootStartTime = millis();

    /*
        Start in idle-safe output state.
        Red LED on, green off, valve closed.
    */
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);

    Serial.println("System booting...");
}

/* -------------------- Main Loop -------------------- */

void loop()
{
    unsigned long now = millis();

    /*
        Step 1:
        Hold the system in startup delay until boot is complete.
        This is non-blocking. The program keeps running,
        but normal watering logic is not allowed yet.
    */
    updateBootDelay(now);

    /*
        Step 2:
        Always update the button logic.
        That way manual control is ready as soon as boot completes.
    */
    updateButton(now);

    /*
        Step 3:
        If boot is not complete yet, keep the outputs in safe idle state
        and leave early.
    */
    if (!bootComplete)
    {
        updateOutputs();
        return;
    }

    /*
        Step 4:
        If the button was just pressed, manual watering starts immediately.
        Manual watering overrides auto behavior.
    */
    if (buttonPressedEvent)
    {
        startWatering(true, now);
    }

    /*
        Step 5:
        Update the automatic watering logic.
        This checks the moisture sensor on a timed interval.
    */
    updateMoistureAndAutoLogic(now);

    /*
        Step 6:
        If a watering cycle is running, stop it when its time is done.
    */
    updateWateringState(now);

    /*
        Step 7:
        Set LEDs and actuator to match the current state.
    */
    updateOutputs();
}

/* -------------------- Boot Delay Logic -------------------- */

void updateBootDelay(unsigned long now)
{
    if (bootComplete)
    {
        return;
    }

    if (now - bootStartTime >= BOOT_DELAY_MS)
    {
        bootComplete = true;
        Serial.println("Boot delay complete. Normal operation started.");
    }
}

/* -------------------- Button Logic -------------------- */

void updateButton(unsigned long now)
{
    /*
        Clear the one-shot press event at the start of each loop.
        If a real new press is detected below, this will be set true again.
    */
    buttonPressedEvent = false;

    /*
        Read the raw current button state.
        This is before debounce filtering.
    */
    rawButtonReading = readButtonPressedRaw();

    /*
        If the raw reading changed, restart the debounce timer.
        This means:
        "I saw movement on the line, now wait and see if it settles."
    */
    if (rawButtonReading != lastButtonReading)
    {
        lastDebounceTime = now;
        lastButtonReading = rawButtonReading;
    }

    /*
        Only accept the new state if it stayed unchanged long enough.
        This is the heart of debounce timing.
    */
    if (now - lastDebounceTime >= DEBOUNCE_MS)
    {
        /*
            If the stable state is changing now,
            accept it as the new real button state.
        */
        if (stableButtonState != rawButtonReading)
        {
            stableButtonState = rawButtonReading;

            /*
                OPnly create an event on the press edge.
                Not on release.
            */
            if (stableButtonState)
            {
                buttonPressedEvent = true;
                Serial.println("Manual button press accepted.");
            }
        }
    }
}

/*
    Returns true when the button is considered pressed.

    Why this helper function exists:
    It lets you flip one setting above if the hardware logic is inverted,
    without rewriting the rest of the button code.
*/
bool readButtonPressedRaw()
{
    int pinState = digitalRead(BUTTON_PIN);

    if (BUTTON_ACTIVE_LOW)
    {
        return (pinState == LOW);
    }
    else
    {
        return (pinState == HIGH);
    }
}

/* -------------------- Moisture + Auto Logic -------------------- */

void updateMoistureAndAutoLogic(unsigned long now)
{
    /*
        Do not start a new auto cycle if manual override is already active.
        Manual control wins.
    */
    if (manualOverrideActive)
    {
        return;
    }

    /*
        Do not start a new cycle if we are already watering.
    */
    if (wateringActive)
    {
        return;
    }

    /*
        Respect the cooldown after watering.
    */
    if (!isCooldownComplete(now))
    {
        return;
    }

    /*
        Only check the sensor on a timed interval.
        This avoids unnecessary repeated reads.
    */
    if (now - lastMoistureCheckTime < MOISTURE_CHECK_INTERVAL_MS)
    {
        return;
    }

    lastMoistureCheckTime = now;

    int moistureValue = analogRead(MOISTURE_PIN);
    printDebug(now, moistureValue);

    /*
        Automatic watering decision:
        if the value is at or above the dry threshold, start watering.

        If the sensor proves to behave the opposite way,
        simply reverse this comparison.
    */
    if (moistureValue >= DRY_THRESHOLD)
    {
        Serial.println("Soil is dry enough to trigger automatic watering.");
        startWatering(false, now);
    }
}

/* -------------------- Start / Stop Watering -------------------- */

void startWatering(bool manualRequest, unsigned long now)
{
    /*
        Start watering immediately.
        If already watering, we allow manual request to take control.
    */

    wateringActive = true;
    manualOverrideActive = manualRequest;
    wateringStartTime = now;

    if (manualRequest)
    {
        Serial.println("Manual watering started.");
    }
    else
    {
        Serial.println("Automatic watering started.");
    }
}

void stopWatering(unsigned long now)
{
    wateringActive = false;
    manualOverrideActive = false;
    lastWaterEndTime = now;

    Serial.println("Watering stopped. Cooldown started.");
}

/* -------------------- Timing Helpers -------------------- */

bool isCooldownComplete(unsigned long now)
{
    /*
        If no watering has happened yet, allow operation immediately.
    */
    if (lastWaterEndTime == 0)
    {
        return true;
    }

    return (now - lastWaterEndTime >= WATER_COOLDOWN_MS);
}

void updateWateringState(unsigned long now)
{
    if (!wateringActive)
    {
        return;
    }

    /*
        Manual and auto use different run times.
    */
    unsigned long activeDuration;

    if (manualOverrideActive)
    {
        activeDuration = MANUAL_WATER_DURATION_MS;
    }
    else
    {
        activeDuration = AUTO_WATER_DURATION_MS;
    }

    /*
        Stop the current watering cycle once its run time is complete.
    */
    if (now - wateringStartTime >= activeDuration)
    {
        stopWatering(now);
    }
}

/* -------------------- Output Control -------------------- */

void updateOutputs()
{
    if (wateringActive)
    {
        /*
            Watering state:
            - green LED on
            - red LED off
            - servo moved to open position
        */
        digitalWrite(RED_LED_PIN, LOW);
        digitalWrite(GREEN_LED_PIN, HIGH);
        valveServo.write(OPEN_ANGLE);
    }
    else
    {
        /*
            Idle state:
            - red LED on
            - green LED off
            - servo moved to closed position
        */
        digitalWrite(RED_LED_PIN, HIGH);
        digitalWrite(GREEN_LED_PIN, LOW);
        valveServo.write(CLOSED_ANGLE);
    }
}

/* -------------------- Debug Output -------------------- */

void printDebug(unsigned long now, int moistureValue)
{
    /*
        This prints useful values to the Serial Monitor.

        Why this matters:
        - helps you find the right dry threshold
        - helps verify sensor direction
        - shows when the system is watering or idle
    */

    Serial.print("Time(ms): ");
    Serial.print(now);

    Serial.print(" | Moisture: ");
    Serial.print(moistureValue);

    Serial.print(" | Threshold: ");
    Serial.print(DRY_THRESHOLD);

    Serial.print(" | Watering: ");
    Serial.print(wateringActive ? "YES" : "NO");

    Serial.print(" | Mode: ");
    if (manualOverrideActive)
    {
        Serial.println("MANUAL");
    }
    else
    {
        Serial.println("AUTO/IDLE");
    }
}