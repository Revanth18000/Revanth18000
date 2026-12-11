# Hardware and wiring

## Reference pin map (Arduino Uno)

| Module | Module pin | Arduino |
|---|---|---|
| MQ-3 module | VCC | 5V (check module rating) |
| MQ-3 module | GND | GND |
| MQ-3 module | AO | A0 |
| Relay module | IN | D8 |
| Relay module | VCC/GND | As specified by relay module |
| Active buzzer | Signal | D9 (use a driver if required) |
| LED | Anode through 220 Ω | D13 |
| LED | Cathode | GND |

All logic grounds must be common when using a non-isolated module. Do not power a relay coil directly from an Arduino I/O pin.

## System blocks
MQ-3 sensor → analog input → threshold decision → relay driver → low-voltage demo load. The decision also drives the buzzer and status LED.

## Important configuration
- Verify whether the relay board is active-LOW or active-HIGH.
- Confirm the MQ-3 board supply voltage and output range before wiring.
- Use a transistor/driver and suitable flyback protection for a bare relay coil.
- Do not switch mains voltage or vehicle wiring in this student demonstration.
