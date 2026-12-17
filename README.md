# Bionic robotic arm

An ESP32 desktop arm design with two stepper-driven joints and a six-servo hand. Each finger uses two tendons so the same motor can curl and straighten it.

<!-- ![Assembled arm](images/arm.jpg) -->

**Project status** · AI-assisted reference implementation based on the [project specification](PROJECT_SPEC.md). Hardware dimensions, wiring and calibration are provisional. This repository contains software and CAD prototypes. Physical assembly, payload capacity, stopping performance and endurance have yet to be verified.

[Controller](firmware/src/) · [Tests](firmware/test/test_native/) · [Single-finger sketch](firmware/tools/finger_test/) · [Python tools](host/) · [Assembly guide](docs/assembly.md)

## How the arm works

A bearing carries the base load while a belt transfers torque from the first stepper. A second motor turns the elbow through a worm drive. The [mechanical design](docs/mechanical.md) describes the joint ranges and the gear reductions.

Five servos pull opposing lines through the finger segments. A sixth moves the thumb across the palm. The [tendon calculation](docs/tendon-system.md) compares the travel required at the joints with the travel available at the pulley.

The [controller](docs/firmware.md) handles homing, software limits and eight hand poses. A computer can command it over USB or use a five-sensor glove. Optional wrist and EMG inputs are disabled in the default configuration. The [architecture guide](docs/architecture.md) shows the signal paths and states.

## Proposed hardware

| Subsystem | Design | Connection |
| --- | --- | --- |
| Controller | ESP32 DevKit V1 | USB serial at 115200 baud |
| Base | NEMA 17, GT2 20T to 80T | STEP 25, DIR 26, switch 18 |
| Elbow | NEMA 17, 30:1 worm | STEP 27, DIR 14, switch 19 |
| Hand | PCA9685 and six positional MG90-series servos | SDA 21, SCL 22, channels 0–5 |
| Glove | Five flex dividers | ADC1 on 36, 39, 34, 35, 32 |
| Stop | Independent actuator cutoff and auxiliary contact | Sense 23, shared driver enable 13 |

[Bill of materials](hardware/BOM.csv) · [Wiring tables](hardware/wiring.md) · [Power and PCB review](docs/electronics.md)

## Try the software without hardware

Use Python 3.10 or 3.11 in a virtual environment. From the repository root, run the following.

```sh
python -m pip install platformio pyserial PyYAML
python -m unittest discover -s host -v
pio test -d firmware -e native
pio run -d firmware -e esp32dev -e finger_test
python host/sequence.py host/examples/demo_sequence.json
```

The final command previews a wave, a finger count and a pick-and-place pose sequence. It opens no serial port. The optional webcam tracker needs the additional dependencies in [requirements.txt](host/requirements.txt).

### Checks run on this draft

| Check | Local result |
| --- | --- |
| ESP32 controller and separate finger sketch | Both compiled with PlatformIO |
| Native C++ tests | 6 passed |
| Python tests | 5 passed using mock or offline inputs |
| OpenSCAD | All three files rendered to STL |
| Motor, sensor and load trials | Pending physical verification |

## Bring up the hardware

1. Start with the [fit coupon and single-finger rig](cad/README.md). Check one unloaded joint before assembling the hand.
2. Follow the [assembly order](docs/assembly.md). Verify the independent motor cutoff, supports and power rails before enabling motion.
3. Read [commissioning](docs/firmware.md). **Motor output is locked by default.** Review the base switch coordinate and homing timeout before changing [config.h](firmware/include/config.h). The hardware build waits for an explicit HOME command.
4. Flash with `pio run -d firmware -e esp32dev -t upload`. Open `python host/cli.py` or `python host/gui.py`. Supply `--port` if more than one USB device is connected.
5. After safe unloaded checks, send HOME and wait for IDLE and homed=1. [Calibrate each endpoint](docs/calibration.md) before trying GESTURE FIST. Record actual measurements in the [hardware checklist](docs/testing.md).

## Serial quick reference

| Command | Effect |
| --- | --- |
| `STATUS` | Read state, commanded positions and homing flag |
| `HOME` | Reference elbow, then base, on a commissioned build |
| `J0 15` | Set the base target in degrees |
| `J1 25` | Set the elbow target in degrees |
| `F 1 20` | Set the index finger to 20% curl |
| `GESTURE OPEN` | Open the six-channel hand |
| `MODE GLOVE` | Follow five flex sensors |
| `STOP` | Hold the current demand and return to serial control |

STOP leaves holding torque available. Use the physical cutoff for emergencies. See the [complete protocol](docs/protocol.md) and [troubleshooting guide](docs/troubleshooting.md).

## Roadmap and build notes

Next steps are to verify the PCB and pin map, measure tendon travel, test homing repeatability and record the first loaded trials. Possible later studies include N20 linkage drives, wrist flexion, EMG classification and a PETG/aluminium frame.

**Lessons learned** · Reserved for observations from physical trials. Add dated [photos](images/) and link each observation to a configuration and measurement.

## Credits and license

The paired-tendon concept draws on open-source prosthetic and robotic hand designs. Firmware uses Adafruit's PWM Servo Driver library and AccelStepper. See the [MIT license](LICENSE).
