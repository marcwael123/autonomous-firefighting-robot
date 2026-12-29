# Reactive navigation

The robot samples front, left and right in that order, only when the flame maximum is at most 300. Each trigger goes LOW for 2 Âµs and HIGH for 10 Âµs. The sketch measures the echo pulse with a 30,000 Âµs timeout. It truncates the round-trip estimate `duration_us Ã— 0.034 / 2` to integer centimeters. A timeout returns 999, a sentinel outside the normal measurement range.

```mermaid
flowchart TD
    A["Read front, left, right"] --> B{"Front in 1â€“35 cm?"}
    B -->|No| C["Forward at PWM 130"]
    B -->|Yes| D["Stop 100 ms, reverse 200 ms, stop 100 ms"]
    D --> E{"Right >= left?"}
    E -->|Yes| R["Pivot right 400 ms"]
    E -->|No| L["Pivot left 400 ms"]
    R --> S["Stop and wait 200 ms"]
    L --> S
    S --> W["Wait 50 ms and return to flame check"]
    C --> W
```

## Pseudocode

```text
front, left, right = read three distances in order
if 0 < front <= 35:
    stop for 100 ms
    reverse for 200 ms
    stop for 100 ms
    pivot toward larger side reading for 400 ms, favoring right on ties
    stop for 200 ms
else:
    drive forward
wait 50 ms
```

The two channels receive PWM 130 for straight travel and 180 for pivots, on a scale of 0â€“255. These are duty commands. Actual speed and turn angle depend on battery voltage, traction and load. A pivot drives the two sides in opposite directions. Stopping sets all four direction inputs LOW while leaving the enable PWM unchanged.

## Failure cases

- A missing front echo or a distance truncated to zero selects forward motion. A missing side echo can outrank a valid opening. Two missing side echoes favor right.
- Side readings precede the reverse maneuver. The robot can turn toward a wall that is now closer. It has no rear measurement or minimum side clearance check.
- At a corner or dead end the same rule runs again. Alternating readings can produce repeated turns. The controller stores no position, path history or progress estimate, so it cannot recognize a deadlock.
- Sequential triggering reduces simultaneous transmissions. The 50 ms delay follows the entire group. Reflections from one sensor can still reach another. Compare individual and grouped measurements before selecting an inter-ping interval.
- The obstacle sequence blocks flame checks for 1,050 ms of delays plus ranging and processing. Three missing echoes can add about 90 ms. A previous drive command remains active during ranging.
