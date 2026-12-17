# Calibration and first movement

First read [commissioning](firmware.md). Check the pulse range on one unloaded servo before the full controller can command its default open position. Never calibrate against a hard stop. Screw travel, pulley size and tendon routing change the usable endpoint.

1. Power on with the E-stop released. Run `HOME`.
2. For each finger servo: use `CAL SERVO <id> RAW <us>` (or `calibrate.py`) to find the pulse where the finger is fully open without the servo humming, then fully closed without humming. Back off 30–50 µs from each limit. Save with `CAL SERVO ... OPEN/CLOSED`.
3. Run `GESTURE OPEN` and `GESTURE FIST` and check every finger reaches its end without buzzing.
4. Glove: wear it, hold the hand flat, `CAL GLOVE FLAT`; make a fist, `CAL GLOVE FIST`.
5. `CAL SAVE`.

Re-tension the tendons after the first ~50 cycles; braided line beds in. Re-check calibration afterwards.

The wizard accepts a known safe starting pulse and small signed adjustments. CAL SERVO RAW bypasses the stored endpoints and still enforces the global pulse bounds. Support the mechanism and cut actuator power immediately if the servo stalls. STOP holds the current pulse. The code accepts reversed endpoints, but not identical endpoints.

Glove calibration rejects a rail reading and a saved span below ten ADC counts. A plausible stuck value can pass this check. With the optional EMG source disabled, use serial or glove input. No human-connected EMG setup is validated here.
