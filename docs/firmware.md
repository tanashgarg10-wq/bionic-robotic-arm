# Controller and commissioning

The Arduino application uses PlatformIO for esp32dev. Run commands from the project root.

```sh
python -m pip install platformio
pio test -d firmware -e native
pio run -d firmware -e esp32dev
pio run -d firmware -e finger_test
pio run -d firmware -e esp32dev -t upload
pio device monitor -b 115200
```

## What starts on the board

The design specification describes automatic startup. This draft deliberately waits in BOOT with shared EN high and attempts to switch off PWM. Explicit HOME is required. The default **motorOutput = false** in [config.h](../firmware/include/config.h) also locks the bench sketch. HOME then raises OUTPUT_LOCK. STATUS, HELP and STOP remain available. Keep actuator power disconnected while checking logic. A software setting alone cannot guarantee a safe machine.

## Before enabling any motor

1. Check [hardware wiring](../hardware/wiring.md), stop circuit and independent support. Verify unloaded driver direction, endstop sense and every pulse bound separately. An enabled build commands all configured finger channels after homing. Disconnect horns until safe endpoints are known.
2. Confirm each reference position. The base searches in the negative direction. If the switch is at the negative limit, set its measured coordinate in the axis home field **before** use. A switch at 0° cannot safely provide the full ±170° sweep with this homing strategy. Previously stored coordinates override defaults. Invalidate stale calibration by changing calibrationVersion in config.h and recalibrating.
3. Check travel time. At 5°/s a full 135° elbow seek takes 27 seconds. A 340° base seek at 10°/s takes 34 seconds. Both exceed the proposed 20-second timeout before backoff and slow approach. Start close to the switch during commissioning. Set a bounded timeout from measured safe travel and verified limits.
4. Only after reviewing those constraints, change motorOutput locally and rebuild the intended environment. Test with one unloaded actuator first. For the isolated finger test use the finger_test upload target, then send a to centre, + or - to nudge, and x to remove the pulse. Keep other actuators physically disconnected.
5. Run HOME on the full controller with the work area clear. Wait for homed=1. Verify the return path before attaching tendons. Review [calibration](calibration.md) before commanding poses.

## Module map

| Module | Responsibility |
| --- | --- |
| main.cpp | Serial scheduling, state transitions, ADC, PWM and driver coordination |
| CommandParser | Bounded token parsing and validation before dispatch |
| StepperJoint | Non-blocking AccelStepper motion, soft limits, seek, release and slow re-approach |
| FingerServo and Hand | Mirrored pulse mapping, slew, six-value gestures and optional wrist |
| Calibration | Validated Preferences record under arm/settings |
| GloveInput and EmgInput | Filtered five-channel ADC and optional contraction hysteresis |
| Safety | Stop latch, fault retention and sensor freshness |

Default base and elbow resolutions are 17.78 and 133.33 steps/degree. Speed caps are 30 and 15°/s, with accelerations of 60 and 30°/s². Finger slew is 180%/s. Sensor inputs update at 20 Hz. A missing valid sample for 500 ms freezes finger targets. No encoder confirms position. I²C traffic and serial output can reduce effective stepping frequency. Measure timing under load.

[AccelStepper API](https://www.airspayce.com/mikem/arduino/AccelStepper/classAccelStepper.html) · [PlatformIO native tests](https://docs.platformio.org/en/latest/projectconf/sections/env/options/test/test_build_src.html)
