# Autonomous Firefighting Robot

![Arduino Mega 2560](https://img.shields.io/badge/Arduino-Mega_2560-00878F) ![Embedded C++](https://img.shields.io/badge/firmware-C%2B%2B-00599C) ![Build](https://img.shields.io/badge/Mega_build-passed-2E7D32)

An Arduino Mega 2560 controls a mobile robot that reacts to obstacles and gives suspected flames priority over driving. Five infrared channels select a direction for a pan-tilt water turret. Three ultrasonic sensors guide the chassis between detections.

<img src="assets/images/robot.jpg" width="350" alt="Front view of the red robot chassis with its five-channel sensor board, ultrasonic sensors and elevated water turret">
<img src="assets/images/left-profile.jpg" width="450" alt="Side view showing the water tank, tubing and turret">

<details>
<summary>More views of the robot</summary>

<img src="assets/images/front.jpg" width="260" alt="Robot front view">
<img src="assets/images/front-quarter.jpg" width="260" alt="Robot front quarter view">
<img src="assets/images/front-angle.jpg" width="260" alt="Robot front angle view">
<img src="assets/images/right-profile.jpg" width="260" alt="Robot right profile view">
<img src="assets/images/overhead.jpg" width="260" alt="Robot overhead view">
<img src="assets/images/front-low.jpg" width="260" alt="Robot front low view">
<img src="assets/images/front-detail.jpg" width="260" alt="Robot front detail view">
<img src="assets/images/turret-angle.jpg" width="260" alt="Robot turret angle view">

</details>

The project explores how a small controller can coordinate navigation, aiming and a pump using limited sensor data. The main engineering challenge is deciding when a reading is trustworthy enough to move or spray.

> **Educational prototype.** This is not a certified firefighting system. Keep the pump disconnected during initial testing. Never use water on energized electrical equipment or incompatible fire classes. Read the [safety notes](docs/safety_and_power.md) before powering the actuators.

## System architecture

The Mega reads the flame array first. A peak above 300 stops the chassis and starts the alarm and spray sequence. Only the navigation branch reads the ultrasonic sensors.

```mermaid
flowchart TD
    subgraph Sensors["Sensor layer"]
        FLAME["5 analog flame channels"]
        US["3 ultrasonic sensors"]
    end

    subgraph MCU["Arduino Mega 2560"]
        ACQ["Read flame array"] --> CHK{"Peak > 300?"}
        CHK -->|Yes| AIM["Stop and select strongest sector"]
        CHK -->|No| RANGE["Read front, left and right"]
        RANGE --> NAV["Compare distances and select motion"]
    end

    subgraph Outputs["Actuation and feedback"]
        DRV["L298N + DC motors"]
        TURRET["Pan and tilt servos"]
        PUMP["Active-low pump relay"]
        SIGNALS["LEDs + buzzer"]
        UI["16x2 LCD + serial"]
    end

    FLAME --> ACQ
    US --> RANGE
    AIM -->|Stop| DRV
    AIM --> TURRET
    AIM --> PUMP
    AIM --> SIGNALS
    AIM --> UI
    NAV --> DRV
    NAV -->|Center| TURRET
```

<details>
<summary>Proposed V2 architecture with obstacle priority and independent pump protection</summary>

This design would check clearance before approaching a target. It requires new firmware and verified power hardware. The current sketch has no approach mode, range check before spraying or independent pump cutoff.

```mermaid
flowchart TD
    subgraph Sensors["Sensor layer"]
        FLAME["5-channel flame array"]
        US["3 ultrasonic sensors"]
    end

    subgraph MCU["Arduino Mega 2560"]
        ACQ["Acquire sensor readings"] --> SAFE{"Front clearance valid?"}
        SAFE -->|No| STOP["Stop and inhibit pump"]
        SAFE -->|Yes| CHK{"Flame peak > 300?"}
        CHK -->|No| NAV["Compare distances and turn"]
        CHK -->|Yes| FLM["Select sector and check target range"]
        FLM --> STATE["Approach, extinguish or stop"]
        NAV --> STATE
        STOP --> STATE
    end

    subgraph Actuators["Actuation and feedback"]
        DRV["L298N + motors"]
        TURRET["Pan and tilt"]
        PUMP["Relay + pump"]
        SIGNALS["LEDs + buzzer"]
        UI["LCD + serial"]
    end

    FLAME --> ACQ
    US --> ACQ
    STATE --> DRV
    STATE --> TURRET
    STATE --> PUMP
    STATE --> SIGNALS
    STATE --> UI

    subgraph Power["Proposed power and protection"]
        BAT["Battery pack"]
        REG["Regulated logic supply"]
        AUX["Separate servo supply"]
        CUT["Default-off circuit and independent cutoff"]
        ISO["Flyback protection and decoupling"]
    end

    BAT --> REG
    BAT --> AUX
    BAT --> CUT
    BAT -.-> DRV
    REG -.-> MCU
    REG -.-> Sensors
    AUX -.-> TURRET
    CUT -.-> PUMP
    ISO -.-> PUMP
    ISO -.-> DRV
```

Dashed lines show power or protection connections. Use a common signal reference for non-isolated circuits. See [power and safety](docs/safety_and_power.md) for design checks.

</details>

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



## Next iteration

The [V2 roadmap](docs/limitations.md) prioritizes independent shutdown, safe handling of missing echoes and non-blocking control. Later work includes calibrated sensing, encoder feedback and improved target localization.

[Engineering presentation and defense questions](docs/viva_questions.md)
