# Build and validation

## Completed checks

Arduino CLI 1.6.1 compiled the [portfolio sketch](../firmware/firefighting_robot/firefighting_robot.ino) for `arduino:avr:mega` with Arduino AVR Boards 1.8.7, Servo 1.3.0 and LiquidCrystal 1.0.7. The build passed with four unused-parameter warnings in the AVR core's `new.cpp`.

| Resource | Used | Available |
| --- | ---: | ---: |
| Flash | 9,198 bytes | 253,952 bytes |
| Global SRAM | 679 bytes | 8,192 bytes |

The remaining 7,513 bytes of SRAM must accommodate runtime allocations and the stack. The build report does not measure peak stack usage.

A temporary C++ harness compiled the sketch with mock Arduino functions. It supplied ADC values and echo widths and recorded commanded outputs and delay arguments. The checks below passed on the host. They do not establish physical timing, sensor accuracy or suppression performance.

| Input | Observed command |
| --- | --- |
| Startup | Relay HIGH and pan 90Â° |
| One channel at 301, others zero, repeated for each channel | Corresponding pan preset, no ranging, relay LOW then HIGH, 18 tilt writes |
| Both outer channels at 800, two loops | Far left wins and suppression repeats |
| Maximum 300, front echo 2,200 Âµs | Forward, centered turret, no pump command |
| Missing front echo or 10 Âµs pulse | Forward, a hazardous response |
| Front 2,100 Âµs, left 2,000 Âµs, right 1,000 Âµs | Stop, reverse, stop, pivot left, stop |
| Same front and left, right equal to left or missing | Pivot right after reversing |

## Pending bench checks

- [ ] With the pump disconnected, scope D4 at startup, reset and during a simulated trigger. Verify relay polarity and actual on-time.
- [ ] Compare measured distances against known targets at the front and sides. Test angled surfaces, missing echoes and cross-talk.
- [ ] Check the [flame calibration procedure](flame_detection.md) under varied lighting. Verify the turret limits and nozzle direction.
- [ ] With wheels lifted, confirm forward, reverse, pivot and stop commands. Measure stopping distance and turn angle in a controlled area.
- [ ] Measure supply sag, current peaks and driver temperature. Verify independent actuator shutdown and water isolation before any pump test.

No physical test or upload was performed for this review.
