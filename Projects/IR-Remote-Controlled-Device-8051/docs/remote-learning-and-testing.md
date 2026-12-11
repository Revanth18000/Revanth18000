# Remote learning and testing

1. Confirm the MCU oscillator frequency and whether the device uses a classic 12T 8051 core.
2. Wire the TSOP1738 output to the configured external interrupt pin.
3. Observe the demodulated waveform with an oscilloscope or logic analyzer.
4. Capture the 32-bit NEC frame for each desired remote button.
5. Confirm address and command complement bytes. Some remotes use NEC extended-address variants or repeat frames.
6. Adjust timer tick conversion and pulse windows in the firmware for the actual clock and compiler.
7. Set the ON/OFF command constants to the values captured from your remote.
8. Test first with an LED indicator instead of a relay.
9. Add the relay driver and test using a low-voltage load only.

## Test cases

| Test | Expected result |
|---|---|
| No IR signal | Relay output remains OFF |
| Valid ON command | Relay-driver output activates |
| Valid OFF command | Relay-driver output deactivates |
| Invalid/complement mismatch frame | Frame ignored |
| Different remote command | No unintended switching |

## Engineering note
The included ISR-based decoder is a teaching reference, not a verified production NEC stack. Interrupt latency, repeat-frame handling, pulse timing and compiler-generated code can affect decoding. Validate with captured waveforms and test multiple presses.
