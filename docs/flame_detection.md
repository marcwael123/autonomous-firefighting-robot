# Flame detection and turret aiming

The sketch reads five analog channels once per loop. On the Mega the default 10-bit ADC reports 0â€“1023. The firmware assumes a stronger signal produces a higher count. A maximum **strictly above 300** triggers suppression. A reading of 300 still permits navigation.

| First channel matching the maximum | Analog pin | Pan command |
| --- | --- | --- |
| Far left | A4 | 170Â° |
| Left | A3 | 135Â° |
| Center | A2 | 90Â° |
| Right | A1 | 45Â° |
| Far right | A0 | 10Â° |

The first matching channel wins a tie. The chassis stops in its current orientation. The turret turns toward a preset sector using the reading taken before the alarm. There is no chassis alignment, weighted average, filtering or proportional steering.

## Timing

1. Stop and display the warning. Alternate red and blue LEDs with 900 Hz and 600 Hz tones for three cycles of 200 ms per phase.
2. Command pan and wait 500 ms. The last alarm tone continues during this wait.
3. Pull D4 LOW. Both LEDs light and the buzzer sounds at 900 Hz. Tilt moves from 70Â° to 110Â° and back in 5Â° increments. Both passes include 110Â°, giving 18 waits of 50 ms.
4. Drive D4 HIGH, silence the buzzer and switch off the LEDs. Hold the last aim for one second, then sample again. A persistent signal starts another full cycle. Otherwise the turret returns to 90Â° on both axes.

The 900 ms sweep is a nominal delay budget. The sketch does not sample during it or confirm water flow. A clear reading only means the current maximum is below or equal to the threshold.

## Calibration procedure

Keep the pump disconnected and wheels raised. Use a temporary diagnostic copy to log all five raw values. Record ambient readings under expected lighting, then use a controlled infrared source at known bearings. Verify the channel order, polarity and separation between background and target readings. If the signals overlap, a single threshold cannot reliably separate them. Test the 300 boundary and ties with injected values.

Check pan direction and mechanical clearance with the nozzle unloaded. Verify the commanded angles against the actual nozzle direction. Use a dry target to check the tilt sweep. Record any tuning changes separately from the baseline.

Intensity depends on source strength, distance, orientation, occlusion and ambient infrared light. A bright distant source can resemble a weaker nearby source. The horizontal array estimates a sector and has no independent elevation measurement. The tilt motion sweeps a fixed range without measuring the response at each angle.
