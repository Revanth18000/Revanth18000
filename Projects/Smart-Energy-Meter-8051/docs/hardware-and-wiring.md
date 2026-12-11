# Hardware and wiring

## Reference pin map — confirm against your Proteus design

| Signal | AT89S52 pin/port | Connected device |
|---|---|---|
| LCD D0–D7 | P2.0–P2.7 | 16×2 LCD data |
| LCD RS | P3.0 | LCD RS |
| LCD RW | P3.1 | LCD RW |
| LCD EN | P3.2 | LCD Enable |
| ADC D0–D7 | P1.0–P1.7 | ADC0804 data bus |
| ADC RD | P3.3 | ADC0804 RD |
| ADC WR | P3.4 | ADC0804 WR |
| ADC INTR | P3.5 | ADC0804 INTR |
| Analog input | ADC0804 VIN+ | ACS712 OUT |
| Analog ground | ADC0804 VIN− / GND | As required by ADC circuit |

## Interface notes
- Connect ACS712 VCC/GND according to the specific module.
- Feed ACS712 OUT into the ADC0804 analog input. Check the output range against the ADC input range.
- Configure ADC0804 clock using its recommended RC network or an external clock.
- Provide the required ADC0804 reference voltage and decoupling.
- Use a contrast potentiometer for the LCD.
- The AT89S52 needs its oscillator, reset circuit and stable regulated supply.

## Important
This table is a suggested starter mapping because the CV does not include the actual pin assignment. Match it to your original schematic before wiring. Never connect mains directly to a breadboard or microcontroller circuit. Use an isolated, low-voltage test source.
