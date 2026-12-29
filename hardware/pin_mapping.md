# Mega 2560 pin map

These assignments come from the final sketch. Verify each connection against the physical robot before powering it. The earlier sketches use different alarm pins.

| Device | Signal order | Mega pins |
| --- | --- | --- |
| L298N channel A | ENA, IN1, IN2 | D10, D9, D8 |
| L298N channel B | ENB, IN3, IN4 | D5, D7, D6 |
| Front ultrasonic | Trigger, echo | D11, D12 |
| Left ultrasonic | Trigger, echo | D22, D23 |
| Right ultrasonic | Trigger, echo | D24, D25 |
| Flame array | Far left, left, center, right, far right | A4, A3, A2, A1, A0 |
| Turret | Pan, tilt | D2, D3 |
| Pump relay | Active-low input | D4 |
| LCD | RS, enable, D4, D5, D6, D7 on display | D53, D51, D49, D47, D45, D43 |
| Alarm | Red LED, blue LED, buzzer | D46, D48, D52 |

Left and right refer to the robot facing forward. The code assumes channel A drives the left side and B the right side. Check motor polarity and sensor order independently. [Wiring checks](wiring.md)
