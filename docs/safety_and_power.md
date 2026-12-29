# Power and safety

**Educational prototype only.** This robot is not a certified firefighting system. Never use water on energized electrical equipment, flammable liquids, cooking oils, reactive metals or other incompatible fire classes. Use a dry bench and simulated inputs for evaluation. [OSHA extinguisher guidance](https://www.osha.gov/etools/evacuation-plans-procedures/emergency-standards/portable-extinguishers/about)

## What the sketch provides

D4 goes HIGH during setup and after each spray. The sketch sets the pin to OUTPUT before writing HIGH. An active-low relay could energize briefly during that transition, and a reset can leave the input floating. The normal sweep includes 900 ms of delays. Serial output adds some overhead. There is no independent maximum on-time, cumulative limit, dry-run check, watchdog or emergency stop in the sketch. Physical protections remain unverified.

## Recommended electrical design

| Area | Design check |
| --- | --- |
| Logic | Use the Mega's 5 V USB supply for bench work or a suitable regulated source through its supported power input. Keep actuator current off the board regulator and GPIO pins. [Mega 2560](https://docs.arduino.cc/hardware/mega-2560/) |
| Motors | Size wiring, fuses, supply and bridge for startup and stall current on each channel, including parallel motors. The L298N loses voltage across its output stages. Estimate bridge heating from current times voltage drop and verify temperature under load. Check the module's external clamp diodes. [L298 datasheet](https://www.st.com/resource/en/datasheet/l298.pdf) |
| Servos | Allow for simultaneous current spikes and mechanical stalls. Use a regulated rail matched to the servo ratings, with local bulk capacitance and short supply leads. |
| Pump | Check the DC inductive contact rating against pump startup and running current. Use a rated relay driver. Verify flyback protection on the DC coil and suppression across the DC pump, with diode polarity chosen to block during normal operation. |
| Grounding | Share a signal reference across non-isolated circuits. Route high-current returns separately from the sensor ground. Preserve galvanic isolation where a genuinely isolated interface permits it. |
| Noise | Place ceramic bypass capacitors close to logic supplies and bulk capacitance near loads. Scope the logic rail during switching. A voltage dip can reset the Mega and repeat the startup sequence. |

## Fault containment

Use a hardware bias that holds the relay input inactive during reset, a normally open load path and an independent cutoff. Set a maximum run time from pump specifications and measured duty limits. Add a physical emergency stop that removes actuator power, a watchdog with a safe restart policy and a low-water interlock. Check that a stuck relay cannot defeat the emergency stop.

Keep electronics above and away from the tank, tubing and spray. Secure hoses, add drip loops and use suitable enclosures. Test for leaks with electronics disconnected. Stop and isolate power if water reaches the electronics.
