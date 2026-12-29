# Wiring checks

Use the [pin map](pin_mapping.md) for signal assignments. The photo cannot establish supply voltages, wire routing or protection components. The steps below are recommendations for a bench setup.

1. Disconnect power and isolate the pump. Verify the module ratings and polarity. Check for shorts and confirm the reference ground for each non-isolated signal.
2. Connect each ultrasonic trigger to its output and each echo to its input. Check voltage compatibility. Connect the five analog outputs in physical order and keep their leads away from motor wiring.
3. Route the two PWM enables to the L298N. Check whether the module has enable jumpers that tie the inputs high. Remove those jumpers before connecting the PWM pins. Verify the motor directions with the wheels raised.
4. Use a separate rated servo supply. Connect the pan and tilt signals and verify the linkage can travel through the commanded range without binding.
5. For a compatible parallel LCD, use four data lines, tie R/W low for write-only operation and set contrast according to the module specification. Check backlight current limiting. Use suitable LED resistors and a driver for a buzzer that exceeds the pin rating.
6. Confirm that the relay module accepts active-low logic. Test its input and contacts with the pump disconnected. For a normally open circuit, verify that loss of coil power opens the load path. Check startup and reset with a scope before connecting the pump.

See [power and safety](../docs/safety_and_power.md) for supply sizing, fault protection and water isolation.
