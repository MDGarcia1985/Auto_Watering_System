# Auto Watering System

Automatic watering controller with two hardware targets:

- Arduino Uno prototype build for bench testing with a servo-driven valve surrogate
- Seeed Studio XIAO ESP32-C3 production build for the final MOSFET-switched 12V solenoid valve hardware

The codebase is split into small device-oriented modules so the moisture sensor, button input, status LEDs, valve output, and top-level control logic can evolve independently.

## Netlist

```text
Arduino Uno Prototype
  D2  <- 74HC14 6_OUT (manual water button signal)
  D3  -> Red LED -> 330R -> GND
  D4  -> Green LED -> 330R -> GND
  D6  -> Servo signal for bench-test valve actuator
  A0  <- Soil moisture sensor analog output
  5V  -> logic rail, sensor supply, 74HC14 VCC
  GND -> common ground

Seeed Studio XIAO ESP32-C3 Production
  D2  <- 74HC14 6_OUT (manual water button signal)
  D4  -> Red LED -> 330R -> GND
  D5  -> Green LED -> 330R -> GND
  D10 -> 100R -> RFP30N06LE gate
  A1  <- Soil moisture sensor analog output
  5V  -> logic rail, sensor supply, 74HC14 VCC
  GND -> common ground

Manual Button Debounce Front-End
  5V -> 10K pull-up -> switch node
  switch node -> pushbutton -> GND
  switch node -> 1uF electrolytic -> GND
  switch node -> 1N4148 steering diode network
  switch node -> 74HC14 6_IN
  74HC14 6_OUT -> Arduino D2
  74HC14 VCC -> 0.1uF ceramic -> GND

Valve Driver
  XIAO D10 -> 100R -> RFP30N06LE gate
  RFP30N06LE gate -> 10K -> GND
  RFP30N06LE source -> GND
  RFP30N06LE drain -> solenoid low side
  +12V -> 0.125 inch micro DC solenoid valve high side
  solenoid terminals -> flyback diode across coil
  +12V -> 1.3 LPM diaphragm pump
  pump return -> switched power stage / system ground
  +12V rail -> 100uF electrolytic -> GND
  +12V rail -> 0.1uF ceramic -> GND

Optional Future Input
  10K potentiometer wiper -> free analog input such as A1
```

## Architecture

The runtime is organized around a polling controller in [src/main.cpp](src/main.cpp) and [src/WateringController.cpp](src/WateringController.cpp).

- `src/main.cpp` wires together the hardware-facing modules and supplies pin/config constants.
- `WateringController` owns the state machine and decides when to open or close the valve.
- `ManualWaterButton` wraps the digital input and routes it through `ButtonDebounce`.
- `ButtonDebounce` uses an integrator-style debounce filter with configurable on/off thresholds.
- `MoistureSensor` performs analog moisture reads.
- `StatusLeds` shows idle vs watering state.
- `ValveActuator` drives the valve output through the configured actuator interface.

### State Flow

The controller currently moves through five states:

1. `BootDelay`: waits after power-up before normal operation starts.
2. `Idle`: monitors the manual button and periodically samples moisture.
3. `WateringAuto`: runs a timed watering cycle triggered by the moisture threshold.
4. `WateringManual`: runs a timed watering cycle triggered by the manual button.
5. `Cooldown`: enforces a delay before the next automatic cycle.

The default configuration in [src/main.cpp](src/main.cpp) is:

- Boot delay: `5000 ms`
- Auto watering duration: `4000 ms`
- Manual watering duration: `5000 ms`
- Cooldown: `15000 ms`
- Moisture sample interval: `500 ms`
- Dry threshold: `450`
- Dry comparison mode: `moisture >= threshold`

## Pin Mapping

The active pin assignments in [src/main.cpp](src/main.cpp) are split by build target:

### Arduino Uno Prototype

