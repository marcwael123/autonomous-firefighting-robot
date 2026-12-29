# Control loop and data flow

The [sketch](../firmware/firefighting_robot/firefighting_robot.ino) runs one sequential loop. The diagram describes execution order. The implementation uses branches and blocking waits.

```mermaid
flowchart TD
    Start["Initialize pins, LCD, serial and servos"] --> Wait["Relay HIGH, center turret, wait 3 s"]
    Wait --> Read["Write greeting and read five analog channels"]
    Read --> Test{"Maximum > 300?"}
    Test -->|Yes| Stop["Stop drive, display warning, sound alarm for 1.2 s"]
    Stop --> Aim["Select pan sector and wait 500 ms"]
    Aim --> Spray["Relay LOW and sweep tilt"]
    Spray --> Off["Relay HIGH, silence alarm, wait 1 s"]
    Off --> Read
    Test -->|No| Center["Center both axes"]
    Center --> Range["Read front, left and right"]
    Range --> Nav["Drive forward or reverse and pivot"]
    Nav --> Pause["Wait 50 ms"]
    Pause --> Read
```

The controller reads all five channels before choosing a branch. A detection skips ranging entirely. The pump and alarms share the same blocking sequence, so new sensor values cannot interrupt the sweep. After the one-second pause the next loop makes a fresh decision.

The navigation branch takes three sequential snapshots, then writes motor direction and enable signals. Those outputs persist between calls. The controller has no scheduler, pose estimate or feedback from the turret, motors or pump.

The LCD receives a greeting on row one each loop. The fire branch writes both rows. The normal branch never explicitly clears row two, so the warning can persist. The greeting exceeds 16 characters. Serial at 9600 baud reports startup, detection and relay commands. These messages describe intended actions, not measured outcomes.
