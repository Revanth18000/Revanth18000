# Smart Energy Meter Using 8051

An 8051-based current-monitoring prototype described in the CV using an AT89S52, ACS712 current sensor, ADC0804 and 16×2 LCD, with Proteus simulation and Embedded C.

> **Measurement scope:** The CV specifically identifies current sensing through ACS712 + ADC0804. It does not identify a voltage-sensing channel or a calibrated energy-integration method. The starter firmware in this repository displays sampled current. It does not claim certified kWh measurement. To calculate real energy, add an isolated voltage measurement channel, phase-aware sampling, calibration and time integration.

## Contents
- `firmware/energy_monitor.c` — Keil C51-style reference firmware
- `docs/hardware-and-wiring.md` — assumed pin mapping and interface
- `docs/bill-of-materials.md` — required parts
- `docs/calibration-and-testing.md` — ADC/current calibration and test plan
- `docs/system-flow.md` — system flowchart

## Hardware
AT89S52, ACS712 module (select the actual current range), ADC0804, 16×2 LCD, regulated supplies and a low-voltage isolated test load.

## Build
Open `firmware/energy_monitor.c` in Keil µVision with the correct AT89S52 device and oscillator setting. The pin assignments and ADC timing constants are reference assumptions; verify them against your Proteus schematic and hardware before compiling or wiring.

## Limitations
- ACS712 measures current, not voltage.
- Current alone cannot determine real active power or energy for an arbitrary AC load.
- The displayed current depends on the ACS712 variant, ADC reference, offset and calibration.
- This is a student prototype, not a utility-grade meter.
