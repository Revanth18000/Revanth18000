# Testing and calibration

1. Upload the firmware with the relay disconnected.
2. Allow the MQ-3 sensor to warm up according to its datasheet; the example firmware waits 60 seconds, which is not a substitute for the initial burn-in recommended by the manufacturer.
3. Observe clean-air ADC readings in Serial Monitor.
4. Test only with a controlled, safe sensor test method in a ventilated environment. Never expose the sensor to open flames or concentrated flammable vapour.
5. Record baseline and test readings. Set `SENSOR_THRESHOLD` above the observed baseline with suitable margin.
6. Reconnect the relay module and test with an LED/low-voltage demo load.
7. Verify that normal readings release the demo lock and readings above threshold activate the alert and relay.
8. Repeat tests and document sensor, supply, environment and threshold values.

## Test matrix

| Test | Expected result |
|---|---|
| Power-on warm-up | Relay remains in safe/unlocked demo state |
| Reading below threshold | Alert OFF; demo load enabled |
| Reading at/above threshold | Alert ON; demo load inhibited |
| Reset/power cycle | Controller restarts and repeats warm-up |

The threshold is sensor- and environment-dependent. Do not describe this as a calibrated breathalyser or certified vehicle interlock.
