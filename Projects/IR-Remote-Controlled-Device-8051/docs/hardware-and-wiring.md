# Hardware and wiring

## Reference pin map

| Device | Pin | AT89S52 / circuit |
|---|---|---|
| TSOP1738 | OUT | P3.2 / INT0 |
| TSOP1738 | VS / VCC | Regulated supply matching exact part |
| TSOP1738 | GND | GND |
| Relay driver | Logic input | P1.0 |
| Relay driver | Supply | As required by driver/relay |
| Relay contacts | COM/NO | Low-voltage demo load only |

## Important electrical notes
- Confirm the TSOP1738 package pinout from the exact manufacturer datasheet; pin order varies by package orientation.
- Add local decoupling close to the IR receiver supply pins.
- A microcontroller pin must not drive a relay coil directly. Use a transistor/MOSFET relay driver or a suitable relay module, with flyback protection for a bare DC coil.
- The relay module input polarity may be active-low or active-high; adapt firmware accordingly.
- The 8051 requires a clock and reset circuit. Firmware timing assumptions depend on oscillator frequency and 8051 core type.

The CV does not provide the original pin map. Treat this as a proposed reference wiring plan and reconcile it with the built circuit.
