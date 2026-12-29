# Firmware review and V2 roadmap

## Baseline

The source folder contained six sketches. The portfolio uses the explicitly named final sketch. All originals remain in their source folders. The repository copy replaces the personal LCD greeting with padded text of the same length, clarifies comments and trims trailing whitespace. Pin assignments, thresholds, timing and control logic are preserved.

| Source variant | Detection | Front cutoff | Distinguishing detail |
| --- | --- | ---: | --- |
| April, Servo only | Minimum below 500 | 25 cm | Opposite polarity |
| April, LCD | Maximum above 300 | 35 cm | Comment incorrectly says below |
| May 12 | Maximum above 300 | 35 cm | LCD status |
| May 13a | Maximum above 300 | 20 cm | Alarm updates during waits |
| May 13b | Maximum above 300 | 35 cm | Different LED pins |
| Final | Maximum above 300 | 35 cm | Red D46, blue D48, three alarm cycles |

The sketch groups named pin constants and movement helpers clearly. The main loop mixes display, timing, sensing and actuation. Repeated motor writes and two almost identical pivot branches make changes easy to miss. Fixed thresholds and delays require calibration on the actual chassis. The [navigation](navigation_algorithm.md) and [flame](flame_detection.md) notes explain the resulting failure modes.

## Proposed changes

| Priority | Upgrade | Problem and expected benefit | Effort |
| --- | --- | --- | --- |
| 1 | Hardware stop, relay bias, independent pump timeout, watchdog | A reset or stalled loop can leave outputs unsafe. Cut power independently and require a safe restart. | High |
| 1 | Tank level, dry-run interlock and battery monitoring | Detect low water and low voltage before damaging the pump or losing control. | Medium |
| 1 | Timed states using millis() and asynchronous echo capture | Blocking waits delay hazard detection. Continue monitoring sensors and stop requests during maneuvers. | High |
| 1 | Explicit invalid range state and spaced pings | Missing echoes currently look clear. Stop on uncertain front range and reduce cross-talk. | Medium |
| 2 | Calibrated channels, filtering and hysteresis | Reduce false triggers and rapid threshold switching. Measure the added detection delay. | Medium |
| 2 | Encoders, proportional steering and closed-loop motor speed | Timed turns drift. Use measured travel to improve repeatability, then tune PID if needed. | High |
| 2 | IMU and encoder fusion, progress tracking and rear sensing | Detect repeated turns, wheel slip and blocked exits. Add bounded recovery with a safe stop. | High |
| 2 | Current-rated efficient bridge | Reduce voltage loss and heating. Evaluate a TB6612FNG only if measured stall currents fit its ratings. | Medium |
| 3 | Thermal imaging and calibrated camera geometry | Resolve horizontal and vertical target direction more precisely. Validate against known targets. | High |
| 3 | Telemetry and fault logging | Show raw readings, state transitions and power faults for diagnosis. Keep shutdown local. | Medium |
