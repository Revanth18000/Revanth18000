# IR Remote Controlled Device Using 8051

An infrared remote-control project described in the CV using an 8051 microcontroller, TSOP1738 receiver, NEC command decoding, interrupt-based signal handling and relay-driven device switching.

> **Implementation note:** The CV does not include the original oscillator frequency, relay driver schematic, remote handset address/command codes or exact pin mapping. The files here provide a Keil C51 reference starting point. NEC timings and pin assignments must be checked on the actual receiver and simulator/hardware.

## Contents
- `firmware/ir_remote_8051.c` — 8051 NEC decoder reference
- `docs/hardware-and-wiring.md` — wiring and driver notes
- `docs/bill-of-materials.md` — parts list
- `docs/remote-learning-and-testing.md` — capture command and validate
- `docs/system-flow.md` — system flowchart

## Operation
The TSOP1738 demodulates the 38 kHz IR carrier and provides an active-low digital envelope. The controller measures pulse intervals, validates a NEC-style frame, compares the received command against configured values and switches a relay driver.

## Safety
Use only a low-voltage demonstration load. Do not switch mains wiring directly from a breadboard or expose relay contacts. Use an appropriately rated, enclosed, isolated interface for any real-world load.
