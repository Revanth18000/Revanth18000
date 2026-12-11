# Calibration and testing

## Calibration
1. Verify the ADC0804 reference voltage and supply rails.
2. With no current through the ACS712 conductor, record the ADC code repeatedly.
3. Convert the mean zero-current code to voltage and set `ACS_ZERO_VOLTAGE` to that measured offset.
4. Determine the sensitivity from the exact ACS712 variant datasheet (example code uses 185 mV/A for the 5 A version only).
5. Compare readings with a suitable calibrated reference instrument using an isolated low-voltage load.
6. Record the sensor variant, reference voltage, zero offset, sensitivity and observed error.

## Test cases

| Test | Expected result |
|---|---|
| Power-on | LCD initializes and shows monitor status |
| No-load / zero current | Reading is near zero after offset calibration |
| Known low-voltage load | Display changes consistently with current |
| Increased load current | Displayed current increases |
| Sensor disconnected | Reading is invalid; add fault detection before practical use |

## Measurement limitation
A single ACS712 current channel cannot measure real energy by itself. A true energy meter needs voltage measurement and synchronized sampling (and suitable power-factor handling for AC), followed by integration over time. Do not report kWh from this firmware.
