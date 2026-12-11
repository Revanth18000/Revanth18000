# Alcohol Detection & Automatic Engine Locking System

An embedded-systems demonstration that detects alcohol vapour using an MQ-3 sensor and inhibits a **low-voltage engine/ignition demonstration load** when the calibrated sensor reading crosses a threshold.

> **Hardware note:** The CV confirms an alcohol sensor, microcontroller, threshold logic, relay-controlled engine locking and alerts. It does not identify the exact controller or sensor model. This repository therefore provides an Arduino Uno + MQ-3 reference implementation. Confirm your original hardware before presenting this as the exact circuit you built.

## Features
- Analog alcohol-sensor reading
- Configurable detection threshold
- Relay output with buzzer/LED alert
- Serial Monitor diagnostics
- Sensor warm-up period and simple state handling

## Repository layout
- `firmware/alcohol_engine_lock.ino` — Arduino reference firmware
- `docs/hardware-and-wiring.md` — wiring and operating notes
- `docs/bill-of-materials.md` — parts list
- `docs/testing-and-calibration.md` — calibration and test procedure
- `docs/system-flow.md` — system flowchart

## Required parts
Arduino Uno, MQ-3 alcohol sensor module, 5 V relay module, active buzzer, LED with 220 Ω resistor, breadboard, jumper wires and a **low-voltage demonstration load**.

## Quick start
1. Assemble the circuit using the wiring table in `docs/hardware-and-wiring.md`.
2. Open the firmware in Arduino IDE.
3. Select **Arduino Uno** and the correct serial port.
4. Upload and open Serial Monitor at **9600 baud**.
5. Allow the sensor to warm up, then calibrate the threshold using the procedure in the testing document.
6. Test relay operation with an LED or small low-voltage demo load only.

## Safety
This is an educational prototype, **not a certified vehicle safety device**. Do not connect it to a real vehicle ignition, fuel system, starter, or safety-critical wiring. MQ-series sensors are affected by temperature, humidity, ageing and other vapours; the raw reading is not a legally valid blood-alcohol or breath-alcohol measurement.

## Status and validation
This is a documented reference implementation based on the CV description, not a claim that this exact Arduino pinout or firmware was used in the original build. Validate the circuit on your actual hardware before claiming measured performance.
