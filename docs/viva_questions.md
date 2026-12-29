# Engineering presentation

## 1. Architecture and data flow

The Mega samples five analog channels first. A high reading sends the controller to the alarm and turret sequence. Otherwise the robot ranges three directions and commands the two motor channels. The display and serial output report selected actions.

## 2. Navigation

A front reading from 1 to 35 cm initiates a stop, short reverse and timed pivot toward the larger side reading. A tie selects right. The controller measures neither turn angle nor distance traveled.

## 3. Flame localization and aiming

The highest reading above 300 selects one of five pan angles. The chassis stops. The turret sweeps a fixed vertical range while the pump runs. A fresh sample after the pause determines whether to repeat.

## 4. Relay safety and power

D4 LOW requests pump operation. HIGH requests shutdown. A normal cycle includes 900 ms of sweep delays. Verify the relay during reset and isolate actuator power from logic. An independent cutoff would protect against a stalled controller.

## 5. Failure modes and improvements

Missing echoes, reflections and ambient infrared can produce incorrect decisions. Prioritize safe handling of unknown distance, non-blocking sensor checks and independent shutdown.

## 6. Technical defense

**Can the robot escape every dead end?** No. It has no path history or progress estimate. Two similar obstacles can cause repeated turns. Encoders and heading history could identify repeated maneuvers and trigger a bounded recovery.

**How accurately does it locate a flame?** The code selects a sector. Intensity alone cannot distinguish source strength from range. The horizontal array supplies no independent elevation estimate. The fixed tilt sweep adds coverage without providing a height measurement.

**Why might the pump trigger a reset, and how would you diagnose it?** Startup current can pull down the logic supply and switching can inject transients. Scope the supply and relay signal during switching. Verify separate regulated supplies, return routing, suppression and a hardware default-off path.