| Signal | Arduino Pin | Notes |
| --- | --- | --- |
| Manual water button input | `D2` | Driven from external debounce hardware through a `74HC14` Schmitt inverter |
| Red status LED | `D3` | `330 ohm` series resistor |
| Green status LED | `D4` | `330 ohm` series resistor |
| Valve control output | `D6` | Servo signal used by the bench-test prototype actuator |
| Moisture sensor input | `A0` | Analog soil moisture reading |

### Seeed Studio XIAO ESP32-C3 Production

| Signal | XIAO Pin | Notes |
| --- | --- | --- |
| Manual water button input | `D2` | Driven from external debounce hardware through a `74HC14` Schmitt inverter |
| Red status LED | `D4` | `330 ohm` series resistor |
| Green status LED | `D5` | `330 ohm` series resistor |
| Valve control output | `D10` | Drives an `RFP30N06LE` gate through `100 ohm`, with `10K ohm` gate pulldown |
| Moisture sensor input | `A1` | Analog soil moisture reading chosen to avoid ESP32-C3 boot strap pins |
| Optional threshold adjustment | Another free analog pin | Reserved idea for a future analog tuning input |

## Hardware Notes

### Manual Button Debounce

The manual button uses a hardware debounce network based on the approach described by Jack Ganssle:

- Reference: <https://www.ganssle.com/debouncing-pt2.htm>
- Pull-up resistor: `10K ohm`
- RC timing network: `10K ohm + 1 uF` electrolytic capacitor to ground, about `10 ms`
- Steering diode: `1N4148`
- Logic cleanup stage: feeds `6_IN` on a `74HC14` Schmitt inverter before the MCU input
- Decoupling for the inverter IC: `0.1 uF` ceramic capacitor placed close to `VCC -> GND`

This means the software debounce in [include/ButtonDebounce.h](include/ButtonDebounce.h) and [src/ButtonDebounce.cpp](src/ButtonDebounce.cpp) is working on top of an already conditioned digital signal.

### Valve Drive

The valve driver hardware is described as:

- `RFP30N06LE` logic-level N-MOSFET for switching
- `100 ohm` resistor between XIAO `D10` and MOSFET gate
- `10K ohm` resistor from gate to ground
- `12V` 0.125 inch micro DC solenoid valve
- Flyback diode across the solenoid terminals
- `12V` diaphragm pump rated for `1.3 LPM`
- Supply decoupling near the JST power connector: `100 uF` electrolytic to ground
- High-frequency decoupling near the JST power connector: `0.1 uF` ceramic to ground

### Scaling Notes

- The actuator abstraction now separates prototype and production valve drive methods behind the same `open()` and `close()` API.
- Future multi-zone support should be handled by a scheduler that serializes pump demand so only safe valve combinations run at once.
- A FreeRTOS-backed queue is a reasonable next step when adding valves in series because pump sharing is a system-level scheduling concern rather than a single-valve driver concern.

## Build And Run

This repository includes PlatformIO environments for both supported boards in [platformio.ini](platformio.ini):

- `env:uno`
- `env:seeed_xiao_esp32c3`

### Intended workflow

1. Install PlatformIO Core or use the PlatformIO IDE extension.
2. Open the repository root.
3. Build with `pio run -e <environment>`.
4. Upload with `pio run -e <environment> -t upload`.
5. Open the serial monitor with `pio device monitor -b 9600`.

### Source Layout

The PlatformIO build now uses [src/main.cpp](src/main.cpp) as the sketch entrypoint, and the module implementations in `src/` include headers directly from [include](include).

## Repository Layout

- [README.md](README.md): project overview, hardware notes, and setup
- [src/main.cpp](src/main.cpp): PlatformIO entrypoint, top-level wiring, and configuration constants
- [Archive/main.cpp](Archive/main.cpp): archived root-level sketch snapshot kept for reference
- [Archive/main.h](Archive/main.h): archived shared declarations for the legacy root-level sketch
- [include](include): public headers for each module
- [src](src): module implementations
- [DOCS](DOCS): local standards and supporting documentation
- [lib](lib): reserved for private libraries if the project grows beyond the current modules
- [test](test): PlatformIO test area
