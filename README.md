# Autonomous Firefighting Robot

![Arduino Mega 2560](https://img.shields.io/badge/Arduino-Mega_2560-00878F) ![Embedded C++](https://img.shields.io/badge/firmware-C%2B%2B-00599C) ![Build](https://img.shields.io/badge/Mega_build-passed-2E7D32)

An Arduino Mega 2560 controls a mobile robot that reacts to obstacles and gives suspected flames priority over driving. Five infrared channels select a direction for a pan-tilt water turret. Three ultrasonic sensors guide the chassis between detections.

<img src="assets/images/robot.jpg" width="420" alt="Front view of the red robot chassis with its five-channel sensor board, ultrasonic sensors and elevated water turret">

The project explores how a small controller can coordinate navigation, aiming and a pump using limited sensor data. The main engineering challenge is deciding when a reading is trustworthy enough to move or spray.

> **Educational prototype.** This is not a certified firefighting system. Keep the pump disconnected during initial testing. Never use water on energized electrical equipment or incompatible fire classes. Read the [safety notes](docs/safety_and_power.md) before powering the actuators.

## System architecture

```mermaid
flowchart TD
    IR["5 flame channels"] --> MCU
    US["3 ultrasonic sensors"] --> MCU
    subgraph Mega["Arduino Mega 2560"]
        MCU["Sensor acquisition"] --> Priority{"Peak above 300?"}
        Priority -->|Yes| Aim["Select strongest sector"]
        Priority -->|No| Nav["Compare distances"]
    end
    Nav --> Bridge["L298N + motors"]
    Aim -->|Stop| Bridge
    Aim --> Turret["Pan and tilt"]
    Aim --> Relay["Relay + pump"]
    MCU --> LCD["LCD + serial"]
    Aim --> Alarm["LEDs + buzzer"]
```

## What the firmware does

1. **Start up.** Set the relay HIGH, center the servos and wait three seconds.
2. **Check for a flame.** Read A4 through A0. A maximum above 300 stops the chassis and starts a 1.2-second alarm. The first matching channel wins a tie.
3. **Aim and spray.** Pan to 170Â°, 135Â°, 90Â°, 45Â° or 10Â° from far left to far right. After 500 ms, pull the relay LOW and sweep tilt between 70Â° and 110Â°. The 18 steps include 900 ms of delays. Set the relay HIGH and wait one second before sampling again.
4. **Navigate when the reading is clear.** Center the turret. If the front distance is 1â€“35 cm, reverse for 200 ms and pivot for 400 ms toward the larger side reading. Ties favor right. Otherwise drive forward.

The [operational flowchart](docs/system_architecture.md) shows the complete loop. See [navigation pseudocode](docs/navigation_algorithm.md) and [flame detection and calibration](docs/flame_detection.md) for the decision rules.

## Hardware

| Component | Role |
| --- | --- |
| Arduino Mega 2560 | Embedded C++ controller |
| Five-channel analog flame array | Horizontal sector selection |
| Three ultrasonic modules | Front and side range measurements |
| L298N, DC motors and chassis | Forward, reverse and pivot motion |
| Two servos and nozzle | Pan aiming and fixed tilt sweep |
| Relay and water pump | Switched water delivery |
| Parallel 16Ã—2 LCD, two LEDs + buzzer | Status and alarm outputs |

Use the [pin map](hardware/pin_mapping.md) and [wiring checks](hardware/wiring.md) for the final sketch. Verify actual module ratings and connections before connecting power.

## Build and upload

Install Arduino IDE 2 or Arduino CLI, the Arduino AVR Boards package and the Servo and LiquidCrystal libraries. The [build record](docs/testing.md) lists the tested versions.

<details>
<summary>Arduino CLI installation and build commands</summary>

Run from the repository root with Arduino CLI installed.

```sh
arduino-cli core update-index
arduino-cli core install arduino:avr
arduino-cli lib install Servo LiquidCrystal
arduino-cli compile --fqbn arduino:avr:mega firmware/firefighting_robot
arduino-cli board list
```

</details>

1. Disconnect pump power, raise the wheels and secure the turret. Connect the Mega over USB.
2. Open [firefighting_robot.ino](firmware/firefighting_robot/firefighting_robot.ino). Select **Arduino Mega or Mega 2560**, the ATmega2560 processor and the connected port.
3. Verify and upload. The sketch begins autonomous operation after the startup delay. Open the serial monitor at 9600 baud.
4. Follow the [calibration procedure](docs/flame_detection.md#calibration-procedure) and [bench checklist](docs/testing.md#pending-bench-checks) before enabling the pump.

## Validation and limitations

The Mega build passed. A host simulation checked threshold boundaries, all five pan presets, relay sequencing and obstacle turns. Physical performance and extinguishing effectiveness remain unverified.

- **Missing echo.** A front timeout becomes 999 and selects forward motion. Reversing also lacks rear clearance sensing.
- **Blocking control.** The controller cannot interrupt a sweep or a timed turn to act on a new reading. A persistent signal can restart spraying indefinitely.
- **Directional uncertainty.** Infrared intensity gives a coarse horizontal sector. The controller has no measured range or elevation for the flame.
- **Reactive motion.** The robot has no map, heading feedback or deadlock detection.

## Next iteration

The [V2 roadmap](docs/limitations.md) prioritizes independent shutdown, safe handling of missing echoes and non-blocking control. Later work includes calibrated sensing, encoder feedback and improved target localization.

[Engineering presentation and defense questions](docs/viva_questions.md)
